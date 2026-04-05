#include "switches.h"
LOG_MODULE_REGISTER(switches);

switches::switches() : sw0(GPIO_DT_SPEC_GET_OR(DT_ALIAS(sw0), gpios, {0}))
{
    if(!device_is_ready(sw0.port)) {
            LOG_ERR("Error: Switch device is not ready (%s)", sw0.port->name);
            ret = 0;
        }
        if(gpio_pin_configure_dt(&sw0, GPIO_INPUT) < 0)
        {
            LOG_ERR("Error: Failed to configure switch pin");
            ret = 0;
            return;
        }
        if(gpio_pin_interrupt_configure_dt(&sw0, GPIO_INT_EDGE_TO_ACTIVE) < 0)
        {
            LOG_ERR("Error: Failed to configure switch interrupt");
            ret = 0;
            return;
        }
        gpio_init_callback(&sw0_callback, sw0_pressed_isr, BIT(sw0.pin));
        gpio_add_callback(sw0.port, &sw0_callback);
        ret = 1;
}

void switches::sw0_pressed(uint32_t pin)
{
    LOG_INF("Switch pressed at %d" PRIu32 "\n", k_cycle_get_32());
    if (pin & BIT(sw0.pin) != 0)
    {
        switch_pushed = 1;
    }
}

void switches::sw0_pressed_isr(const struct device *port, struct gpio_callback *cb, gpio_port_pins_t pin)
{
    switches *sw = CONTAINER_OF(cb, switches, sw0_callback);
    sw->sw0_pressed(pin);
}