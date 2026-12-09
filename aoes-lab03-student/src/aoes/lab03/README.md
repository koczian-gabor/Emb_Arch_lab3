# AoES Lab 3 — signal in and out

Source for [Lab 3](../../../docs/Architecture%20Of%20Embedded%20Systems/Labs/03-signal-in-out.md)
(ADC in Session 1, PWM and the loopback in Session 2). Reference station: EP-0172,
Pico 2 W and PicoGremlin, console on the Gremlin UART bridge.

| Directory | Manual | Your work | Target |
|---|---|---|---|
| `01-single/` | §2 baseline | none | `aoes_lab03_single` |
| `02-live/` | §3 | `TODO (1)`, `TODO (2)` | `aoes_lab03_live` |
| `03-units/` | §4 | `TODO (3)`, `TODO (4)` | `aoes_lab03_units` |
| `04-noise/` | Tasks 1, 2, 4, 7 | `TODO A`, `TODO B`, `TODO C`, `TODO D` | `aoes_lab03_noise` |
| `05-tone/` | §5 baseline | none | `aoes_lab03_tone` |
| `06-melody/` | §6 | `TODO (1)`, `TODO (2)` | `aoes_lab03_melody` |
| `07-duty/` | §7 and Task 9 | `TODO (3)`, `TODO S` | `aoes_lab03_duty` |
| `08-counter/` | §8 and Tasks 10–11 | `TODO (4)`, `TODO (5)` | `aoes_lab03_counter` |
| `09-alias/` | Task 13 | `TODO A`, `TODO B` | `aoes_lab03_alias` |

The finished `lab03-acquisition/` project (Task 6) sits beside this directory.

Every unfinished TODO is an `#error`, so the build stops until you finish it.
Complete projects (`01-single`, `05-tone`) build as they are.

```sh
export PICOLAB_BUILD_TYPE=Release
cd 02-live
picolab build
picolab flash build/aoes_lab03_live.elf
picolab monitor
```

Keep your edits outside `build/`. Record the commit with your measurements:
`git rev-parse HEAD`.
