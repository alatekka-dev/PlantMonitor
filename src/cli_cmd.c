// Plant Monitor — مراقب النباتات الذكي
// Copyright (c) 2026 على تكّة (alatekka.com). Licensed under the MIT License.

/**
 * @file cli_cmd.c
 * @brief Serial commands for the plant monitor.
 *
 *   plant              print raw readings and moisture of all sensors
 *   cal dry [1-5]      sensor(s) in air  -> store as 0 %
 *   cal wet [1-5]      sensor(s) in water -> store as 100 %
 *   water <1-5>        run that plant's pump once (pumps enabled in the app)
 *   reset              unbind from the Smart Life app
 */

#include <stdlib.h>
#include <string.h>

#include "tal_api.h"
#include "tuya_iot.h"

#include "plant.h"

extern void tal_kv_cmd(int argc, char *argv[]);
extern void netmgr_cmd(int argc, char *argv[]);

static void plant_cmd(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    plant_print();
}

static void cal_cmd(int argc, char *argv[])
{
    if (argc < 2 || (strcmp(argv[1], "dry") && strcmp(argv[1], "wet"))) {
        PR_INFO("usage: cal <dry|wet> [1-5]");
        return;
    }
    int index = -1;
    if (argc >= 3) {
        index = atoi(argv[2]) - 1;
        if (index < 0 || index >= PLANT_COUNT) {
            PR_INFO("sensor number must be 1..5");
            return;
        }
    }
    plant_calibrate(strcmp(argv[1], "wet") == 0, index);
}

static void water_cmd(int argc, char *argv[])
{
    int index = argc >= 2 ? atoi(argv[1]) - 1 : -1;
    if (index < 0 || index >= PLANT_COUNT) {
        PR_INFO("usage: water <1-5>  (pumps must be enabled in the app)");
        return;
    }
    plant_water(index);
}

static void mist_cmd(int argc, char *argv[])
{
    if (argc >= 2 && !strcmp(argv[1], "on")) {
        plant_mist(-1);
    } else if (argc >= 2 && !strcmp(argv[1], "off")) {
        plant_mist(-2);
    } else if (argc >= 2 && argv[1][0] >= '0' && argv[1][0] <= '5' && !argv[1][1]) {
        plant_mist(argv[1][0] - '0');
    } else {
        PR_INFO("usage: mist <on|off|0-5>  (0 button only, 1 by air humidity, 2-5 every 1/2/4/8 hours)");
    }
}

static void mem(int argc, char *argv[])
{
    extern size_t heap_caps_get_largest_free_block(uint32_t caps);
    PR_NOTICE("cur free heap: %d, largest block: %d", tal_system_get_free_heap_size(),
              (int)heap_caps_get_largest_free_block((1 << 2) /* MALLOC_CAP_8BIT */));
}

static void reset(int argc, char *argv[])
{
    tuya_iot_reset(tuya_iot_client_get());
}

static cli_cmd_t s_cli_cmd[] = {
    {.name = "plant", .func = plant_cmd, .help = "show soil moisture"},
    {.name = "cal", .func = cal_cmd, .help = "cal <dry|wet> [1-5]"},
    {.name = "water", .func = water_cmd, .help = "water <1-5>"},
    {.name = "mist", .func = mist_cmd, .help = "mist <on|off|0-5>"},
    {.name = "kv", .func = tal_kv_cmd, .help = "kv test"},
    {.name = "reset", .func = reset, .help = "unbind device"},
    {.name = "mem", .func = mem, .help = "mem size"},
    {.name = "netmgr", .func = netmgr_cmd, .help = "netmgr cmd"},
};

void tuya_app_cli_init(void)
{
    tal_cli_cmd_register(s_cli_cmd, sizeof(s_cli_cmd) / sizeof(s_cli_cmd[0]));
}
