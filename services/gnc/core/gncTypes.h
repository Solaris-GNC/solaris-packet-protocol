#ifndef SPP_GNC_TYPES_H
#define SPP_GNC_TYPES_H

#include "spp/core/types.h"

/* ----------------------------------------------------------------
 * DEFINES
 * ---------------------------------------------------------------- */

/* IMU Status Flags */
#define K_GNC_IMU_INVALID    0x01U
#define K_GNC_IMU_SAT_ACC_X  0x02U
#define K_GNC_IMU_SAT_ACC_Y  0x04U
#define K_GNC_IMU_SAT_ACC_Z  0x08U
#define K_GNC_IMU_SAT_GYRO_X 0x10U
#define K_GNC_IMU_SAT_GYRO_Y 0x20U
#define K_GNC_IMU_SAT_GYRO_Z 0x40U

/* MAG Status Flags */
#define K_GNC_MAG_INVALID 0x01U
#define K_GNC_MAG_SAT_X   0x02U
#define K_GNC_MAG_SAT_Y   0x04U
#define K_GNC_MAG_SAT_Z   0x08U

/* BARO Status Flags */
#define K_GNC_BARO_INVALID      0x01U
#define K_GNC_BARO_OUT_OF_RANGE 0x02U

/* GNSS Status Flags */
#define K_GNC_GNSS_INVALID   0x01U
#define K_GNC_GNSS_NO_3D_FIX 0x02U

/* ----------------------------------------------------------------
 * STRUCTS AND ENUMS
 * ---------------------------------------------------------------- */

/** @brief One calibrated IMU sample in body axes. */
typedef struct
{
    spp_uint64_t timestampUs;
    spp_float32_t acc[3];
    spp_float32_t gyro[3];
    spp_uint8_t flags;
} GNC_ImuSample_t;

/** @brief One calibrated magnetometer sample in body axes. */
typedef struct
{
    spp_uint64_t timestampUs;
    spp_float32_t m[3];
    spp_uint8_t flags;
} GNC_MagSample_t;

/** @brief One calibrated barometer sample. */
typedef struct
{
    spp_uint64_t timestampUs;
    spp_float32_t p;
    spp_uint8_t flags;
} GNC_BaroSample_t;

/** @brief One calibrated GNSS sample in NED. */
typedef struct
{
    spp_uint64_t timestampUs;
    spp_int32_t lat;
    spp_int32_t lon;
    spp_float32_t hElip;
    spp_float32_t vNed[3];
    spp_float32_t hAcc;
    spp_float32_t vAcc;
    spp_float32_t sAcc;
    spp_float32_t pDOP;
    spp_uint8_t numSV;
    spp_uint8_t flags;
} GNC_GnssSample_t;


/** @brief Flight phase received from the FSM. */
typedef struct
{
    spp_uint64_t timestampUs;
    spp_uint8_t phase;
    spp_uint8_t flags;
} GNC_FlightState_t;

/** @brief Health of one sensor. */
typedef enum
{
    K_GNC_HEALTH_INIT = 0U,
    K_GNC_HEALTH_OK = 1U,
    K_GNC_HEALTH_FAULT = 2U,
} GNC_HealthState_t;

/** @brief Validity of the navigation solution. */
typedef enum
{
    K_GNC_NAV_STATUS_INVALID = 0U,
    K_GNC_NAV_STATUS_DEGRADED = 1U,
    K_GNC_NAV_STATUS_OK = 2U,
} GNC_NavStatus_t;


#endif /* SPP_GNC_TYPES_H */
