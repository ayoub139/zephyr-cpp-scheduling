#include "leds.h"
LOG_MODULE_REGISTER(leds);

leds::leds() : led0(GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios)),
               led1(GPIO_DT_SPEC_GET(DT_ALIAS(led1), gpios)) {
    if (!device_is_ready(led0.port) || !device_is_ready(led1.port)) 
    {
        LOG_ERR("Error: LEDs devices are not ready (%s / %s)", led0.port->name, led1.port->name);
        ret = 0;
        return;
    }

    if(gpio_pin_configure_dt(&led0, GPIO_OUTPUT_ACTIVE) < 0 || gpio_pin_configure_dt(&led1, GPIO_OUTPUT_ACTIVE) < 0)
    {
        LOG_ERR("Error: Failed tso configure LED pins");
        ret = 0;
        return;
    }

    k_mutex_init(&led_mutex);
    ret = 1;                                       
}

void leds::update_leds(uint8_t led0_state, uint8_t led1_state)
{
    if(k_mutex_lock(&led_mutex, K_FOREVER) == 0)
    {
        gpio_pin_set_dt(&led0, led0_state);
        gpio_pin_set_dt(&led1, led1_state);
        k_mutex_unlock(&led_mutex);
    }
}