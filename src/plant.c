// Plant Monitor — مراقب النباتات الذكي
// Copyright (c) 2026 على تكّة (alatekka.com). Licensed under the MIT License.

/**
 * @file plant.c
 * @brief Soil moisture, alerts and optional pumps for 4 plants, plus a mist
 *        maker on the output of socket 3 (which has no usable sensor input).
 *
 * One background thread does everything that takes time: reading the
 * sensors, running a pump, calibrating. App commands only set flags, so the
 * Tuya thread is never blocked. Only one pump runs at a time to keep the
 * USB supply happy.
 */

#include <stdio.h>
#include <string.h>

#include "tal_api.h"
#include "tkl_adc.h"
#include "tkl_gpio.h"
#include "tuya_iot.h"

#include "plant.h"

/* ---------------------------------------------------------------------------
 * Hardware
 * ------------------------------------------------------------------------- */
#define PLANT_ADC_PORT  TUYA_ADC_NUM_0   /* ADC1 on the ESP32-C3          */
#define PLANT_POWER_PIN TUYA_GPIO_NUM_21 /* feeds VCC of all sensors      */
#define PLANT_WARMUP_MS 300              /* sensor output settles         */
#define PLANT_SAMPLES   16               /* averaged per reading          */

/* ADC1 channel n is GPIO n on the ESP32-C3. Order: Mint, Cactus 1..4. */
static const uint8_t s_channel[PLANT_COUNT] = {4, 3, 2, 1, 0};

/* Pump transistor bases, same plant order. None of these pins is driven
 * high by the boot ROM, so pumps stay off while the board starts. */
static const TUYA_GPIO_NUM_E s_pump_pin[PLANT_COUNT] = {TUYA_GPIO_NUM_5, TUYA_GPIO_NUM_6, TUYA_GPIO_NUM_7,
                                                        TUYA_GPIO_NUM_10, TUYA_GPIO_NUM_20};

/* DHT11 or DHT22 data line (the type is detected from the data). Driven by
 * the ESP-IDF GPIO driver directly, because the protocol needs an open-drain
 * pin that is read while it is an output. */
#define DHT_PIN 9
extern int     gpio_set_direction(int gpio, int mode);
extern int     gpio_set_pull_mode(int gpio, int pull);
extern int     gpio_set_level(int gpio, uint32_t level);
extern int     gpio_get_level(int gpio);
extern int64_t esp_timer_get_time(void);
extern void    esp_rom_delay_us(uint32_t us);

/* The pump is started with a short PWM ramp so the motor's inrush current
 * does not pull the 5 V rail down. */
#define PUMP_RAMP_STEPS 25  /* x 10 ms */
#define GPIO_MODE_INPUT_OUTPUT_OD 7
#define GPIO_PULLUP_ONLY          0

/* A raw value this close to the rails means a missing or shorted sensor. */
#define RAW_FAULT_LOW  200
#define RAW_FAULT_HIGH 4000

/* Which sockets really have a sensor: the sensors only get power while they
 * are read, so before switching it on the output of a connected sensor has
 * fallen to about 0 V, while an empty socket floats at some arbitrary level.
 * A plant without a sensor is left out (0 %, no alerts, no watering) instead
 * of making the whole device look faulty. */
#define PRESENT_OFF_MAX   350  /* raw, sensor unpowered                   */
#define PRESENT_SETTLE_MS 5000 /* power must have been off this long      */
#define PRESENT_LOST_READS 3   /* reads in a row before "sensor lost"     */

#define REPORT_MIN_DELTA  2                 /* % change that is reported   */
#define REPORT_MAX_AGE_MS (15 * 60 * 1000)  /* report at least this often  */
#define ALARM_SENSOR_BIT  10
#define ALARM_HOT_BIT     11
#define ALARM_AIR_BIT     12
#define AIR_FAIL_LIMIT    3   /* failed air sensor reads in a row = fault */

/* Socket 3 (GPIO2) has a pull-up on the ESP32 board, so a soil sensor cannot
 * be read there. It is left out, and its pump output (GPIO7) switches a mist
 * maker instead. The data points of plant 3 are reused for it:
 *   113 mist on / off         143 longest run, in MINUTES
 *   123 air humidity below which mist starts by itself (0 = never)
 *   133 air humidity at which it stops again
 *   163 mode (the plant type list, by position): 0 button only, 1 by air
 *       humidity, 2..5 a run every 1 / 2 / 4 / 8 hours
 *   103 minutes left of the current run (0 = off)
 * Every run, however it started, ends after the longest run time. */
#define MIST_INDEX   2
#define MIST_REST_MS (5 * 60 * 1000) /* pause before the next automatic run */
enum { MIST_MODE_MANUAL, MIST_MODE_HUMIDITY, MIST_MODE_TIMER };
enum { MIST_BY_HAND, MIST_BY_HUMIDITY, MIST_BY_TIMER }; /* what started the run */
static const uint16_t s_mist_period_min[6] = {0, 0, 60, 120, 240, 480};

static const char *s_names[PLANT_COUNT] = {"Mint", "Cactus 1", "Mist", "Cactus 3", "Cactus 4"};

/* ---------------------------------------------------------------------------
 * Plant types, names and the heat alert (second settings record, so the
 * first one stays compatible with earlier firmware)
 * ------------------------------------------------------------------------- */
#define EXT_KV_KEY   "plant_ext"
#define EXT_VERSION  1
#define NAME_KV_KEY  "plant_name"
#define PLANT_NAME_MAX     64 /* bytes, UTF-8 (Arabic letters take 2 bytes) */

enum { TYPE_HERB, TYPE_CACTUS, TYPE_SUCCULENT, TYPE_FLOWERING, TYPE_TROPICAL, TYPE_CUSTOM, TYPE_COUNT };
static const char   *s_type_code[TYPE_COUNT] = {"herb", "cactus", "succulent", "flowering", "tropical", "custom"};
/* Recommended dry / overwater alert levels per type. */
static const uint8_t s_type_dry[TYPE_COUNT]  = {35, 8, 12, 30, 40, 0};
static const uint8_t s_type_wet[TYPE_COUNT]  = {85, 55, 60, 80, 85, 0};

typedef struct {
    uint8_t version;
    uint8_t type[PLANT_COUNT];
    uint8_t heat_alert;
} plant_ext_t;

static const plant_ext_t s_ext_default = {
    .version    = EXT_VERSION,
    .type       = {TYPE_HERB, TYPE_SUCCULENT, MIST_MODE_MANUAL, TYPE_CACTUS, TYPE_CACTUS},
    .heat_alert = 38,
};

static plant_ext_t s_ext;
static char        s_name[PLANT_COUNT][PLANT_NAME_MAX];
static const char *s_name_default[PLANT_COUNT] = {"\xd9\x86\xd8\xb9\xd9\x86\xd8\xa7\xd8\xb9", /* نعناع */
                                                  "\xd9\x87\xd8\xa7\xd9\x88\xd8\xb1\xd8\xab\xd9\x8a\xd8\xa7", /* هاورثيا */
                                                  "\xd8\xb5\xd8\xa8\xd8\xa7\xd8\xb1 1", /* صبار 1 */
                                                  "\xd8\xb5\xd8\xa8\xd8\xa7\xd8\xb1 2",
                                                  "\xd8\xb5\xd8\xa8\xd8\xa7\xd8\xb1 3"};

/* ---------------------------------------------------------------------------
 * Calibration (raw ADC in air = dry, in water = wet)
 * ------------------------------------------------------------------------- */
#define CAL_KV_KEY      "plant_cal"
#define CAL_DEFAULT_DRY 2700
#define CAL_DEFAULT_WET 1150

typedef struct {
    uint16_t dry[PLANT_COUNT];
    uint16_t wet[PLANT_COUNT];
} plant_cal_t;

/* ---------------------------------------------------------------------------
 * Settings changed from the app
 * ------------------------------------------------------------------------- */
#define CFG_KV_KEY  "plant_cfg"
#define CFG_VERSION 1

typedef struct {
    uint8_t  version;
    uint8_t  pump_enable;
    uint8_t  auto_water;
    uint8_t  dry_level[PLANT_COUNT];
    uint8_t  wet_level[PLANT_COUNT];
    uint8_t  water_sec[PLANT_COUNT];
    uint16_t water_gap_min;
    uint16_t read_every_min;
} plant_cfg_t;

static const plant_cfg_t s_cfg_default = {
    .version        = CFG_VERSION,
    .pump_enable    = 0,
    .auto_water     = 0,
    .dry_level      = {35, 8, 8, 8, 8},   /* mint likes moist soil, cacti dry */
    .wet_level      = {90, 60, 60, 60, 60},
    .water_sec      = {5, 3, 3, 3, 3},
    .water_gap_min  = 360,
    .read_every_min = 1,
};

static plant_cal_t  s_cal;
static plant_cfg_t  s_cfg;
static int          s_adc_ready = 0;
static MUTEX_HANDLE s_lock      = NULL;

/* Requests from the app, served by the background thread. */
static volatile uint8_t s_water_req   = 0; /* bit i = water plant i        */
static volatile int     s_cal_req     = 0; /* 1 dry, 2 wet, 3 reset         */
static volatile int     s_cfg_changed = 0; /* re-check alarms now           */
static volatile int     s_running     = -1; /* plant being watered, or -1   */

static uint32_t s_last_water_ms[PLANT_COUNT];
static int      s_ever_watered[PLANT_COUNT];

static uint8_t  s_present[PLANT_COUNT];       /* a sensor is connected          */
static uint8_t  s_seen[PLANT_COUNT];          /* was connected since power-up   */
static uint8_t  s_missed[PLANT_COUNT];        /* reads in a row without it      */
static int32_t  s_raw_off[PLANT_COUNT];       /* last reading with power off    */
static int      s_present_known = 0;          /* presence was measured          */
static uint32_t s_power_off_ms  = 0;          /* when sensor power went off     */
static int      s_air_is_dht22  = 0;

static volatile int s_mist_req = -1;  /* 1 switch on, 0 switch off, -1 nothing */
static int          s_mist_on   = 0;
static int          s_mist_auto = 0;  /* MIST_BY_...: what started this run     */
static volatile int s_mist_timer_now = 0; /* timer mode just chosen: run now   */
static int          s_mist_timer_set = 0;
static uint32_t     s_mist_timer_ms  = 0; /* start of the last timer period    */
static int          s_mist_left_sent = -1;
static int          s_mist_ever = 0;
static uint32_t     s_mist_start_ms = 0;
static uint32_t     s_mist_stop_ms  = 0;

/* ------------------------------------------------------------------------- */

static void cal_defaults(void)
{
    for (int i = 0; i < PLANT_COUNT; i++) {
        s_cal.dry[i] = CAL_DEFAULT_DRY;
        s_cal.wet[i] = CAL_DEFAULT_WET;
    }
}

static void kv_load(const char *key, void *dst, size_t size)
{
    uint8_t *buf = NULL;
    size_t   len = 0;
    if (tal_kv_get(key, &buf, &len) == OPRT_OK && buf) {
        if (len == size) {
            memcpy(dst, buf, size);
        }
        tal_kv_free(buf);
    }
}

static void cal_save(void)
{
    tal_kv_set(CAL_KV_KEY, (const uint8_t *)&s_cal, sizeof(s_cal));
}

static void cfg_save(void)
{
    tal_kv_set(CFG_KV_KEY, (const uint8_t *)&s_cfg, sizeof(s_cfg));
}

static void ext_save(void)
{
    tal_kv_set(EXT_KV_KEY, (const uint8_t *)&s_ext, sizeof(s_ext));
}

static void names_save(void)
{
    tal_kv_set(NAME_KV_KEY, (const uint8_t *)s_name, sizeof(s_name));
}

static void power_set(int on)
{
    tkl_gpio_write(PLANT_POWER_PIN, on ? TUYA_GPIO_LEVEL_HIGH : TUYA_GPIO_LEVEL_LOW);
}

static void pump_set(int i, int on)
{
    tkl_gpio_write(s_pump_pin[i], on ? TUYA_GPIO_LEVEL_HIGH : TUYA_GPIO_LEVEL_LOW);
}

void plant_init(void)
{
    if (s_lock == NULL) {
        tal_mutex_create_init(&s_lock);
    }

    TUYA_GPIO_BASE_CFG_T out = {
        .mode   = TUYA_GPIO_PUSH_PULL,
        .direct = TUYA_GPIO_OUTPUT,
        .level  = TUYA_GPIO_LEVEL_LOW,
    };
    for (int i = 0; i < PLANT_COUNT; i++) {
        tkl_gpio_init(s_pump_pin[i], &out);
        pump_set(i, 0);
    }
    tkl_gpio_init(PLANT_POWER_PIN, &out);
    power_set(0);

    TUYA_ADC_BASE_CFG_T adc = {0};
    for (int i = 0; i < PLANT_COUNT; i++) {
        adc.ch_list.data |= (1u << s_channel[i]);
    }
    adc.ch_nums  = PLANT_COUNT;
    adc.width    = 12;
    adc.mode     = TUYA_ADC_CONTINUOUS;
    adc.type     = TUYA_ADC_INNER_SAMPLE_VOL;
    adc.conv_cnt = 1;

    OPERATE_RET rt = tkl_adc_init(PLANT_ADC_PORT, &adc);
    s_adc_ready    = (rt == OPRT_OK);
    if (!s_adc_ready) {
        PR_ERR("plant: adc init failed %d", rt);
    }

    cal_defaults();
    kv_load(CAL_KV_KEY, &s_cal, sizeof(s_cal));

    s_cfg = s_cfg_default;
    kv_load(CFG_KV_KEY, &s_cfg, sizeof(s_cfg));
    if (s_cfg.version != CFG_VERSION) {
        s_cfg = s_cfg_default;
    }
    s_ext = s_ext_default;
    kv_load(EXT_KV_KEY, &s_ext, sizeof(s_ext));
    if (s_ext.version != EXT_VERSION) {
        s_ext = s_ext_default;
    }
    for (int i = 0; i < PLANT_COUNT; i++) {
        snprintf(s_name[i], PLANT_NAME_MAX, "%s", s_name_default[i]);
    }
    kv_load(NAME_KV_KEY, s_name, sizeof(s_name));
    for (int i = 0; i < PLANT_COUNT; i++) {
        s_name[i][PLANT_NAME_MAX - 1] = 0;
    }

    gpio_set_direction(DHT_PIN, GPIO_MODE_INPUT_OUTPUT_OD);
    gpio_set_pull_mode(DHT_PIN, GPIO_PULLUP_ONLY);
    gpio_set_level(DHT_PIN, 1);

    PR_NOTICE("plant: pumps %s, auto water %s", s_cfg.pump_enable ? "on" : "off", s_cfg.auto_water ? "on" : "off");
}

static int32_t to_percent(int i, int32_t raw)
{
    int32_t dry = s_cal.dry[i];
    int32_t wet = s_cal.wet[i];
    if (dry == wet) {
        return 0;
    }
    int32_t pct = (dry - raw) * 100 / (dry - wet);
    if (pct < 0) {
        pct = 0;
    }
    if (pct > 100) {
        pct = 100;
    }
    return pct;
}

static int raw_is_fault(int32_t raw)
{
    return raw < RAW_FAULT_LOW || raw > RAW_FAULT_HIGH;
}

static int32_t adc_average(int i, int samples)
{
    int64_t sum = 0;
    int     n   = 0;
    for (int k = 0; k < samples; k++) {
        int32_t v = 0;
        if (tkl_adc_read_single_channel(PLANT_ADC_PORT, s_channel[i], &v) == OPRT_OK) {
            sum += v;
            n++;
        }
        tal_system_sleep(2);
    }
    return n ? (int32_t)(sum / n) : 0;
}

int plant_present(int index)
{
    return index >= 0 && index < PLANT_COUNT && s_present[index];
}

void plant_read(int32_t raw[PLANT_COUNT], int32_t pct[PLANT_COUNT])
{
    int32_t r[PLANT_COUNT] = {0};

    tal_mutex_lock(s_lock);
    if (s_adc_ready) {
        /* Look at the unpowered outputs first (see PRESENT_OFF_MAX). */
        int measure = (tal_system_get_millisecond() - s_power_off_ms) >= PRESENT_SETTLE_MS;
        if (measure) {
            for (int i = 0; i < PLANT_COUNT; i++) {
                s_raw_off[i] = adc_average(i, 4);
            }
        }

        power_set(1);
        tal_system_sleep(PLANT_WARMUP_MS);
        for (int i = 0; i < PLANT_COUNT; i++) {
            r[i] = adc_average(i, PLANT_SAMPLES);
        }
        power_set(0);
        s_power_off_ms = tal_system_get_millisecond();

        if (measure) {
            for (int i = 0; i < PLANT_COUNT; i++) {
                uint8_t now = (i != MIST_INDEX) && (s_raw_off[i] < PRESENT_OFF_MAX) && !raw_is_fault(r[i]);
                if (now != s_present[i] || !s_present_known) {
                    PR_NOTICE("plant %d: %s (raw off %d, on %d)", i + 1, now ? "sensor connected" : "no sensor",
                              (int)s_raw_off[i], (int)r[i]);
                }
                s_present[i] = now;
                if (now) {
                    s_seen[i]   = 1;
                    s_missed[i] = 0;
                } else if (s_missed[i] < 255) {
                    s_missed[i]++;
                }
            }
            s_present_known = 1;
        } else if (!s_present_known) {
            for (int i = 0; i < PLANT_COUNT; i++) {
                s_present[i] = (i != MIST_INDEX) && !raw_is_fault(r[i]);
            }
        }
    }
    tal_mutex_unlock(s_lock);

    for (int i = 0; i < PLANT_COUNT; i++) {
        if (raw) {
            raw[i] = r[i];
        }
        if (pct) {
            pct[i] = s_present[i] ? to_percent(i, r[i]) : 0;
        }
    }
}

void plant_calibrate(int is_wet, int index)
{
    int32_t raw[PLANT_COUNT];
    plant_read(raw, NULL);
    for (int i = 0; i < PLANT_COUNT; i++) {
        if (index >= 0 && i != index) {
            continue;
        }
        if (index < 0 && !s_present[i]) {
            PR_NOTICE("plant: %s has no sensor, calibration kept", s_names[i]);
            continue;
        }
        if (is_wet) {
            s_cal.wet[i] = (uint16_t)raw[i];
        } else {
            s_cal.dry[i] = (uint16_t)raw[i];
        }
        PR_NOTICE("plant: %s %s point = %d", s_names[i], is_wet ? "wet" : "dry", raw[i]);
    }
    cal_save();
}

/* Wait while the DHT line is at `level`; returns the time in us, or -1. */
static int dht_wait(int level, int timeout_us)
{
    int64_t t0 = esp_timer_get_time();
    while (gpio_get_level(DHT_PIN) == level) {
        if (esp_timer_get_time() - t0 > timeout_us) {
            return -1;
        }
    }
    return (int)(esp_timer_get_time() - t0);
}

static int dht_read_once(int *temp_c, int *hum_pct)
{
    uint8_t d[5] = {0};

    /* Start: hold low for 20 ms, then release and let the sensor answer. */
    gpio_set_level(DHT_PIN, 0);
    tal_system_sleep(20);
    gpio_set_level(DHT_PIN, 1);
    esp_rom_delay_us(30);

    if (dht_wait(1, 100) < 0 || dht_wait(0, 100) < 0 || dht_wait(1, 100) < 0) {
        return -1; /* no answer: sensor missing */
    }
    for (int b = 0; b < 40; b++) {
        if (dht_wait(0, 80) < 0) {
            return -2;
        }
        int high = dht_wait(1, 100);
        if (high < 0) {
            return -2;
        }
        d[b / 8] = (uint8_t)((d[b / 8] << 1) | (high > 45)); /* ~26 us = 0, ~70 us = 1 */
    }
    if ((uint8_t)(d[0] + d[1] + d[2] + d[3]) != d[4]) {
        return -3; /* checksum: disturbed by Wi-Fi, try again */
    }
    /* DHT22 sends tenths in 16 bits (high byte 0..3 for 0..100 %), DHT11 whole
     * numbers in the first byte (20..90 %): the high byte tells them apart. */
    if (d[0] <= 3 && (d[2] & 0x7F) <= 3) {
        int h10 = (d[0] << 8) | d[1];
        int t10 = ((d[2] & 0x7F) << 8) | d[3];
        s_air_is_dht22 = 1;
        *hum_pct       = (h10 + 5) / 10;
        *temp_c        = (t10 + 5) / 10;
        if (d[2] & 0x80) {
            *temp_c = -*temp_c;
        }
    } else {
        s_air_is_dht22 = 0;
        *hum_pct       = d[0];
        *temp_c        = (d[3] & 0x80) ? -(int)d[2] : (int)d[2];
    }
    if (*hum_pct > 100) {
        *hum_pct = 100;
    }
    return 0;
}

int plant_air_read(int *temp_c, int *hum_pct)
{
    int rt = -1;
    tal_mutex_lock(s_lock);
    for (int attempt = 0; attempt < 3 && rt != 0; attempt++) {
        if (attempt) {
            tal_system_sleep(2100); /* DHT11 needs 1 s between reads, DHT22 2 s */
        }
        rt = dht_read_once(temp_c, hum_pct);
    }
    tal_mutex_unlock(s_lock);
    return rt;
}

void plant_print(void)
{
    int32_t raw[PLANT_COUNT], pct[PLANT_COUNT];
    plant_read(raw, pct);
    for (int i = 0; i < PLANT_COUNT; i++) {
        PR_NOTICE("plant %d %-8s raw=%4d dry=%4d wet=%4d -> %3d pct (alert <%d >%d, water %ds)%s", i + 1, s_names[i],
                  raw[i], s_cal.dry[i], s_cal.wet[i], pct[i], s_cfg.dry_level[i], s_cfg.wet_level[i],
                  s_cfg.water_sec[i], !s_present[i] ? " NO SENSOR" : (raw_is_fault(raw[i]) ? " SENSOR FAULT" : ""));
    }
    PR_NOTICE("unpowered raw %d %d %d %d %d (a connected sensor reads below %d)", (int)s_raw_off[0], (int)s_raw_off[1],
              (int)s_raw_off[2], (int)s_raw_off[3], (int)s_raw_off[4], PRESENT_OFF_MAX);
    int t = 0, h = 0;
    int rt = plant_air_read(&t, &h);
    if (rt == 0) {
        PR_NOTICE("air %d C, %d %% humidity, %s (heat alert at %d C)", t, h, s_air_is_dht22 ? "DHT22" : "DHT11",
                  s_ext.heat_alert);
    } else {
        PR_NOTICE("air sensor (DHT11/DHT22 on GPIO%d) not answering, code %d", DHT_PIN, rt);
    }
    for (int i = 0; i < PLANT_COUNT; i++) {
        PR_NOTICE("plant %d type %s name %s", i + 1, s_type_code[s_ext.type[i]], s_name[i]);
    }
    PR_NOTICE("mist %s, mode %d (0 button, 1 humidity, 2-5 every 1/2/4/8 h), longest run %d min, starts below %d %% "
              "air humidity, stops at %d %%",
              s_mist_on ? "ON" : "off", s_ext.type[MIST_INDEX], s_cfg.water_sec[MIST_INDEX],
              s_cfg.dry_level[MIST_INDEX], s_cfg.wet_level[MIST_INDEX]);
    PR_NOTICE("pumps %s, auto %s, gap %d min, read every %d min", s_cfg.pump_enable ? "on" : "off",
              s_cfg.auto_water ? "on" : "off", s_cfg.water_gap_min, s_cfg.read_every_min);
}

static void report_type(int i);

/* Serial command: -2 switch off, -1 switch on, 0..5 set the mode (as from the app). */
void plant_mist(int cmd)
{
    if (cmd < 0) {
        s_mist_req = (cmd == -1);
        return;
    }
    if (cmd < TYPE_COUNT) {
        s_ext.type[MIST_INDEX] = (uint8_t)cmd;
        ext_save();
        s_mist_timer_now = (cmd >= MIST_MODE_TIMER);
        report_type(MIST_INDEX);
        PR_NOTICE("plant: mist mode %d", cmd);
    }
}

void plant_water(int index)
{
    if (index == MIST_INDEX) {
        s_mist_req = 1;
    } else if (index >= 0 && index < PLANT_COUNT) {
        s_water_req |= (uint8_t)(1u << index);
    }
}

/* ---------------------------------------------------------------------------
 * Reporting
 * ------------------------------------------------------------------------- */
static int cloud_ready(tuya_iot_client_t **out)
{
    tuya_iot_client_t *client = tuya_iot_client_get();
    if (client && tuya_iot_activated(client) && tuya_iot_is_connected()) {
        *out = client;
        return 1;
    }
    return 0;
}

static int report(const char *json)
{
    tuya_iot_client_t *client;
    if (!cloud_ready(&client)) {
        return OPRT_COM_ERROR;
    }
    int rt = tuya_iot_dp_report_json(client, json);
    PR_DEBUG("plant report %s -> %d", json, rt);
    return rt;
}

static void report_bool(int dp, int v)
{
    char json[32];
    snprintf(json, sizeof(json), "{\"%d\":%s}", dp, v ? "true" : "false");
    report(json);
}

static void report_value(int dp, int v)
{
    char json[32];
    snprintf(json, sizeof(json), "{\"%d\":%d}", dp, v);
    report(json);
}

/* Copy a name for JSON: no quotes, backslashes or control characters. */
static void json_safe(char *dst, size_t size, const char *src)
{
    size_t n = 0;
    for (; *src && n + 1 < size; src++) {
        unsigned char c = (unsigned char)*src;
        if (c >= 0x20 && c != '"' && c != '\\') {
            dst[n++] = (char)c;
        }
    }
    dst[n] = 0;
}

static void report_type(int i)
{
    char json[48];
    snprintf(json, sizeof(json), "{\"%d\":\"%s\"}", DP_PLANT_TYPE + i, s_type_code[s_ext.type[i]]);
    report(json);
}

static void report_name(int i)
{
    char json[PLANT_NAME_MAX + 24];
    snprintf(json, sizeof(json), "{\"%d\":\"%s\"}", DP_PLANT_NAME + i, s_name[i]);
    report(json);
}

/* Send every setting so the app shows the device's real values. */
static int report_settings(void)
{
    char json[200];
    int  n = snprintf(json, sizeof(json), "{\"%d\":%s,\"%d\":%s,\"%d\":%d,\"%d\":%d,\"%d\":\"none\"", DP_PUMP_EN,
                      s_cfg.pump_enable ? "true" : "false", DP_AUTO_WATER, s_cfg.auto_water ? "true" : "false",
                      DP_WATER_GAP, s_cfg.water_gap_min, DP_READ_EVERY, s_cfg.read_every_min, DP_CALIBRATE);
    for (int i = 0; i < PLANT_COUNT; i++) {
        n += snprintf(json + n, sizeof(json) - n, ",\"%d\":%s", DP_WATER_NOW + i,
                      (i == MIST_INDEX && s_mist_on) ? "true" : "false");
    }
    snprintf(json + n, sizeof(json) - n, "}");
    if (report(json) != OPRT_OK) {
        return 0;
    }

    n = snprintf(json, sizeof(json), "{");
    for (int i = 0; i < PLANT_COUNT; i++) {
        n += snprintf(json + n, sizeof(json) - n, "%s\"%d\":%d,\"%d\":%d,\"%d\":%d", i ? "," : "", DP_DRY_LEVEL + i,
                      s_cfg.dry_level[i], DP_WET_LEVEL + i, s_cfg.wet_level[i], DP_WATER_TIME + i,
                      s_cfg.water_sec[i]);
    }
    snprintf(json + n, sizeof(json) - n, "}");
    if (report(json) != OPRT_OK) {
        return 0;
    }

    n = snprintf(json, sizeof(json), "{\"%d\":%d", DP_HEAT_ALERT, s_ext.heat_alert);
    for (int i = 0; i < PLANT_COUNT; i++) {
        n += snprintf(json + n, sizeof(json) - n, ",\"%d\":\"%s\"", DP_PLANT_TYPE + i, s_type_code[s_ext.type[i]]);
    }
    snprintf(json + n, sizeof(json) - n, "}");
    if (report(json) != OPRT_OK) {
        return 0;
    }
    for (int i = 0; i < PLANT_COUNT; i++) {
        report_name(i);
    }
    return 1;
}

/* ---------------------------------------------------------------------------
 * Commands from the app (runs in the Tuya thread: no waiting here)
 * ------------------------------------------------------------------------- */
static int clamp(int v, int lo, int hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

void plant_dp_receive(tuya_iot_client_t *client, dp_obj_recv_t *dpobj)
{
    (void)client;
    int save = 0;

    for (uint32_t k = 0; k < dpobj->dpscnt; k++) {
        dp_obj_t *dp = dpobj->dps + k;
        int       id = dp->id;

        if (id == DP_PUMP_EN && dp->type == PROP_BOOL) {
            s_cfg.pump_enable = dp->value.dp_bool;
            if (!s_cfg.pump_enable) {
                s_water_req = 0;
                s_mist_req  = 0;
            }
            save = 1;
            report_bool(id, s_cfg.pump_enable);
        } else if (id == DP_AUTO_WATER && dp->type == PROP_BOOL) {
            s_cfg.auto_water = dp->value.dp_bool;
            save             = 1;
            report_bool(id, s_cfg.auto_water);
        } else if (id >= DP_WATER_NOW && id < DP_WATER_NOW + PLANT_COUNT && dp->type == PROP_BOOL) {
            int i = id - DP_WATER_NOW;
            if (i == MIST_INDEX) { /* the thread switches it and reports the result */
                if (dp->value.dp_bool && !s_cfg.pump_enable) {
                    report_bool(id, 0);
                } else {
                    s_mist_req = dp->value.dp_bool ? 1 : 0;
                }
            } else if (dp->value.dp_bool && s_cfg.pump_enable) {
                plant_water(i);
                report_bool(id, 1); /* goes back to false when the pump stops */
            } else {
                if (!dp->value.dp_bool) {
                    s_water_req &= (uint8_t)~(1u << i);
                }
                report_bool(id, s_running == i);
            }
        } else if (id >= DP_DRY_LEVEL && id < DP_DRY_LEVEL + PLANT_COUNT && dp->type == PROP_VALUE) {
            s_cfg.dry_level[id - DP_DRY_LEVEL] = (uint8_t)clamp(dp->value.dp_value, 0, 100);
            save                               = 1;
            report_value(id, s_cfg.dry_level[id - DP_DRY_LEVEL]);
        } else if (id >= DP_WET_LEVEL && id < DP_WET_LEVEL + PLANT_COUNT && dp->type == PROP_VALUE) {
            s_cfg.wet_level[id - DP_WET_LEVEL] = (uint8_t)clamp(dp->value.dp_value, 0, 100);
            save                               = 1;
            report_value(id, s_cfg.wet_level[id - DP_WET_LEVEL]);
        } else if (id >= DP_WATER_TIME && id < DP_WATER_TIME + PLANT_COUNT && dp->type == PROP_VALUE) {
            s_cfg.water_sec[id - DP_WATER_TIME] = (uint8_t)clamp(dp->value.dp_value, 1, 60);
            save                                = 1;
            report_value(id, s_cfg.water_sec[id - DP_WATER_TIME]);
        } else if (id == DP_WATER_GAP && dp->type == PROP_VALUE) {
            s_cfg.water_gap_min = (uint16_t)clamp(dp->value.dp_value, 10, 1440);
            save                = 1;
            report_value(id, s_cfg.water_gap_min);
        } else if (id == DP_READ_EVERY && dp->type == PROP_VALUE) {
            s_cfg.read_every_min = (uint16_t)clamp(dp->value.dp_value, 1, 60);
            save                 = 1;
            report_value(id, s_cfg.read_every_min);
        } else if (id == DP_HEAT_ALERT && dp->type == PROP_VALUE) {
            s_ext.heat_alert = (uint8_t)clamp(dp->value.dp_value, 25, 55);
            ext_save();
            s_cfg_changed = 1;
            report_value(id, s_ext.heat_alert);
        } else if (id >= DP_PLANT_TYPE && id < DP_PLANT_TYPE + PLANT_COUNT && dp->type == PROP_ENUM) {
            int i = id - DP_PLANT_TYPE;
            int t = (int)dp->value.dp_enum;
            if (t >= 0 && t < TYPE_COUNT) {
                s_ext.type[i] = (uint8_t)t;
                ext_save();
                if (i == MIST_INDEX) {
                    s_mist_timer_now = (t >= MIST_MODE_TIMER); /* a timer mode starts with a run */
                } else if (t != TYPE_CUSTOM) { /* apply the recommended levels for this type */
                    s_cfg.dry_level[i] = s_type_dry[t];
                    s_cfg.wet_level[i] = s_type_wet[t];
                    save               = 1;
                    report_value(DP_DRY_LEVEL + i, s_cfg.dry_level[i]);
                    report_value(DP_WET_LEVEL + i, s_cfg.wet_level[i]);
                }
            }
            report_type(i);
        } else if (id >= DP_PLANT_NAME && id < DP_PLANT_NAME + PLANT_COUNT && dp->type == PROP_STR) {
            int i = id - DP_PLANT_NAME;
            json_safe(s_name[i], PLANT_NAME_MAX, dp->value.dp_str ? dp->value.dp_str : "");
            if (!s_name[i][0]) {
                snprintf(s_name[i], PLANT_NAME_MAX, "%s", s_name_default[i]);
            }
            names_save();
            report_name(i);
        } else if (id == DP_CALIBRATE && dp->type == PROP_ENUM) {
            if (dp->value.dp_enum >= 1 && dp->value.dp_enum <= 3) {
                s_cal_req = (int)dp->value.dp_enum; /* answered by the thread */
            }
        } else {
            PR_WARN("plant: ignored dp %d type %d", id, dp->type);
        }
    }

    if (save) {
        cfg_save();
        s_cfg_changed = 1;
    }
}

/* ---------------------------------------------------------------------------
 * Background thread
 * ------------------------------------------------------------------------- */
static THREAD_HANDLE s_thread = NULL;

/* Run one pump for its set time. Stops early if pumps get disabled. */
static void run_pump(int i)
{
    uint32_t ms = (uint32_t)s_cfg.water_sec[i] * 1000;
    PR_NOTICE("plant: watering %s for %d s", s_names[i], s_cfg.water_sec[i]);

    /* one load at a time on the 5 V rail: the mist waits while a pump runs */
    int mist_paused = s_mist_on;
    if (mist_paused) {
        pump_set(MIST_INDEX, 0);
    }

    s_running = i;
    report_bool(DP_WATER_NOW + i, 1);
    /* soft start: 1 kHz PWM from 4 % to 100 % over a quarter of a second */
    for (int step = 1; step <= PUMP_RAMP_STEPS && s_cfg.pump_enable; step++) {
        uint32_t on_us = (uint32_t)step * (1000 / PUMP_RAMP_STEPS);
        for (int k = 0; k < 10; k++) {
            pump_set(i, 1);
            esp_rom_delay_us(on_us);
            if (on_us < 1000) {
                pump_set(i, 0);
                esp_rom_delay_us(1000 - on_us);
            }
        }
    }
    pump_set(i, 1);
    for (uint32_t t = 0; t < ms && s_cfg.pump_enable; t += 100) {
        tal_system_sleep(100);
    }
    pump_set(i, 0);
    s_running = -1;
    if (mist_paused && s_mist_on && s_cfg.pump_enable) {
        pump_set(MIST_INDEX, 1);
    }

    s_last_water_ms[i] = tal_system_get_millisecond();
    s_ever_watered[i]  = 1;
    report_bool(DP_WATER_NOW + i, 0);
}

static void serve_requests(void)
{
    if (s_cal_req) {
        int req   = s_cal_req;
        s_cal_req = 0;
        if (req == 3) {
            cal_defaults();
            cal_save();
            PR_NOTICE("plant: calibration reset");
        } else {
            plant_calibrate(req == 2, -1);
        }
        report("{\"148\":\"none\"}");
        s_cfg_changed = 1;
    }

    for (int i = 0; i < PLANT_COUNT; i++) {
        if (s_water_req & (1u << i)) {
            s_water_req &= (uint8_t)~(1u << i);
            if (s_cfg.pump_enable) {
                run_pump(i);
            }
        }
    }
}

static int s_air_ok    = 0; /* last DHT11 read worked          */
static int s_air_fails = 0; /* failed reads in a row           */
static int s_air_temp  = 0;
static int s_air_hum   = 0;

/* ---------------------------------------------------------------------------
 * Mist maker (see MIST_INDEX)
 * ------------------------------------------------------------------------- */
static void mist_set(int on, int automatic)
{
    if (on == s_mist_on) {
        if (on && !automatic) {
            s_mist_auto = MIST_BY_HAND; /* taken over by hand */
        }
        return;
    }
    pump_set(MIST_INDEX, on);
    s_mist_on   = on;
    s_mist_auto = on ? automatic : MIST_BY_HAND;
    if (on) {
        s_mist_start_ms = tal_system_get_millisecond();
    } else {
        s_mist_stop_ms = tal_system_get_millisecond();
        s_mist_ever    = 1;
    }
    PR_NOTICE("plant: mist %s%s", on ? "on" : "off",
              s_mist_auto == MIST_BY_HUMIDITY ? " (air too dry)" : (s_mist_auto == MIST_BY_TIMER ? " (timer)" : ""));
    report_bool(DP_WATER_NOW + MIST_INDEX, on);
}

/* Minutes left of the current run, rounded up; 0 when the mist is off. */
static int mist_left(void)
{
    if (!s_mist_on) {
        return 0;
    }
    uint32_t limit = (uint32_t)s_cfg.water_sec[MIST_INDEX] * 60 * 1000;
    uint32_t run   = tal_system_get_millisecond() - s_mist_start_ms;
    return run >= limit ? 0 : (int)((limit - run + 59999) / 60000);
}

/* App requests, the timer modes and the longest-run limit. Called every loop. */
static void mist_service(void)
{
    uint32_t now  = tal_system_get_millisecond();
    int      mode = s_ext.type[MIST_INDEX];
    int      req  = s_mist_req;
    if (req >= 0) {
        s_mist_req = -1;
        mist_set(req && s_cfg.pump_enable, MIST_BY_HAND);
    }

    if (mode >= MIST_MODE_TIMER && mode < 6 && s_cfg.pump_enable) {
        uint32_t period = (uint32_t)s_mist_period_min[mode] * 60 * 1000;
        if (!s_mist_timer_set) { /* after power-up the first run comes one period later */
            s_mist_timer_set = 1;
            s_mist_timer_ms  = now;
        }
        if (s_mist_timer_now || (now - s_mist_timer_ms) >= period) {
            s_mist_timer_now = 0;
            s_mist_timer_ms  = now;
            if (!s_mist_on) {
                mist_set(1, MIST_BY_TIMER);
            }
        }
    } else {
        s_mist_timer_set = 0;
        s_mist_timer_now = 0;
        if (s_mist_on && s_mist_auto == MIST_BY_TIMER) {
            mist_set(0, 0);
        }
    }

    if (s_mist_on) {
        uint32_t limit = (uint32_t)s_cfg.water_sec[MIST_INDEX] * 60 * 1000;
        if (!s_cfg.pump_enable || (now - s_mist_start_ms) >= limit) {
            mist_set(0, 0);
        }
    }
    int left = mist_left();
    if (left != s_mist_left_sent) {
        s_mist_left_sent = left;
        report_value(DP_MOISTURE + MIST_INDEX, left);
    }
}

/* Start when the air is too dry, stop when it is humid enough. Called after
 * each air reading. Needs the humidity mode and a start level above 0. */
static void mist_auto(void)
{
    int start = s_cfg.dry_level[MIST_INDEX];
    int stop  = s_cfg.wet_level[MIST_INDEX];
    if (stop < start + 3) {
        stop = start + 3;
    }
    if (!s_cfg.pump_enable || s_ext.type[MIST_INDEX] != MIST_MODE_HUMIDITY || start == 0 || !s_air_ok) {
        if (s_mist_on && s_mist_auto == MIST_BY_HUMIDITY) {
            mist_set(0, 0);
        }
        return;
    }
    if (s_mist_on) {
        if (s_mist_auto == MIST_BY_HUMIDITY && s_air_hum >= stop) {
            mist_set(0, 0);
        }
        return;
    }
    if (s_air_hum < start && (!s_mist_ever || (tal_system_get_millisecond() - s_mist_stop_ms) >= MIST_REST_MS)) {
        mist_set(1, MIST_BY_HUMIDITY);
    }
}

static uint32_t compute_alarm(const int32_t raw[], const int32_t pct[])
{
    uint32_t alarm = 0;
    if (s_air_fails >= AIR_FAIL_LIMIT) {
        alarm |= 1u << ALARM_AIR_BIT;
    } else if (s_air_ok && s_air_temp >= s_ext.heat_alert) {
        alarm |= 1u << ALARM_HOT_BIT;
    }
    int any = 0;
    for (int i = 0; i < PLANT_COUNT; i++) {
        if (!s_present[i]) {
            /* never had a sensor: left out. Lost while running: a fault. */
            if (s_seen[i] && s_missed[i] >= PRESENT_LOST_READS) {
                alarm |= 1u << ALARM_SENSOR_BIT;
            }
            continue;
        }
        any = 1;
        if (raw_is_fault(raw[i])) {
            alarm |= 1u << ALARM_SENSOR_BIT;
            continue;
        }
        if (pct[i] < s_cfg.dry_level[i]) {
            alarm |= 1u << i;
        }
        if (pct[i] > s_cfg.wet_level[i]) {
            alarm |= 1u << (PLANT_COUNT + i);
        }
    }
    if (!any) {
        alarm |= 1u << ALARM_SENSOR_BIT; /* no soil sensor at all */
    }
    return alarm;
}

static void auto_water(const int32_t raw[], const int32_t pct[])
{
    if (!s_cfg.pump_enable || !s_cfg.auto_water) {
        return;
    }
    uint32_t now = tal_system_get_millisecond();
    uint32_t gap = (uint32_t)s_cfg.water_gap_min * 60 * 1000;
    for (int i = 0; i < PLANT_COUNT; i++) {
        if (!s_present[i] || raw_is_fault(raw[i]) || pct[i] >= s_cfg.dry_level[i]) {
            continue;
        }
        if (s_ever_watered[i] && (now - s_last_water_ms[i]) < gap) {
            continue;
        }
        plant_water(i);
    }
}

static void plant_thread(void *arg)
{
    (void)arg;
    int32_t  last[PLANT_COUNT];
    int      have_last     = 0;
    int      settings_sent = 0;
    uint32_t last_report   = 0;
    uint32_t last_alarm    = 0xFFFFFFFF;
    uint32_t next_read     = PRESENT_SETTLE_MS + 500; /* sensors unpowered long enough */
    int      air_last_t    = -100, air_last_h = -100;
    uint32_t air_last_ms   = 0;

    for (;;) {
        tuya_iot_client_t *client;
        int                online = cloud_ready(&client);

        if (online && !settings_sent) {
            settings_sent = report_settings();
        }
        if (!online) {
            settings_sent = 0; /* resend after a reconnect */
            have_last     = 0;
            last_alarm    = 0xFFFFFFFF;
        }

        serve_requests();
        mist_service();

        uint32_t now = tal_system_get_millisecond();
        if ((int32_t)(now - next_read) >= 0 || s_cfg_changed) {
            int     forced = s_cfg_changed;
            int32_t raw[PLANT_COUNT], pct[PLANT_COUNT];
            s_cfg_changed = 0;

            plant_read(raw, pct);
            PR_INFO("plant raw %d %d %d %d %d -> %d %d %d %d %d pct", (int)raw[0], (int)raw[1], (int)raw[2], (int)raw[3], (int)raw[4], (int)pct[0],
                    (int)pct[1], (int)pct[2], (int)pct[3], (int)pct[4]);

            int t = 0, h = 0;
            if (plant_air_read(&t, &h) == 0) {
                s_air_ok    = 1;
                s_air_fails = 0;
                s_air_temp  = t;
                s_air_hum   = h;
                PR_INFO("plant air %d C %d %% (%s)", t, h, s_air_is_dht22 ? "DHT22" : "DHT11");
            } else if (s_air_fails < 1000) {
                s_air_fails++;
                s_air_ok = s_air_fails < AIR_FAIL_LIMIT && s_air_ok;
            }

            if (online && s_air_ok) {
                int dt = s_air_temp - air_last_t, dh = s_air_hum - air_last_h;
                if (dt >= 1 || dt <= -1 || dh >= 3 || dh <= -3 || (now - air_last_ms) >= REPORT_MAX_AGE_MS) {
                    char json[48];
                    snprintf(json, sizeof(json), "{\"%d\":%d,\"%d\":%d}", DP_AIR_TEMP, s_air_temp, DP_AIR_HUM,
                             s_air_hum);
                    if (report(json) == OPRT_OK) {
                        air_last_t  = s_air_temp;
                        air_last_h  = s_air_hum;
                        air_last_ms = now;
                    }
                }
            }
            if (!online) {
                air_last_t = -100;
            }

            if (online) {
                int changed = !have_last || (now - last_report) >= REPORT_MAX_AGE_MS;
                for (int i = 0; i < PLANT_COUNT && !changed; i++) {
                    int32_t d = pct[i] - last[i];
                    changed   = (d >= REPORT_MIN_DELTA || d <= -REPORT_MIN_DELTA);
                }
                if (changed) {
                    char json[96];
                    snprintf(json, sizeof(json), "{\"%d\":%d,\"%d\":%d,\"%d\":%d,\"%d\":%d,\"%d\":%d}", DP_MOISTURE,
                             pct[0], DP_MOISTURE + 1, pct[1], DP_MOISTURE + 2, mist_left(), DP_MOISTURE + 3, pct[3],
                             DP_MOISTURE + 4, pct[4]);
                    if (report(json) == OPRT_OK) {
                        memcpy(last, pct, sizeof(last));
                        have_last   = 1;
                        last_report = now;
                    }
                }

                uint32_t alarm = compute_alarm(raw, pct);
                if (alarm != last_alarm) {
                    report_value(DP_ALARM, (int)alarm);
                    last_alarm = alarm;
                }
            }

            auto_water(raw, pct);
            mist_auto();

            /* Until the first report succeeds, look again soon. */
            uint32_t period = (online && have_last) ? (uint32_t)s_cfg.read_every_min * 60 * 1000 : 10 * 1000;
            if (!forced || (int32_t)(now - next_read) >= 0) {
                next_read = now + period;
            }
        }

        tal_system_sleep(200);
    }
}

void plant_task_start(void)
{
    if (s_thread) {
        return;
    }
    THREAD_CFG_T cfg = {0};
    cfg.stackDepth   = 1024 * 5;
    cfg.priority     = THREAD_PRIO_2;
    cfg.thrdname     = (char *)"plant";
    tal_thread_create_and_start(&s_thread, NULL, NULL, plant_thread, NULL, &cfg);
}
