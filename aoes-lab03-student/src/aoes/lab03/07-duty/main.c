#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "hardware/pwm.h"

#define LOOP_PWM_PIN 16   // LED/header pin -> jumper -> GP28/ADC2; account for LED loading
                          // verify on the EP-0172 silkscreen!
#define ADC_LOOP_PIN 28   // GP28 = ADC2
#define ADC_LOOP_CH  2

// TODO S (Task 9): average n samples of ADC2, sleeping interval_us after each
// sample. Return the mean code. Use the interval given in the manual.
static double capture_mean(int n, unsigned interval_us) {
    uint64_t sum = 0;

    uint64_t start = time_us_64();

    for (int i = 0; i < n; i++) {
        adc_select_input(ADC_LOOP_CH);
        uint16_t sample = adc_read();
        sum += sample;

        sleep_us(interval_us);
    }

    uint64_t end = time_us_64();

    double mean = (double)sum / n;
    double elapsed_ms = (end - start) / 1000.0;

    printf("   samples=%d interval=%u us actual_time=%.3f ms\n",
           n, interval_us, elapsed_ms);

    return mean;
}

int main(void) {
    stdio_init_all();
    sleep_ms(2000);
    printf("=== Lab 4 step 3: duty sweep on GP%d (loop to GP28) ===\n",
           LOOP_PWM_PIN);

    adc_init();
    adc_gpio_init(ADC_LOOP_PIN);
    gpio_set_function(LOOP_PWM_PIN, GPIO_FUNC_PWM);
    uint slice = pwm_gpio_to_slice_num(LOOP_PWM_PIN);
    uint chan  = pwm_gpio_to_channel(LOOP_PWM_PIN);

    pwm_set_clkdiv_int_frac(slice, 150, 0);   // 150 MHz / 150 = 1 MHz
    pwm_set_wrap(slice, 999);                 // 1 MHz / 1000 = 1 kHz PWM
    pwm_set_enabled(slice, true);
    printf("PWM: div=150 wrap=999 -> f = 1000.000 Hz, 1000 duty steps\n");

    while (true) {
        for (int duty = 0; duty <= 100; duty += 5) {
            // TODO (3): convert duty (a percentage, 0..100) into a compare
            //   level for this slice. wrap is 999, so the period has 1000
            //   steps -> level should run 0..1000 as duty runs 0..100 %.

            //#error "TODO (3) remains: convert duty (0..100 %) into a compare level for wrap 999"
            uint16_t level = (uint16_t)(duty * 10);

            pwm_set_chan_level(slice, chan, level);
            printf("Duty set to %3d %%  (level = %4u / 1000)\n", duty, level);
            sleep_ms(500);
            if (duty % 10 == 0) {
    double m = capture_mean(4096, 89);
    double estimated = 100.0 * m / 4095.0;

    printf("   duty=%d%% mean=%.2f nominal=%.2f%% deviation=%.2f%%\n",
           duty, m, estimated, estimated - duty);

    // Compare sampling intervals at 10%, 50% and 90%.
    if (duty == 10 || duty == 50 || duty == 90) {
        unsigned intervals[] = {53, 199};

        for (int j = 0; j < 2; j++) {
            double comparison = capture_mean(4096, intervals[j]);
            double comparison_duty = 100.0 * comparison / 4095.0;

            printf("   interval=%u us mean=%.2f estimated=%.2f%% deviation=%.2f%%\n",
                   intervals[j],
                   comparison,
                   comparison_duty,
                   comparison_duty - duty);




                }
                }
            }
        }
    }
}