/**
 * @file    obc_types.h
 * @brief   Shared OBC application data types.
 */

#ifndef OBC_TYPES_H
#define OBC_TYPES_H

#include <stdint.h>
#include <stdbool.h>

/* EPS data types -----------------------------------------------------------*/

/**
 * @brief Electrical power subsystem measurements.
 */
typedef struct
{
    uint32_t timestamp_ms;

    uint32_t battery_voltage_mv;
    int32_t battery_current_ma;

    uint32_t solar_panel_voltage_mv;
    int32_t solar_panel_current_ma;

    bool valid;

} eps_data_t;


/* Sensor data types --------------------------------------------------------*/

/**
 * @brief Three-axis sensor measurement.
 */
typedef struct
{
    uint32_t timestamp_ms;

    float x;
    float y;
    float z;

    bool valid;

} vector3_data_t;


/**
 * @brief Inertial and magnetic sensor measurements.
 */
typedef struct
{
    vector3_data_t acceleration_m_s2;

    vector3_data_t angular_rate_rad_s;

    vector3_data_t primary_mag_ut;

    vector3_data_t secondary_mag_ut;

} sensor_data_t;


/* Housekeeping data types --------------------------------------------------*/

/**
 * @brief Consolidated OBC housekeeping data.
 */
typedef struct
{
    uint32_t timestamp_ms;

    eps_data_t eps;

    sensor_data_t sensors;

    int16_t temperature_cdeg;

    bool temperature_valid;

} obc_hk_t;


/* ADCS data types ----------------------------------------------------------*/

/**
 * @brief Attitude determination and control status.
 */
typedef struct
{
    uint32_t timestamp_ms;

    float attitude_quaternion[4];

    bool attitude_valid;

    bool nadir_pointing_status;

    bool operational_status;

} adcs_packet_t;

#endif /* OBC_TYPES_H */