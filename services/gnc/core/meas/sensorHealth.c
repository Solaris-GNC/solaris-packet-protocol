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
