#ifndef OBC_TYPES_H
#define OBC_TYPES_H

#include <stdint.h>
#include <stdbool.h>

typedef struct{
    uint32_t timestamp_ms;
    uint32_t battery_voltage_mv;
    uint32_t battery_current_ma;
    uint32_t solar_panel_voltage_mv;
    uint32_t solar_panel_current_ma;
    uint32_t temperature_celsius;
    uint32_t imu_values[3]; // Assuming 3-axis IMU
    uint32_t mag_values[3]; // Assuming 3-axis Magnetometer
    uint32_t altmag_values[3]; // Assuming 3-axis Magnetometer
}housekeeping_packet_t;

typedef struct{
    uint32_t timestamp_ms;
    uint32_t attitude_quaternion[4]; // Assuming quaternion representation
    bool nadir_pointing_status;
    bool operational_status;
}adcs_packet_t;



#endif /* OBC_TYPES_H */