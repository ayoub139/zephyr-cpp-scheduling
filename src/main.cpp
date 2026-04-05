#include "switches.h"
#include "leds.h"

LOG_MODULE_REGISTER(app);

#define STACKSIZE (4096)
static K_THREAD_STACK_DEFINE(led0_stack, STACKSIZE);
static K_THREAD_STACK_DEFINE(led1_stack, STACKSIZE);
static K_THREAD_STACK_DEFINE(sw0_stack, STACKSIZE);

leds led_control;
switches switch_control;

static void led0_task(void *p1, void *p2, void *p3)
{
    int i, nbIter = 100000;
    while (1)
    {
        for (i = 0; i < nbIter; i++)
        {
            led_control.update_leds(1, 0);
        }
        led_control.update_leds(0, 0);
        k_msleep(1000);
    }
}

static void led1_task(void *p1, void *p2, void *p3)
{
    int i, nbIter = 200000;
    while (1)
    {
        for (i = 0; i < nbIter; i++)
        {
            led_control.update_leds(0, 1);
        }
        led_control.update_leds(0, 0);
        k_msleep(2000);
    }
}

static void sw0_task(void *p1, void *p2, void *p3)
{
    int i, nbIter = 500000;
    while (1)
    {
        if (switch_control.switch_pushed == 1)
        {
            switch_control.switch_pushed = 0;
            for (i = 0; i < nbIter; i++)
            {
                led_control.update_leds(1, 1);
            }
            led_control.update_leds(0, 0);
        }
        k_yield(); // Or k_msleep for testin purpose 
    }
}

int main()
{
    struct k_thread led0, led1, sw0;
    if (!led_control.ret || !switch_control.ret)    
    {
        LOG_ERR("Error: Failed to initialize LEDs or Switches");
        return 1;
    }

    k_thread_create(&led0, led0_stack, K_THREAD_STACK_SIZEOF(led0_stack), led0_task,
                    NULL, NULL, NULL, 3, 0, K_NO_WAIT); 
    k_thread_create(&led1, led1_stack, K_THREAD_STACK_SIZEOF(led1_stack), led1_task,
                    NULL, NULL, NULL, 1, 0, K_NO_WAIT);
    k_thread_create(&sw0, sw0_stack, K_THREAD_STACK_SIZEOF(sw0_stack), sw0_task,
                    NULL, NULL, NULL, 2, 0, K_NO_WAIT);                   
}



































