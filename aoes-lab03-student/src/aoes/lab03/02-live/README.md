# Lab 3 — Section 3 live readout. TODO (1) and (2).

Read X, Y and temperature in turn; convert the temperature count to volts.

Build and run from this directory:

```sh
export PICOLAB_BUILD_TYPE=Release
picolab build
picolab flash build/aoes_lab03_live.elf
picolab monitor
```

Unfinished TODOs stop the build with an `#error` that names them. The manual gives the expected output.
