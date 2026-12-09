#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

#define BUZZER_PIN 13   // EP-0172 buzzer, PWM slice 6 channel B

// Configure the pin's PWM slice for freq (Hz) and duty (0.0..1.0).
// Returns the theoretical output frequency actually achieved.
static float pwm_set_freq_duty(uint pin, float freq, float duty) {
    uint slice = pwm_gpio_to_slice_num(pin);
    uint chan  = pwm_gpio_to_channel(pin);
    uint32_t f_sys = clock_get_hz(clk_sys);            // 150 000 000 on Pico 2

    // Smallest integer divider that keeps wrap within 16 bits:
    uint32_t div  = (uint32_t)(f_sys / (freq * 65536.0f)) + 1;
    uint32_t wrap = (uint32_t)(f_sys / (div * freq)) - 1;
    uint32_t level = (uint32_t)((wrap + 1) * duty + 0.5f);

    pwm_set_clkdiv_int_frac(slice, div, 0);
    pwm_set_wrap(slice, (uint16_t)wrap);
    pwm_set_chan_level(slice, chan, (uint16_t)level);
    pwm_set_enabled(slice, true);

    float f_actual = (float)f_sys / ((float)div * (wrap + 1));
    printf("PWM pin %u (slice %u, chan %c): div=%u wrap=%u level=%u\n",
           pin, slice, chan ? 'B' : 'A',
           (unsigned)div, (unsigned)wrap, (unsigned)level);
    printf("  -> f = %lu / (%u x %u) = %.3f Hz (target %.3f Hz), duty %.1f %%\n",
           (unsigned long)f_sys, (unsigned)div, (unsigned)(wrap + 1),
           f_actual, freq, duty * 100.0f);
    return f_actual;
}

int main(void) {
    stdio_init_all();
    sleep_ms(2000);                 // allow time to attach the Gremlin UART monitor
    printf("=== Lab 4 step 1: one tone, 440 Hz at 1%% duty ===\n");

    gpio_set_function(BUZZER_PIN, GPIO_FUNC_PWM);
    pwm_set_freq_duty(BUZZER_PIN, 440.0f, 0.01f);

    while (true) tight_loop_contents();
}
