#include <math.h>
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"

#define LOOP_PWM_PIN 16        // generator -> jumper -> GP28
#define COUNT_PIN    28        // GP28, digital input with rising-edge IRQ
#define N_PERIODS    1         // one period per reading: the single-period case

static volatile uint64_t t_first = 0, t_last = 0;
static volatile uint32_t edges   = 0;
static volatile bool     ready   = false;

static void edge_isr(uint gpio, uint32_t events) {
    if (ready) return;  // Freeze the completed timestamp window until main re-arms.
    // TODO (4): timestamp this rising edge with time_us_64().
    //   On the very first edge (edges == 0) store t_first; on every edge
    //   store t_last. Increment edges. When edges reaches N_PERIODS + 1
    //   (N_PERIODS full periods between first and last edge), set ready.
    //#error "TODO (4) remains: record the edge timestamps and set ready after N_PERIODS + 1 edges"
    uint64_t now = time_us_64();

    if (edges == 0) {
        t_first = now;
    }

    t_last = now;
    edges++;

    if (edges >= N_PERIODS + 1) {
        ready = true;
    }
}


int main(void) {
    stdio_init_all();
    sleep_ms(2000);
    printf("=== Lab 4 step 4: period-method frequency counter ===\n");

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
    while (true) {
        // Print a few lines per second. Each line is one fresh measurement, so
        // consecutive lines show the reading's spread instead of averaging it away.
        if (ready && time_us_64() >= next_print) {
            // TODO (5): N_PERIODS full periods span (t_last - t_first) µs.
            //   Frequency in Hz = N_PERIODS / (elapsed_seconds).
            //#error "TODO (5) remains: compute f_hz from N_PERIODS and the first and last timestamps"
            uint64_t elapsed_us = t_last - t_first;

            double f_hz = (double)N_PERIODS * 1000000.0 / (double)elapsed_us;

            printf("Measured: %.3f Hz over %u periods (%.0f us)\n",
                   f_hz, (unsigned)N_PERIODS,
                   (double)(t_last - t_first));
            next_print = time_us_64() + 100000;   // 10 lines per second
            // re-arm for the next batch
            edges = 0; ready = false;
        }
        tight_loop_contents();
    }
}
