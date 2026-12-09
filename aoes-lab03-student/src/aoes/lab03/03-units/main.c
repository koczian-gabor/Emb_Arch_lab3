#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

#define ADC_VREF    3.3f
#define ADC_COUNTS  4096.0f
#define CAL_SAMPLES 200

static uint16_t read_channel(uint input) {
    adc_select_input(input);
    return adc_read();
}

// Average CAL_SAMPLES readings of one channel -> resting center.
static uint16_t calibrate_center(uint input) {
    uint32_t sum = 0;
#error "TODO (3) remains: accumulate CAL_SAMPLES readings into sum and return their mean"
    //           pacing the loop with sleep_us(500), then return the mean.
    //           This accumulate-N-and-divide is the averaging core you reuse
    //           in Task 2 and Task 4 — get it right once here.
    return (uint16_t)(sum / CAL_SAMPLES);
}

// Scale asymmetrically: +100 % at 4095, -100 % at 0,
// 0 % exactly at the measured center.
static float deflection_pct(uint16_t raw, uint16_t center) {
    if (raw >= center)
        return 100.0f * (float)(raw - center) / (float)(4095 - center);
    return -100.0f * (float)(center - raw) / (float)center;
}

int main(void) {
    stdio_init_all();
    sleep_ms(2000);

    adc_init();
    adc_gpio_init(26);
    adc_gpio_init(27);
    adc_set_temp_sensor_enabled(true);

    printf("=== Lab 3 step 4: engineering units ===\n");
    printf("Calibrating center: do NOT touch the stick...\n");

    uint16_t cx = calibrate_center(0);
    uint16_t cy = calibrate_center(1);

    printf("Captured center: X = %u counts, Y = %u counts ", cx, cy);
    printf("(note: not 2048, and not equal)\n");

    while (true) {
        uint16_t x = read_channel(0);
        uint16_t y = read_channel(1);
        uint16_t t = read_channel(4);

        float vt     = t * ADC_VREF / ADC_COUNTS;
        // Use the datasheet temperature relation from the note below.
#error "TODO (4) remains: calculate temp_c from vt using the datasheet formula"

        printf("\rX %+7.1f %%   Y %+7.1f %%   T %5.1f C   ",
               deflection_pct(x, cx), deflection_pct(y, cy), temp_c);
        stdio_flush();
        sleep_ms(50);
    }
}
