#include <unity.h>
#include "Config.h"
#include "SystemManager.h"

void setUp(void) {}
void tearDown(void) {}

void test_screen_layout(void) {
    TEST_ASSERT_EQUAL(960, SCREEN_WIDTH);
    TEST_ASSERT_EQUAL(540, SCREEN_HEIGHT);
    TEST_ASSERT_EQUAL(440, APP_AREA_HEIGHT);
}

void test_sleep_timeouts_ordering(void) {
    TEST_ASSERT_LESS_THAN(SLEEP_TIMEOUT_NORMAL_MS, SLEEP_TIMEOUT_LOW_BAT_MS);
    TEST_ASSERT_LESS_THAN_UINT32(BATTERY_CRITICAL_THRESHOLD, BATTERY_LOW_THRESHOLD);
}

void test_sysconfig_defaults(void) {
    SysConfig c;
    TEST_ASSERT_EQUAL_STRING("", c.wifiSSID.c_str());
    TEST_ASSERT_EQUAL_STRING("pool.ntp.org", c.ntpServer.c_str());
    TEST_ASSERT_EQUAL_INT(8, c.timezone);
    TEST_ASSERT_FALSE(c.sdMounted);
}

// Arduino entry: pio test excludes src/main.cpp, so tests run from setup()
void setup() {
    UNITY_BEGIN();
    RUN_TEST(test_screen_layout);
    RUN_TEST(test_sleep_timeouts_ordering);
    RUN_TEST(test_sysconfig_defaults);
    UNITY_END();
}

void loop() {}
