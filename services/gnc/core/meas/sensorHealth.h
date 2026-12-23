/**
 * @file sensorHealth.h
 * @brief Health state machine of one sensor (INIT, OK, FAULT).
 */

#ifndef SPP_GNC_SENSOR_HEALTH
#define SPP_GNC_SENSOR_HEALTH

#include "spp/core/types.h"
#include "spp/core/returnTypes.h"
#include "spp/services/gnc/core/gncTypes.h"

/* ----------------------------------------------------------------
 * STRUCTS AND ENUMS
 * ---------------------------------------------------------------- */

/** @brief Health monitor thresholds */
typedef struct
{
    spp_uint16_t nFail;
    spp_uint16_t mGood;
} GNC_HealthCfg_t;

typedef struct
{
    GNC_HealthState_t state;
    spp_uint16_t failCount;
    spp_uint16_t goodCount;
} GNC_Health_t;

/* ----------------------------------------------------------------
 * FUNCTIONS
 * ---------------------------------------------------------------- */

SPP_RetVal_t SPP_SERVICES_GNC_healthInit(GNC_Health_t *p_health);

SPP_RetVal_t SPP_SERVICES_GNC_healthUpdate(GNC_Health_t *p_health, GNC_HealthCfg_t *p_cfg, spp_bool_t sampleGood);

#endif /*SPP_GNC_SENSOR_HEALTH*/
