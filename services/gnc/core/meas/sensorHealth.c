#include "spp/services/gnc/core/meas/sensorHealth.h"

SPP_RetVal_t SPP_SERVICES_GNC_healthInit(GNC_Health_t *p_health)
{
    if (p_health == NULL)
    {
        return K_SPP_ERROR_NULL_POINTER;
    }

    p_health->state = K_GNC_HEALTH_INIT;
    p_health->failCount = 0U;
    p_health->goodCount = 0U;

    return K_SPP_OK;
}

SPP_RetVal_t SPP_SERVICES_GNC_healthUpdate(GNC_Health_t *p_health, GNC_HealthCfg_t *p_cfg, spp_bool_t sampleGood)
{
    if (p_health == NULL || p_cfg == NULL)
    {
        return K_SPP_ERROR_NULL_POINTER;
    }

    if (sampleGood)
    {
        p_health->goodCount++;
        p_health->failCount = 0U;

        if (p_health->goodCount >= p_cfg->mGood)
        {
            p_health->state = K_GNC_HEALTH_OK;
            p_health->goodCount = 0U;
            p_health->failCount = 0U;
        }
    }
    else
    {
        p_health->failCount++;
        p_health->goodCount = 0U;

        if (p_health->failCount >= p_cfg->nFail)
        {
            p_health->state = K_GNC_HEALTH_FAULT;
            p_health->failCount = 0U;
            p_health->failCount = 0U;
        }
    }

    return K_SPP_OK;
}