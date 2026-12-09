#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

#define ADC_VREF   3.3f
#define ADC_COUNTS 4096.0f

static uint16_t read_channel(uint input) {
#error "TODO (1) remains: select the ADC mux input and return one conversion"
    //           Two calls — the same two from the baseline in Section 2.
}

int main(void) {
    stdio_init_all();
    sleep_ms(2000);

    adc_init();
    adc_gpio_init(26);                    // ADC0 = joystick X
    adc_gpio_init(27);                    // ADC1 = joystick Y
    adc_set_temp_sensor_enabled(true);    // ADC4 = on-chip temperature

    printf("=== Lab 3 step 3: live readout — move the stick ===\n");

    while (true) {
        uint16_t x = read_channel(0);
        uint16_t y = read_channel(1);
        uint16_t t = read_channel(4);

// Replace this guard with the counts-to-volts conversion you used in the baseline.
#error "TODO (2) remains: convert temperature count t to volts and store it in vt"
        float temp_c = 27.0f - (vt - 0.706f) / 0.001721f;   // datasheet formula

        printf("\rX %4u (%.3f V)   Y %4u (%.3f V)   T %5.1f C   ",
               x, x * ADC_VREF / ADC_COUNTS,
               y, y * ADC_VREF / ADC_COUNTS,
               temp_c);
        stdio_flush();                    // \r line has no \n, force it out
        sleep_ms(50);
    }
}
