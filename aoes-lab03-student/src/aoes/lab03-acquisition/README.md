# Lab 3 — Acquisition and Buffering

**Executable:** `aoes_lab03_acquisition`. **Station:** EP-0172 / Pico 2 W,
GP26/ADC0 joystick, Gremlin UART0. No added jumper is needed for the baseline.

Use the shared [build/evidence workflow](../README.md). From this directory:

```sh
PICOLAB_BUILD_TYPE=Release picolab build -v
picolab flash build/aoes_lab03_acquisition.elf
picolab monitor
```

`main.c` configures ADC FIFO -> DREQ-paced DMA -> a 256-element `uint16_t` array.
Acquisition stops before the CPU reads the block. The next capture starts only
after processing completes. The program reports 100-block capture, processing
and batch spans; its UART output and one-second pause add inter-batch gaps.

Change `CAPTURE_GAP_US` and `PROCESS_REPEATS` separately as directed by the manual.
Volatile sample reads retain the controlled repeated-work experiment; DMA
completion supplies ownership, not volatile. Conversion error flags do not
constitute a missing-sample detector. Report within-frame sampling separately
from retained samples per batch-second. Continuous capture is not implemented.

For the later waveform loopback, update both the GPIO initialization and ADC
input selection to GP28/ADC2. Never drive the GP26/27 joystick inputs with PWM.
The shared `../instruments/timing/` harness brackets `adc_read()` independently of this
DMA experiment. Both experiments use the same clock/units/evidence vocabulary.

Review baseline: preserve source/settings/ELF and collect fresh board evidence
before using its numbers as a reference for students.
