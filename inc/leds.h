#pragma once
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>

class leds {
public:
    const struct gpio_dt_spec led0;
    const struct gpio_dt_spec led1;
    uint8_t ret = 0;
    struct k_mutex led_mutex;

    leds();
    void update_leds(uint8_t led0_state, uint8_t led1_state);
};