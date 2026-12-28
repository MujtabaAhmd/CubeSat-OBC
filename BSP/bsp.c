/**
 * 
 * @file bsp.c
 * @brief Contains the implementation for the board specific functions.
 * 
 */

#include "bsp.h"

uint32_t bsp_get_timestamp_ms(void)
{
    return HAL_GetTick();
}

uint32_t bsp_get_elapsed_time_ms(uint32_t start_time_ms)
{
    return (uint32_t)(bsp_get_timestamp_ms() - start_time_ms);
}

vector3_data_t bsp_get_acceleration_m_s2(void)
{

}

vector3_data_t bsp_get_angular_rate_rad_s(void)
{

}

vector3_data_t bsp_get_primary_magnetometer_ut(void)
{

}

vector3_data_t bsp_get_secondary_magnetometer_ut(void)
{

}

int32_t bsp_get_battery_current_ma(void)
{

}

int32_t bsp_get_battery_voltage_mv(void)
{

}

int32_t bsp_get_solar_panel_current_ma(void)
{

}

int32_t bsp_get_solar_panel_voltage_mv(void)
{

}