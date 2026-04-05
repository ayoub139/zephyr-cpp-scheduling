# zephyr-cpp-scheduling

C++ Zephyr RTOS C application demonstrating core RTOS concepts:
priority-based preemption, thread scheduling with `k_yield` vs `k_msleep`, mutex protection of shared resources, and GPIO interrupt handling via ISR callbacks.

Built with PlatformIO using the Zephyr framework.

## Project Structure

```
.
├── inc
│   ├── leds.h
│   └── switches.h
├── platformio.ini
├── README.md
├── src
│   ├── leds.cpp
│   ├── main.cpp
│   └── switches.cpp
└── zephyr
    ├── boards
    │   ├── stm32f429i_disc1.conf
    │   └── stm32f429i_disc1.overlay
    ├── CMakeLists.txt
    └── prj.conf

```

## Hardware

- STM32F429 Discovery kit

## Threads

| Thread | Priority | Stack | Role |

| `led0_task` | 3 (lowest)  | 4096 | Blinks LED0 in a busy loop                 |
| `sw0_task`  | 2 (middle)  | 4096 | Watches for button press, lights both LEDs |
| `led1_task` | 1 (highest) | 4096 | Blinks LED1 in a busy loop                 |

In Zephyr, lower number = higher priority. `led1_task` at priority 1 will always preempt `led0_task` at priority 3.

## Concepts Demonstrated

### 1. Priority-Based Preemption

`led1_task` has the highest priority (1). Whenever it is ready to run, it immediately preempts `led0_task` (priority 3). This is why LED1 is almost always active — the scheduler gives it the CPU first.

```
led0_task running (priority 3)
  -> led1_task wakes up (priority 1)
  -> led1_task preempts led0_task immediately
  -> led1_task runs until it sleeps
  -> led0_task resumes
```

### 2. k_yield vs k_msleep in sw0_task

This is the key behavioral difference in the demo.

#### Case: k_yield()

```cpp
static void sw0_task(void *p1, void *p2, void *p3)
{
    while (1)
    {
        if (switch_control.switch_pushed == 1)
        {
            switch_control.switch_pushed = 0;
            for (i = 0; i < nbIter; i++)
                led_control.update_leds(1, 1);
            led_control.update_leds(0, 0);
        }
        k_yield();
    }
}
```

`k_yield` gives up the CPU but only to threads of equal or higher priority.
Since `led0_task` has a lower priority (3) than `sw0_task` (2), `sw0_task` comes back immediately after yielding.

Observed behavior:
- LED0 is never visible `sw0_task` monopolizes the CPU when active
- LED1 blinks normally since it has higher priority than `sw0_task`
- When button is pressed: both LEDs light up instantly with no delay
- High CPU usage in `sw0_task`

#### Case: k_msleep(50)

```cpp
k_msleep(50);  // instead of k_yield()
```

`k_msleep` puts the thread to sleep for a real duration, giving the CPU to all other threads regardless of priority.

Observed behavior:
- LED0 and LED1 both visible and alternating
- When button is pressed: both LEDs light up but with a slight delay (up to 50ms) because `sw0_task` must wait for its sleep to expire
- Low CPU usage in `sw0_task`

### 3. Mutex Protection of Shared Resource

Both `led0_task` and `led1_task` call `update_leds()` concurrently. Without protection, their `gpio_pin_set_dt` calls could interleave and produce undefined GPIO behavior.

```cpp
void Leds::update_leds(uint8_t led0_state, uint8_t led1_state)
{
    if (k_mutex_lock(&led_mutex, K_FOREVER) == 0)
    {
        gpio_pin_set_dt(&led0, led0_state);
        gpio_pin_set_dt(&led1, led1_state);
        k_mutex_unlock(&led_mutex);
    }
}
```

The mutex ensures only one thread drives the LEDs at a time. Zephyr's mutex also implements priority inheritance — if `led0_task` (priority 3) holds the mutex and `led1_task` (priority 1) is waiting, Zephyr temporarily boosts `led0_task` priority to 1 so it releases the mutex faster.

### 4. GPIO Interrupt via ISR and CONTAINER_OF

The button uses a hardware interrupt. The ISR is a static function (required by Zephyr's C callback API) that recovers the class instance using `CONTAINER_OF`:

```cpp
static void sw0_pressed_isr(const struct device *port,
                             struct gpio_callback *cb,
                             gpio_port_pins_t pin)
{
    // walk back in memory from the callback pointer to the parent object
    switches *self = CONTAINER_OF(cb, switches, sw0_callback);
    self->sw0_pressed(pin);
}
```

`CONTAINER_OF` computes `(char*)cb - offsetof(switches, sw0_callback)` to recover the `switches*` pointer with no global instance pointer needed.

---

## Configuration

### prj.conf for c++

```conf
CONFIG_CPP=y
CONFIG_STD_CPP17=y
```

### platformio.ini

```ini
[env]
framework = zephyr
board = <your_board>
```

---

## Build

Open the project in PlatformIO (VS Code extension or CLI) build and run

