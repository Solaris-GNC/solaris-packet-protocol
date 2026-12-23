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
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_INIT));
    assert_that(health.failCount, is_equal_to(0U));
    assert_that(health.goodCount, is_equal_to(0U));
}

Ensure(SensorHealth, init_fails_with_null_pointer)
{
    assert_that(SPP_SERVICES_GNC_healthInit(NULL), is_equal_to(K_SPP_ERROR_NULL_POINTER));
}

Ensure(SensorHealth, init_goes_ok_after_enough_good_samples)
{
    GNC_HealthCfg_t cfg = {3U, 2U};
    GNC_Health_t health = {K_GNC_HEALTH_INIT, 0U, 0U};

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, true);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_INIT));

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, true);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_OK));
}

Ensure(SensorHealth, init_goes_fault_after_enough_failures)
{
    GNC_HealthCfg_t cfg = {3U, 2U};
    GNC_Health_t health = {K_GNC_HEALTH_INIT, 0U, 0U};

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, false);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_INIT));

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, false);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_INIT));

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, false);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_FAULT));
}

Ensure(SensorHealth, stays_ok_if_failures_not_consecutive)
{
    GNC_HealthCfg_t cfg = {3U, 2U};
    GNC_Health_t health = {K_GNC_HEALTH_OK, 0U, 0U};

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, false);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_OK));

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, false);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_OK));

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, true);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_OK));

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, false);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_OK));

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, false);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_OK));
}

Ensure(SensorHealth, stays_fault_if_good_not_consecutive)
{
    GNC_HealthCfg_t cfg = {3U, 2U};
    GNC_Health_t health = {K_GNC_HEALTH_FAULT, 0U, 0U};

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, true);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_FAULT));

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, false);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_FAULT));

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, true);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_FAULT));
}

Ensure(SensorHealth, fails_after_enough_fail_samples)
{
    GNC_HealthCfg_t cfg = {3U, 2U};
    GNC_Health_t health = {K_GNC_HEALTH_OK, 0U, 0U};

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, false);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_OK));

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, false);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_OK));

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, false);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_FAULT));
}


Ensure(SensorHealth, recovers_after_enough_good_samples)
{
    GNC_HealthCfg_t cfg = {3U, 2U};
    GNC_Health_t health = {K_GNC_HEALTH_FAULT, 0U, 0U};

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, true);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_FAULT));

    SPP_SERVICES_GNC_healthUpdate(&health, &cfg, true);
    assert_that(health.state, is_equal_to(K_GNC_HEALTH_OK));
}

Ensure(SensorHealth, update_fails_with_null_pointer)
{
    GNC_HealthCfg_t cfg = {3U, 2U};
    GNC_Health_t health = {K_GNC_HEALTH_FAULT, 0U, 0U};

    assert_that(SPP_SERVICES_GNC_healthUpdate(NULL, &cfg, true), is_equal_to(K_SPP_ERROR_NULL_POINTER));
    assert_that(SPP_SERVICES_GNC_healthUpdate(&health, NULL, true), is_equal_to(K_SPP_ERROR_NULL_POINTER));
    assert_that(SPP_SERVICES_GNC_healthUpdate(NULL, NULL, true), is_equal_to(K_SPP_ERROR_NULL_POINTER));
}
