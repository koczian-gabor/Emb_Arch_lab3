#include <stdio.h>
#include <math.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

#define BUZZER_PIN 13
#define NOTE_MS    300

typedef struct { const char *name; uint8_t midi; } note_t;

// Ode to Joy, first phrase. midi == 0 means rest.
static const note_t melody[] = {
    {"E4", 64}, {"E4", 64}, {"F4", 65}, {"G4", 67},
    {"G4", 67}, {"F4", 65}, {"E4", 64}, {"D4", 62},
    {"C4", 60}, {"C4", 60}, {"D4", 62}, {"E4", 64},
    {"E4", 64}, {"D4", 62}, {"D4", 62}, {"--",  0},
};
#define MELODY_LEN (sizeof melody / sizeof melody[0])

static volatile int note_index = -1;    // written by ISR, read by main

static float midi_to_freq(uint8_t n) {
    return 2.0f * 440.0f * powf(2.0f, (n - 69) / 12.0f);
}

// Same helper as in Section 5, silent version (no printf — it runs in an ISR)
static void set_tone(uint pin, float freq, float duty) {
    uint slice = pwm_gpio_to_slice_num(pin);
    uint chan  = pwm_gpio_to_channel(pin);
    if (freq <= 0.0f) {                       // rest: 0% duty, output low
        pwm_set_chan_level(slice, chan, 0);
        return;
    }
    uint32_t f_sys = clock_get_hz(clk_sys);
    uint32_t div   = (uint32_t)(f_sys / (freq * 65536.0f)) + 1;

    // TODO (1): compute wrap so the slice runs at `freq`.
    //   Recall f_pwm = f_sys / (div * (wrap + 1)), so solve for wrap.
    //   Use the same -1 integer truncation as your baseline helper.
    uint32_t wrap = (uint32_t)(f_sys / (div * freq)) - 1;
    //uint32_t wrap = 0;

    pwm_set_clkdiv_int_frac(slice, div, 0);
    pwm_set_wrap(slice, (uint16_t)wrap);
    pwm_set_chan_level(slice, chan, (uint16_t)((wrap + 1) * duty));
    pwm_set_enabled(slice, true);
}

static bool next_note_cb(struct repeating_timer *t) {
    static int i = 0;
    set_tone(BUZZER_PIN,
             melody[i].midi ? midi_to_freq(melody[i].midi) : 0.0f, 0.01f);
    note_index = i;                            // tell main() what changed

    // TODO (2): advance i to the next note, wrapping back to 0 at the end
    //   of the melody so the tune loops forever.
//#error "TODO (2) remains: advance i and wrap it at MELODY_LEN"
    // i = ...

    return true;                               // keep the timer repeating
}

int main(void) {
    stdio_init_all();
    sleep_ms(2000);
    printf("=== Lab 4 step 2: melody from a repeating timer ===\n");
    printf("Note advance happens in the timer ISR; printing happens here.\n");

    gpio_set_function(BUZZER_PIN, GPIO_FUNC_PWM);

    struct repeating_timer timer;
    // Negative period = fixed interval between callback STARTS (Lab 2 lesson:
    // the schedule does not drift even if the callback takes time).
    add_repeating_timer_ms(-NOTE_MS, next_note_cb, NULL, &timer);

    int last = -1;
    while (true) {
        if (note_index != last) {
            last = note_index;
            const note_t *n = &melody[last];
            printf("Now playing [%2d/%u]: %-2s  %7.2f Hz\n",
                   last + 1, (unsigned)MELODY_LEN, n->name,
                   n->midi ? midi_to_freq(n->midi) : 0.0f);
        }
        tight_loop_contents();
    }
}
