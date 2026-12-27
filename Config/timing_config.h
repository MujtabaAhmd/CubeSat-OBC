/**
 * @file    timing_config.h
 * @brief   OBC software cycle timing configuration.
 *
 * @details
 * Defines the base software cycle period, application
 * execution intervals and scheduling offsets.
 */

#ifndef TIMING_CONFIG_H
#define TIMING_CONFIG_H

/* Software cycle configuration ---------------------------------------------*/

#define CYCLE_PERIOD_MS             (10U)
#define CYCLE_MAJOR_PERIOD_MS       (1000U)

/* Application execution periods --------------------------------------------*/

#define HK_PERIOD_MS                (1000U)
#define ADCS_PERIOD_MS              (100U)
#define PAYLOAD_PERIOD_MS           (200U)
#define TELEMETRY_PERIOD_MS         (1000U)
#define TELECOMMAND_PERIOD_MS       (20U)

/* Application frame intervals ----------------------------------------------*/

#define CYCLE_MAJOR_FRAME_COUNT \
    (CYCLE_MAJOR_PERIOD_MS / CYCLE_PERIOD_MS)

#define HK_INTERVAL_FRAMES \
    (HK_PERIOD_MS / CYCLE_PERIOD_MS)

#define ADCS_INTERVAL_FRAMES \
    (ADCS_PERIOD_MS / CYCLE_PERIOD_MS)

#define PAYLOAD_INTERVAL_FRAMES \
    (PAYLOAD_PERIOD_MS / CYCLE_PERIOD_MS)

#define TELEMETRY_INTERVAL_FRAMES \
    (TELEMETRY_PERIOD_MS / CYCLE_PERIOD_MS)

#define TELECOMMAND_INTERVAL_FRAMES \
    (TELECOMMAND_PERIOD_MS / CYCLE_PERIOD_MS)

/* Application frame offsets ------------------------------------------------*/

#define HK_OFFSET_FRAMES            (0U)
#define ADCS_OFFSET_FRAMES          (0U)
#define PAYLOAD_OFFSET_FRAMES       (0U)
#define TELEMETRY_OFFSET_FRAMES     (0U)
#define TELECOMMAND_OFFSET_FRAMES   (0U)

#endif /* TIMING_CONFIG_H */