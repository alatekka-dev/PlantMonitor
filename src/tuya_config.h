// Plant Monitor — مراقب النباتات الذكي
// Copyright (c) 2026 على تكّة (alatekka.com). Licensed under the MIT License.

/**
 * @file tuya_config.h
 * @brief Product and license settings for the plant monitor.
 *
 * The license (UUID / AuthKey) lives in tuya_config_secrets.h, which is not
 * shared. Copy tuya_config_secrets.h.example to tuya_config_secrets.h and fill it.
 */

#ifndef TUYA_CONFIG_H_
#define TUYA_CONFIG_H_

#if __has_include("tuya_config_secrets.h")
#include "tuya_config_secrets.h"
#endif

// clang-format off
/* "Plant Monitor 5" product on platform.tuya.com */
#ifndef TUYA_PRODUCT_ID
#define TUYA_PRODUCT_ID        "ztdor6lg1yiwvkbs"
#endif

#ifndef TUYA_OPENSDK_UUID
#define TUYA_OPENSDK_UUID      "uuidxxxxxxxxxxxxxxxx"
#endif
#ifndef TUYA_OPENSDK_AUTHKEY
#define TUYA_OPENSDK_AUTHKEY   "keyxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
#endif
// clang-format on

#endif
