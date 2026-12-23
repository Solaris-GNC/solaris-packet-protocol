#include <cgreen/cgreen.h>
#include "spp/services/gnc/core/meas/sensorHealth.h"

Describe(SensorHealth);
BeforeEach(SensorHealth)
{
}
AfterEach(SensorHealth)
{
}

Ensure(SensorHealth, starts_in_init)
{
    GNC_Health_t health = {K_GNC_HEALTH_FAULT, 5U, 5U};

    SPP_RetVal_t ret = SPP_SERVICES_GNC_healthInit(&health);

    assert_that(ret, is_equal_to(K_SPP_OK));
    assert_that(health->state, is_equal_to(K_GNC_HEALTH_INIT));
    assert_that(health->failCount, is_equal_to(0U));
    assert_that(health->goodCount, is_equal_to(0U));
}
