# Maylo Starter

[Başlangıç rehberi (Türkçe)](README.tr.md)

**Want to talk to Maylo?** Try the separate [Realtime voice preview](README.voice.md). The Starter below stays offline.

**A touch-controlled robot face for the M5Stack CoreS3, adapted from a 3D-printed desktop robot.**

▶ **[Watch the original Maylo prototype](https://www.instagram.com/p/Dgq3Ph1IAJE/)** · The video shows the full robot. This repository contains the standalone face firmware.

## From desktop robot to starter project

I built Maylo as a desktop robot and 3D-printed its body. The animated eyes are how it conveys a change in mood: a glance, a wink, or a sleepy expression. I also featured the robot in the opening film for SİGD’s AI-06 workshop.

For the first open-source release, I pulled out the face so anyone with a CoreS3 can try it over USB without printing an enclosure, connecting to Wi-Fi, or creating an account. It’s also a small starting point for experimenting with your own expressions or translations.

## What you can do

- Tap the face to cycle through seven animated expressions: neutral, happy, curious, wink, sleepy, love, and thinking.
- Tap the on-screen button at the bottom to switch between **Türkçe** and **English**. Turkish is the default on first boot; the device stores your choice locally.
- Run entirely offline. The sketch has no network integration and does not use the microphone, speaker, or servos.

The 3D-print files and the full robot firmware are not included. The video is a preview of the original prototype, not a feature demo for this sketch.

## Get it running

1. Use an **M5Stack CoreS3**, the controller used in the StackChan K151, and a USB data cable.
2. In Arduino IDE, install the Espressif **esp32** board package (**3.3.12** tested). In Library Manager, install **M5Unified 0.2.25** and **M5GFX 0.2.32**.
3. Open [MayloStarter.ino](MayloStarter/MayloStarter.ino), select **M5Stack-CoreS3**, and compile. To try it on a board, select its USB port and choose **Upload**. Back up your existing firmware before replacing it.
4. Tap the screen to change expressions. Switch the language and restart the board to check that it remembers your choice.

For Arduino CLI with the dependencies already installed:

```sh
arduino-cli compile --fqbn esp32:esp32:m5stack_cores3 MayloStarter
```

## Where to customize it

- [MayloRobotEyes.h](MayloStarter/MayloRobotEyes.h) draws and animates the eyes. The sketch’s expression list sets the tap order.
- [Language.h](MayloStarter/Language.h) holds both sets of labels and maps screen taps to actions.
- [MayloStarter.ino](MayloStarter/MayloStarter.ino) ties display, touch, and local language storage together.

## What was tested

The CoreS3 build compiled. The host tests cover language switching, saved values, and the sketch’s touch and restart flow using mocks. The physical display and touch behavior have not been verified on hardware for this release. The documentation will be updated once the stable build has been tested on-device and approved for release. Source only; no prebuilt binary is included.

```sh
c++ -std=c++17 tests/language_test.cpp -o /tmp/maylo-language-test
/tmp/maylo-language-test
c++ -std=c++17 -Itests/mocks tests/sketch_test.cpp -o /tmp/maylo-sketch-test
/tmp/maylo-sketch-test
```

## License

Maylo Starter is released under the [MIT License](LICENSE). The eye animations are adapted from the original Maylo project. M5Unified and M5GFX are separate MIT-licensed dependencies; the font comes from M5GFX. No separate image, audio, or font files are bundled.
