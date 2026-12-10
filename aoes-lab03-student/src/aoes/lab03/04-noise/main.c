#include <math.h>
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

#define ADC_VREF   3.3f
#define N_RAW      1000
#define N_OUT      256

static uint16_t raw_x[N_RAW], raw_y[N_RAW];
static uint16_t blocks[N_OUT];
static uint16_t filtered[N_RAW];

static uint16_t read_x(void) { adc_select_input(0); return adc_read(); }
static uint16_t read_y(void) { adc_select_input(1); return adc_read(); }

// Advance the schedule by 1 ms and wait for it. Call once per raw sample.
static void pace(uint64_t *next) {
    *next += 1000;
    while (time_us_64() < *next) tight_loop_contents();
}

// TODO D (Task 1): for three seconds, sample X at 1 kHz. Once per second, print the
// minimum, the maximum and the spread of that second, then reset them.
static void rest_minmax(void) {
    uint16_t min_x = 4095;
    uint16_t max_x = 0;
    uint64_t next = time_us_64();

    for (int i = 0; i < 3000; i++) {
        uint16_t x = read_x();

        if (x < min_x) {
            min_x = x;
        }

        if (x > max_x) {
            max_x = x;
        }

        if ((i + 1) % 1000 == 0) {
            printf("X channel, samples=1000, min=%u, max=%u, spread=%u\n",
                   min_x, max_x, max_x - min_x);

            min_x = 4095;
            max_x = 0;
        }

        pace(&next);
    }
}


// TODO A (Tasks 2 and 4): print mean, sigma, min, max and peak-to-peak for the
// n codes in b, then a text histogram of the codes. Scale every bar so the
// tallest bucket is 40 characters. See the Task 2 hint in the manual.
static void print_stats(const char *tag, const uint16_t *b, int n) {

    double sum = 0.0;
    double mean, variance = 0.0, sigma;

    uint16_t min = 4095;
    uint16_t max = 0;

    // Calculate mean, minimum and maximum
    for (int i = 0; i < n; i++) {
        sum += b[i];

        if (b[i] < min) min = b[i];
        if (b[i] > max) max = b[i];
    }

    mean = sum / n;

    // Calculate standard deviation
    for (int i = 0; i < n; i++) {
        double diff = b[i] - mean;
        variance += diff * diff;
    }

    variance /= n;
    sigma = sqrt(variance);

    printf("\n=== %s ===\n", tag);
    printf("Mean:       %.2f\n", mean);
    printf("Sigma:      %.2f\n", sigma);

    // Task3
    if (sigma > 0.0) {
        double metric = 12.0 - log2(sigma);

        printf("DC noise bit metric: %.2f bits (sigma = %.2f counts)\n",
            metric, sigma);

        printf("For this DC capture, the DC noise bit metric is %.2f, calculated from sigma = %.2f counts. It is a rest-noise shorthand, not a SINAD-based ENOB.\n",
            metric, sigma);
    } else {
        printf("DC noise bit metric: identical codes (sigma = 0)\n");
    }
    // end Task 3

    printf("Min:        %u\n", min);
    printf("Max:        %u\n", max);
    printf("Peak-to-peak: %u\n", max - min);

    // Histogram
    #define BINS 21
    int histogram[BINS] = {0};

    for (int i = 0; i < n; i++) {
        int bin = (int)((double)(b[i] - min) * BINS /
                        ((double)max - min + 1));

        if (bin >= BINS) bin = BINS - 1;
        histogram[bin]++;
    }

    int largest = 0;

    for (int i = 0; i < BINS; i++) {
        if (histogram[i] > largest)
            largest = histogram[i];
    }

    printf("\nHistogram:\n");

    for (int i = 0; i < BINS; i++) {
        int bar = largest > 0 ?
                  histogram[i] * 40 / largest : 0;

        printf("%4d | ", i);

        for (int j = 0; j < bar; j++) {
            printf("#");
        }

        printf(" (%d)\n", histogram[i]);
    }
}

// TODO B (Task 4): fill dst with count non-overlapping means of n raw X samples.
// Take one raw sample per millisecond, using pace(). Return the elapsed time in µs.
static uint64_t average_blocks(int n, uint16_t *dst, int count) {
    uint64_t start = time_us_64();
    uint64_t next = start;

    for (int i = 0; i < count; i++) {
        uint64_t sum = 0;

        for (int j = 0; j < n; j++) {
            uint16_t sample = read_x();
            sum += sample;

            pace(&next);
        }

        dst[i] = (uint16_t)((sum + n / 2) / n);
    }

    uint64_t end = time_us_64();

    return end - start;
}

/*
// TODO C (Task 7): y[n] = y[n-1] + alpha * (x[n] - y[n-1]), starting with y[0] = x[0].
static void ema(const uint16_t *x, uint16_t *y, int n, float alpha) {
#error "TODO C remains: implement the recursive first-order filter"
}
*/

int main(void) {
    stdio_init_all();
    sleep_ms(2000);
    adc_init();
    adc_gpio_init(26);
    adc_gpio_init(27);

    printf("=== Lab 3 noise: Tasks 1, 2, 4 and 7 ===\n");

    // Task 1: minimum and maximum of X, once per second.
    rest_minmax();

    uint64_t next = time_us_64();

    // Task 2: capture 1000 samples per axis at 1 kHz, then analyse.
    next = time_us_64();
    for (int i = 0; i < N_RAW; i++) { raw_x[i] = read_x(); pace(&next); }
    for (int i = 0; i < N_RAW; i++) { raw_y[i] = read_y(); pace(&next); }
    print_stats("X raw", raw_x, N_RAW);
    print_stats("Y raw", raw_y, N_RAW);

    // Task 4: averaging factors. Each arm prints its own statistics and rate.
    int factors[3] = {1, 16, 64};
    for (int a = 0; a < 3; a++) {
        uint64_t us = average_blocks(factors[a], blocks, N_OUT);
        char tag[16];
        snprintf(tag, sizeof tag, "%dx", factors[a]);
        print_stats(tag, blocks, N_OUT);
        printf("   %dx rate = %.1f output samples/s (%d outputs in %.3f s)\n",
               factors[a], N_OUT * 1e6 / us, N_OUT, us / 1e6);
    }

    /*
    // Task 7: first-order filter on the X capture, after the warm-up.
    ema(raw_x, filtered, N_RAW, 1.0f / 8.0f);
    print_stats("alpha=1/8 after 40-sample warm-up", filtered + 40, N_RAW - 40);
    ema(raw_x, filtered, N_RAW, 1.0f / 32.0f);
    print_stats("alpha=1/32 after 160-sample warm-up", filtered + 160, N_RAW - 160);
    */

    printf("done\n");
    while (true) tight_loop_contents();
}
