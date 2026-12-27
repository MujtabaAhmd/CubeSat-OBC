/**
 * 
 * @file fault_config.h
 * @brief OBC software fault configuration.
 * @details
 * Defines the fault handling behavior and thresholds for the OBC software.
 * 
 */

#ifndef FAULT_CONFIG_H
#define FAULT_CONFIG_H

// Communication Protocol fault thresholds
#define SPI_RETRY_LIMIT               (3U)
#define CAN_RETRY_LIMIT               (5U)

// Hardware fault thresholds
#define SENSOR_FAILURE_THRESHOLD      (2U)
#define COMMUNICATION_TIMEOUT_MS      (500U)

#endif /* FAULT_CONFIG_H */