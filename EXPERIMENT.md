# PS4 port test notes

## 0.01 — first playable build

The release configuration used OpenOrbis, SDL2, the bundled XMP music player and the user's full DOS installation. An SDL thread crashed during startup with the SDK's POSIX semaphore backend in shadPS4. Using SDL's mutex and condition-variable implementation resolved the startup crash. The port uses sceKernelStat to check resource paths and writes its configuration under /data/OpenJazz.

PkgTool validated the package. All 316 game resources matched the originals byte for byte after extraction. In shadPS4 v0.18.0 on Wayland, Turtle Terror loaded LEVEL0.000. Ballistic Bunny loaded LEVEL0.003 during development, and movement and firing were exercised. An isolated capture of the emulator's 48 kHz stereo output contained 188,160 individual PCM samples with a peak amplitude of 14,844.

## 0.02 — in-game cheats

Tested the extracted PKG in shadPS4 using its keyboard-to-controller mapping. L3 + R3 opened the menu, invincibility switched on and holding Cross for 1.3 seconds added exactly one life, from three to four. Selecting Medivo 3 loaded LEVEL2.002. The menu still showed invincibility enabled after the level change. Selecting bonus map 30 loaded BONUSMAP.029. The index contained 109 unique files. The individual damage sources and death conditions still need gameplay coverage.

## 0.03 — home-screen icon

The replacement icon uses the same PNG header format as the OpenOrbis SDL2 sample and the OpenTyrian PS4 icon. It is a non-interlaced, 512 × 512 RGB image with eight bits per channel. The packager checks its header and places it at sce_sys/icon0.png. PkgTool stores it as the ICON0_PNG package entry.

A clean clone built the joystick library and full package using the README commands. PkgTool validated the package. The extracted icon matched the repository asset byte for byte, and its PNG header matched both reference icons. All 316 extracted game resources matched the input files. The extracted executable booted as JAZZ01994 version 0.03 in shadPS4, loaded Diamondus and its music, and opened the cheat menu. The private FTP copy was read back in full and matched the local package.

Physical installation, DualShock 4 input on hardware and a complete campaign playthrough remain unverified.
