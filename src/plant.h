// Plant Monitor — مراقب النباتات الذكي
// Copyright (c) 2026 على تكّة (alatekka.com). Licensed under the MIT License.

/**
 * @file plant.h
 * @brief Four capacitive soil moisture sensors with optional water pumps, and a
 *        mist maker on the output of socket 3 (GPIO7; its input GPIO2 is unused),
 *        on the ESP32-C3 SuperMini.
 *
 * Wiring (see pcb/v3/plant_pcb_v3.scad), sockets counted from the USB end:
 *   Sensor AOUT  sockets 1, 2, 4, 5 -> GPIO4, GPIO3, GPIO1, GPIO0
 *                socket 3 (GPIO2) is left unconnected: many SuperMini boards
 *                have a pull-up on this strapping pin that a capacitive soil
 *                sensor cannot overcome, so it always reads full scale
 *   Sensor VCC   all sensors        -> GPIO21 (on only while reading)
 *   Pump driver  sockets 1, 2, 4, 5 -> GPIO5, GPIO6, GPIO10, GPIO20
 *                (NPN transistor per pump, pumps on 5 V, one runs at a time)
 *   Mist maker   output of socket 3 -> GPIO7 (same NPN driver, 5 V; pauses
 *                while a pump runs)
 *   DHT11/DHT22  air temperature / humidity DATA -> GPIO9 (VCC 3V3)
 *
 * PLANT_COUNT stays 5 and all 44 data points still exist; those of plant 3 are
 * reused for the mist maker: 113 mist on/off, 143 run duration in minutes
 * (every run stops by itself after it), 123 / 133 air humidity at which the
 * mist starts / stops in the "by air humidity" mode, 103 minutes left of the
 * current run, 163 mode (the six plant-type values in order: button only, by
 * air humidity, a run every 1 / 2 / 4 / 8 hours). 173 is unused, alarm bits 2
 * and 7 are never set.
 *
 * The mist only needs the pumps to be enabled (DP 107); it does not depend on
 * automatic watering (DP 108). The humidity mode also needs a working air
 * sensor and rests 5 minutes between automatic runs. A timer mode starts a run
 * as soon as it is chosen; after a power cut the first run comes one period
 * later.
 */

#ifndef PLANT_H_
#define PLANT_H_

#include <stdint.h>

#include "tuya_iot.h"

#define PLANT_COUNT 5

/* Data points of the Tuya product "Plant Monitor 5" */
#define DP_MOISTURE   101 /* 101..105 value %, report only            */
#define DP_ALARM      106 /* bitmap: bit0-4 dry, 5-9 overwater, 10 soil sensor, 11 too hot, 12 air sensor */
#define DP_PUMP_EN    107 /* bool: pumps are installed and may run     */
#define DP_AUTO_WATER 108 /* bool: water automatically when too dry    */
#define DP_WATER_NOW  111 /* 111..115 bool: water this plant now       */
#define DP_DRY_LEVEL  121 /* 121..125 value %: dry alert / auto water  */
#define DP_WET_LEVEL  131 /* 131..135 value %: overwatering alert      */
#define DP_WATER_TIME 141 /* 141..145 value s: pump run time           */
#define DP_WATER_GAP  146 /* value min: minimum time between waterings */
#define DP_READ_EVERY 147 /* value min: reading interval               */
#define DP_CALIBRATE  148 /* enum none, dry_all, wet_all, reset        */
#define DP_AIR_TEMP   149 /* value C, report only (DHT11)              */
#define DP_AIR_HUM    150 /* value %, report only (DHT11)              */
#define DP_HEAT_ALERT 151 /* value C: too-hot alert                    */
#define DP_PLANT_TYPE 161 /* 161..165 enum herb..custom                */
#define DP_PLANT_NAME 171 /* 171..175 string: name chosen in the app   */

void plant_init(void);

/* Read all sensors now. raw[] gets the averaged 12-bit ADC values,
 * pct[] the moisture 0..100 % after calibration. Either may be NULL. */
void plant_read(int32_t raw[PLANT_COUNT], int32_t pct[PLANT_COUNT]);

/* 1 if a soil sensor is connected to this plant's socket (index 0..4). */
int plant_present(int index);

/* Store the current readings as the "dry" (in air) or "wet" (in water)
 * point for one sensor (index 0..4) or for all sensors (index < 0). */
void plant_calibrate(int is_wet, int index);
void plant_print(void);

/* Read the DHT11 now. Returns 0 on success. */
int plant_air_read(int *temp_c, int *hum_pct);

/* Ask the background task to water one plant (0..4). */
void plant_water(int index);

/** Mist maker from the serial console: -2 off, -1 on, 0..5 mode
 *  (0 button only, 1 by air humidity, 2..5 a run every 1 / 2 / 4 / 8 hours). */
void plant_mist(int cmd);

/* Handle data points sent from the Smart Life app. */
void plant_dp_receive(tuya_iot_client_t *client, dp_obj_recv_t *dpobj);

/* Start the background task that measures, waters and reports. */
void plant_task_start(void);

#endif
