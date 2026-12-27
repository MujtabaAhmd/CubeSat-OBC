/**
 * 
 * 
 * @file memory_config.h
 * @brief OBC software memory configuration.
 * @details
 * Defines the memory layout and buffer allocation for the OBC software.
 * 
 * 
 */

#ifndef MEMORY_CONFIG_H
#define MEMORY_CONFIG_H


/* Communication buffers -------------------*/
#define CAN_BUFFER_SIZE_BYTES       (256U)
#define UART_BUFFER_SIZE_BYTES      (128U)
#define SPI_BUFFER_SIZE_BYTES       (512U)

/* Application buffers ----------------------------*/
#define HK_BUFFER_SIZE_BYTES        (1024U)
#define ADCS_BUFFER_SIZE_BYTES      (2048U)

#endif /* MEMORY_CONFIG_H */