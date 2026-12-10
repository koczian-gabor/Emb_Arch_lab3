/* Lab 3: finite ADC/DMA blocks. No RTOS, no continuous-capture claim.
 * Ownership: CPU idle -> DMA writes -> CPU reads -> available for next capture.
 * GP26/ADC0 is the EP-0172 joystick X input. No extra jumper is required.
 */
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "hardware/clocks.h"
#include "hardware/dma.h"

#define BLOCK_SAMPLES 256u
#define BLOCKS_PER_REPORT 100u
#define SAMPLE_RATE_HZ 50000u
#ifndef PROCESS_REPEATS
#define PROCESS_REPEATS 64u
#endif
#ifndef CAPTURE_GAP_US
#define CAPTURE_GAP_US 0u
#endif
/* Volatile forces repeated sample reads in the controlled workload variation;
 * DMA completion, not volatile, establishes when the CPU may read the buffer. */
static volatile uint16_t samples[BLOCK_SAMPLES];
static volatile uint32_t retained_sum;

int main(void) {
    stdio_init_all();
    sleep_ms(2000);
    adc_init();
    adc_gpio_init(26);
    adc_select_input(0);
    adc_set_round_robin(0);
    const uint32_t adc_clock = clock_get_hz(clk_adc);
    adc_set_clkdiv((float)adc_clock / SAMPLE_RATE_HZ - 1.0f);
    /* FIFO -> DMA, request on one entry, preserve conversion-error bit 15. */
    adc_fifo_setup(true, true, 1, true, false);
    const uint channel = dma_claim_unused_channel(true);
    dma_channel_config cfg = dma_channel_get_default_config(channel);
    channel_config_set_transfer_data_size(&cfg, DMA_SIZE_16);
    channel_config_set_read_increment(&cfg, false);
    channel_config_set_write_increment(&cfg, true);
    channel_config_set_dreq(&cfg, DREQ_ADC);
    printf("ADC finite blocks: adc_clock=%lu requested_rate=%u samples=%u\n",
           (unsigned long)adc_clock, SAMPLE_RATE_HZ, BLOCK_SAMPLES);
    for (;;) {
        uint64_t capture_us = 0, processing_us = 0;
        uint32_t errors = 0, checksum = 0;
        const uint64_t batch_start = time_us_64();
        for (uint block = 0; block < BLOCKS_PER_REPORT; ++block) {
            adc_fifo_drain();
            dma_channel_configure(channel, &cfg, samples, &adc_hw->fifo,
                                  BLOCK_SAMPLES, true);
            const uint64_t start = time_us_64();
            adc_run(true);
            dma_channel_wait_for_finish_blocking(channel);
            adc_run(false);
            const uint64_t captured = time_us_64();
            /* DMA has finished; only the CPU reads samples until the next start. */
            for (uint i = 0; i < BLOCK_SAMPLES; ++i)
                errors += !!(samples[i] & 0x8000u);
            for (uint repeat = 0; repeat < PROCESS_REPEATS; ++repeat) {
                uint32_t sum = 0;
                for (uint i = 0; i < BLOCK_SAMPLES; ++i)
                    sum += samples[i] & 0x0fffu;
                retained_sum = sum;
                checksum ^= retained_sum;
            }
            const uint64_t processed = time_us_64();
            capture_us += captured - start;
            processing_us += processed - captured;
            sleep_us(CAPTURE_GAP_US);
        }
        const uint64_t elapsed = time_us_64() - batch_start;
        printf("blocks=%u capture_us=%llu process_us=%llu batch_us=%llu "
               "retained_sps=%.1f conversion_errors=%lu checksum=%lu\n",
               BLOCKS_PER_REPORT, (unsigned long long)capture_us,
               (unsigned long long)processing_us, (unsigned long long)elapsed,
               (double)(BLOCKS_PER_REPORT * BLOCK_SAMPLES) * 1000000.0 / elapsed,
               (unsigned long)errors, (unsigned long)checksum);
        /* UART output and this pause are additional gaps between batches. */
        sleep_ms(1000);
    }
}
