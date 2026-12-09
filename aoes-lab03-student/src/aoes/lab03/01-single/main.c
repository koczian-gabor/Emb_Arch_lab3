#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

#define ADC_VREF   3.3f
#define ADC_COUNTS 4096.0f   // 12 bits

int main(void) {
    stdio_init_all();
    sleep_ms(2000);                       // allow time to attach the Gremlin UART monitor

    printf("=== Lab 3 step 2: one single SAR conversion ===\n");

    adc_init();                           // power up the ADC block
    adc_gpio_init(26);                    // GP26: disable digital functions,
                                          // hand the pad to the analog mux
    adc_select_input(0);                  // mux -> ADC0 (joystick X)

    uint16_t raw   = adc_read();          // one blocking conversion (~2 us)
    float    volts = raw * ADC_VREF / ADC_COUNTS;

    printf("ADC0 (joystick X): raw = %4u counts -> %.4f V\n", raw, volts);
    printf("One LSB = 3.3 V / 4096 = %.3f mV\n", 1000.0f * ADC_VREF / ADC_COUNTS);
    printf("Done. Reset the board to convert again.\n");

    while (true) tight_loop_contents();
}
