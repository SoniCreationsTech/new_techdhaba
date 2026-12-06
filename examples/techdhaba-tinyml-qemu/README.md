# TechDhaba TinyML motor demo

A Zephyr application for `qemu_x86` that classifies simulated vibration
windows and prints a virtual LED state to the emulated serial console.

## Run on QEMU

With an initialized Zephyr workspace, Zephyr SDK with QEMU host tools, and
the Python environment for West active, run these from this project directory:

```sh
python3 train.py
west build -p always -b qemu_x86 -d build .
west build -d build -t run
```

The generated model header is included, so retraining is optional. Exit QEMU
with Ctrl+A, then X. If West says the project is outside a workspace, unpack
this project inside your existing Zephyr workspace and run from there.

[Zephyr qemu_x86 documentation](https://docs.zephyrproject.org/latest/boards/qemu/x86/doc/index.html)

## Expected console output

```text
TechDhaba TinyML motor demo [SIMULATED]
steady | features=(12,12) | NORMAL | virtual LED OFF | PASS
strong vibration | features=(38,37) | UNUSUAL | virtual LED ON | PASS
Demo self-check: PASS
```

## What the model learns

Python generates 128 labeled windows per class and learns the average feature
pair for each class. Each pair contains mean absolute deviation from the window
mean and mean absolute change between adjacent samples. Training and inference
use identical integer rounding. The trained model is four integer constants in
src/model.h. The C app extracts the same two features from each new window,
then predicts the class with the smaller squared Euclidean distance. A tie
defaults to normal. There are no external ML libraries or networking calls.

The two test windows are separate from the generated training set. The PASS
lines check these specific cases only. The synthetic classes mainly differ
in vibration strength, so this demo does not establish an advantage over
a simple amplitude threshold or validate real machinery fault detection.

## Host smoke test

```sh
cc -std=c11 -Wall -Wextra -Werror src/main.c -o /tmp/techdhaba-tinyml
/tmp/techdhaba-tinyml
```

The host test runs the same feature extractor and classifier and exits nonzero
on a failed case. The Zephyr build instead uses printk for its console output.

## Moving to a real motor

Replace the fixed windows with samples from a securely mounted accelerometer.
Use a fixed sampling rate appropriate for the vibration frequencies you need
to capture. Collect and label separate sessions across motor speeds and loads,
fit the centroids on the training sessions, and measure false alarms and misses
on held-out sessions. Replace the virtual LED print with a Zephyr GPIO output.

## Interactive browser simulation

Open [simulator.html](simulator.html) as a local file in your browser.
The two presets use the firmware's exact test windows. The slider generates
additional synthetic windows. The waveform, feature values, squared distances
and virtual LED update as the input changes. Everything runs offline.
Training regenerates the embedded centroids for both the C app and the browser.
