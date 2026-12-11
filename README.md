# Maylo Starter

An offline, touch-controlled robot face for the M5Stack CoreS3 used in the StackChan K151. This is a small standalone edition, not a drop-in replacement for the full Maylo firmware. It uses no Wi-Fi, BLE, microphones, remote services, APIs, or accounts.

- Tap the face area to cycle through seven animated expressions.
- Tap the button at the bottom to switch between Türkçe and English. The choice is saved locally.
- Face UI only; no servo movement, voice, or remote control.

## Build

Install the ESP32 core (tested with 3.3.12) through Arduino Boards Manager and M5Unified (0.2.25) and M5GFX (0.2.32) through Library Manager. Open `MayloStarter/MayloStarter.ino`, select M5Stack-CoreS3, and compile. CLI equivalent (with the dependencies already installed):

```sh
arduino-cli compile --fqbn esp32:esp32:m5stack_cores3 MayloStarter
```

Host-side tests for language switching, stored values, and touch routing:

```sh
c++ -std=c++17 tests/language_test.cpp -o /tmp/maylo-language-test
/tmp/maylo-language-test
```

## Credits and licensing

Maylo Starter is released under the [MIT License](LICENSE).

Maylo’s eye rendering was adapted from the original Maylo project. This sketch uses M5Stack’s MIT-licensed M5Unified and M5GFX as external dependencies; their code is not bundled. The UI uses an M5GFX-provided font. No separate images, sounds, or fonts are bundled.

This is a source-only release; no firmware binary is bundled. The Arduino build and
host-side simulated setup/touch/restart flow were tested. Physical display,
touch, and restart behavior still need an on-device smoke test.

An additional host test exercises the sketch's actual setup and loop with device
and preferences mocks:

```sh
c++ -std=c++17 -Itests/mocks tests/sketch_test.cpp -o /tmp/maylo-sketch-test
/tmp/maylo-sketch-test
```
