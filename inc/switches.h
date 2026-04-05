#pragma once
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>

class switches {
public:
    uint8_t ret = 0;
    uint8_t switch_pushed = 0;
    const struct gpio_dt_spec sw0;
    struct gpio_callback sw0_callback;

    switches();
    void sw0_pressed(uint32_t pin);

private:
    static void sw0_pressed_isr(const struct device *port, struct gpio_callback *cb, gpio_port_pins_t pin);
};