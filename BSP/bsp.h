/**
 * 
 * @file bsp.h
 * @brief Contains the interface for the board specific functions.
 * 
 */

#ifndef BOARD_H
#define BOARD_H

#include "main.h"
#include <stdint.h>
#include "obc_types.h"

uint32_t bsp_get_timestamp_ms(void);
uint32_t bsp_get_elapsed_time_ms(uint32_t start_time_ms);

vector3_data_t bsp_get_acceleration_m_s2(void);
vector3_data_t bsp_get_angular_rate_rad_s(void);
vector3_data_t bsp_get_primary_magnetometer_ut(void);
vector3_data_t bsp_get_secondary_magnetometer_ut(void);

int32_t bsp_get_battery_current_ma(void);
int32_t bsp_get_battery_voltage_mv(void);
int32_t bsp_get_solar_panel_current_ma(void);
int32_t bsp_get_solar_panel_voltage_mv(void);

#endif // BOARD_H