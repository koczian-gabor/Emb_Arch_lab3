#include <stdio.h>
#include <math.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "hardware/clocks.h"
#include "hardware/pwm.h"

#define GEN_PIN 16        // PWM generator, looped to GP28
#define ADC_PIN 28        // GP28 = ADC2
#define ADC_CH  2
#define FS_HZ   2000      // sample rate: Nyquist limit is 1000 Hz
#define NS      512       // samples per setting

static uint slice, chan;
static uint32_t wrap_top;

// 50 % duty square wave at freq, using the Section 5 divider arithmetic.
static void pwm_set_square(float freq) {
    slice = pwm_gpio_to_slice_num(GEN_PIN);
    chan  = pwm_gpio_to_channel(GEN_PIN);
    uint32_t f_sys = clock_get_hz(clk_sys);
    uint32_t div  = (uint32_t)(f_sys / (freq * 65536.0f)) + 1;
    wrap_top = (uint32_t)(f_sys / (div * freq)) - 1;
    pwm_set_clkdiv_int_frac(slice, div, 0);
    pwm_set_wrap(slice, (uint16_t)wrap_top);
    pwm_set_chan_level(slice, chan, (uint16_t)((wrap_top + 1) / 2));
    pwm_set_enabled(slice, true);
}

static volatile uint16_t buf[NS];
static volatile uint64_t stamp[NS];
static volatile int n_done;

// Timer callback: one ADC sample per tick, stored with its time stamp.
static bool sample_cb(struct repeating_timer *t) {
    adc_select_input(ADC_CH);
    buf[n_done]   = adc_read();
    stamp[n_done] = time_us_64();
    n_done++;
    return n_done < NS;
}

// TODO A (Task 13): subtract the block mean, then count the sign changes
// between neighbouring samples.
static int count_crossings(const volatile uint16_t *x, int n) {
//#error "TODO A remains: subtract the block mean and count sign changes"
    // Calculate block mean
    double sum = 0.0;

    for (int i = 0; i < n; i++) {
        sum += x[i];
    }

    double mean = sum / n;

    // Count sign changes around the mean
    int crossings = 0;
    int previous_sign = 0;

    for (int i = 0; i < n; i++) {
        double value = (double)x[i] - mean;

        int current_sign = 0;

        if (value > 0) {
            current_sign = 1;
        } else if (value < 0) {
            current_sign = -1;
        }

        if (current_sign != 0) {
            if (previous_sign != 0 &&
                current_sign != previous_sign) {
                crossings++;
            }

            previous_sign = current_sign;
        }
    }

    return crossings;
}

// TODO B (Task 13): f_obs = crossings / (2 * block duration). Use the duration
// from the first and last time stamps, in seconds.
static double alias_frequency(int crossings, uint64_t t_first, uint64_t t_last) {
//#error "TODO B remains: convert the crossing count and block duration to Hz"
    double duration_seconds =
        (double)(t_last - t_first) / 1000000.0;

    double frequency =
        (double)crossings / (2.0 * duration_seconds);

    return frequency;
}

int main(void) {
    stdio_init_all();
    sleep_ms(2000);
    printf("=== Lab 3 Task 13: alias fold, fs = %d Hz, %d samples ===\n", FS_HZ, NS);

    adc_init();
    adc_gpio_init(ADC_PIN);
    gpio_set_function(GEN_PIN, GPIO_FUNC_PWM);

    int tests[5] = {300, 900, 1100, 1500, 1800};
    for (int k = 0; k < 5; k++) {
        pwm_set_square((float)tests[k]);
        sleep_ms(20);

        n_done = 0;
        struct repeating_timer t;
        add_repeating_timer_us(-(1000000 / FS_HZ), sample_cb, NULL, &t);
        while (n_done < NS) tight_loop_contents();
        cancel_repeating_timer(&t);

        uint64_t t0 = stamp[0], t1 = stamp[NS - 1];
        int c = count_crossings(buf, NS);
        double f_obs = alias_frequency(c, t0, t1);
        printf("f=%5d  crossings=%3d  block=%7.2f ms  observed=%8.2f Hz\n",
               tests[k], c, (t1 - t0) / 1000.0, f_obs);
    }
    printf("done\n");
    while (true) tight_loop_contents();
}
