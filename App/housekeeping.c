/**
 * 
 * @file    housekeeping.c
 * @brief   OBC housekeeping implementation.
 * 
 */

#include "housekeeping.h"
#include "bsp.h"
#include <stddef.h>

/* Public functions ---------------------------------------------------------*/

void housekeeping_init(obc_hk_t *p_hk)
{
    if (p_hk == NULL)
    {
        return;
    }

    *p_hk = (obc_hk_t){0};
}

void housekeeping_step(obc_hk_t *p_hk)
{
    if ((p_hk == NULL))
    {
        return;
    }

    /* Update electrical power measurements. */

    p_hk->eps.battery_current_ma = bsp_get_battery_current_ma();
    p_hk->eps.battery_voltage_mv = bsp_get_battery_voltage_mv();
    p_hk->eps.solar_panel_current_ma = bsp_get_solar_panel_current_ma();
    p_hk->eps.solar_panel_voltage_mv = bsp_get_solar_panel_voltage_mv();

    /* Update sensor measurements. */

    p_hk->sensors.acceleration_m_s2 = bsp_get_acceleration_m_s2();
    p_hk->sensors.angular_rate_rad_s = bsp_get_angular_rate_rad_s();
    p_hk->sensors.primary_mag_ut = bsp_get_primary_magnetometer_ut();
    p_hk->sensors.secondary_mag_ut = bsp_get_secondary_magnetometer_ut();

    /* Update housekeeping timestamp. */

    p_hk->timestamp_ms = bsp_get_timestamp_ms();

}