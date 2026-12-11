// Plant Monitor — مراقب النباتات الذكي
// Copyright (c) 2026 على تكّة (alatekka.com). Licensed under the MIT License.

/**
 * @file plant.h
 * @brief Five capacitive soil moisture sensors and five optional water pumps
 *        on the ESP32-C3 SuperMini.
 *
 * Wiring (see pcb/plant_pcb.scad):
 *   Sensor AOUT  Mint, Cactus 1..4 -> GPIO4, GPIO3, GPIO2, GPIO1, GPIO0
 *   Sensor VCC   all sensors        -> GPIO21 (on only while reading)
 *   Pump driver  Mint, Cactus 1..4 -> GPIO5, GPIO6, GPIO7, GPIO10, GPIO20
 *                (NPN transistor per pump, pumps on 5 V, one runs at a time)
 *   DHT11 DATA   air temperature / humidity -> GPIO9 (VCC 3V3)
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

/* Store the current readings as the "dry" (in air) or "wet" (in water)
 * point for one sensor (index 0..4) or for all sensors (index < 0). */
void plant_calibrate(int is_wet, int index);
void plant_print(void);

/* Read the DHT11 now. Returns 0 on success. */
int plant_air_read(int *temp_c, int *hum_pct);

/* Ask the background task to water one plant (0..4). */
void plant_water(int index);

/* Handle data points sent from the Smart Life app. */
void plant_dp_receive(tuya_iot_client_t *client, dp_obj_recv_t *dpobj);

/* Start the background task that measures, waters and reports. */
void plant_task_start(void);

#endif
