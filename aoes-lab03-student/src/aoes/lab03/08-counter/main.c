#include <math.h>
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "pico/time.h"

#define LOOP_PWM_PIN 16        // generator -> jumper -> GP28
#define COUNT_PIN    28        // GP28, digital input with rising-edge IRQ
#define N_PERIODS    1         // one period per reading: the single-period case
#define GATE_TIME_MS 1000

//static volatile uint64_t t_first = 0, t_last = 0;
static volatile uint32_t measured_edges = 0;
static volatile uint32_t edges   = 0;
static volatile bool     ready   = false;

static void edge_isr(uint gpio, uint32_t events) {
    edges++;
}

static bool gate_callback(repeating_timer_t *rt) {
    measured_edges = edges;
    edges = 0;
    ready = true;

    return true;
}

int main(void) {
    stdio_init_all();
    sleep_ms(2000);
    printf("=== TASK 11: GATE METHOD FREQUENCY COUNTER ===\n");

    // --- generator: reuse the section 7 setup, duty fixed at 50% ---
    gpio_set_function(LOOP_PWM_PIN, GPIO_FUNC_PWM);
    uint slice = pwm_gpio_to_slice_num(LOOP_PWM_PIN);
    uint chan  = pwm_gpio_to_channel(LOOP_PWM_PIN);
    pwm_set_clkdiv_int_frac(slice, 16, 0);
    pwm_set_wrap(slice, 78);                 // 1 kHz, theoretical
    pwm_set_chan_level(slice, chan, 39);     // 50 %
    pwm_set_enabled(slice, true);

    // --- counter: GP28 as a plain digital input with a rising-edge IRQ ---
    gpio_init(COUNT_PIN);
    gpio_set_dir(COUNT_PIN, GPIO_IN);
    gpio_set_irq_enabled_with_callback(COUNT_PIN, GPIO_IRQ_EDGE_RISE,
                                       true, &edge_isr);

    uint64_t next_print = 0;
    repeating_timer_t gate_timer;

    add_repeating_timer_ms(
        -GATE_TIME_MS,
        gate_callback,
        NULL,
        &gate_timer
    );

    while (true) {
        if (ready) {
            uint32_t count = measured_edges;

            double f_hz = (double)count * 1000.0 / GATE_TIME_MS;

            printf("Gate: %d ms | Edges: %u | Measured: %.3f Hz | Resolution: +/- %.1f Hz\n",
                GATE_TIME_MS,
                count,
                f_hz,
                1000.0 / GATE_TIME_MS);

            ready = false;
        }

        tight_loop_contents();
    }
}
