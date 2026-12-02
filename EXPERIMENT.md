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

## 0.04 — executable layout on physical PS4

The installed 0.03 package matched the delivered SHA-256. Its two PRX modules matched the SDK originals, including their filenames and paths. Seven seconds after the installed package's FTP timestamp, the shell reported CE-41839-5 on system software 13.52. The error record belonged to the shell, contained no detailed loader report and did not name the failing game. No OpenJazz application log or core dump was available.

Converting the same Jazz ELF with the bundled converter reproduced two identical writable PT_LOAD entries at 0x2c8000. The updated converter emitted one. A comparison with the OpenTyrian ELF also exposed a 24-byte alignment gap before BSS. The local converter patch uses the end address of BSS, preserving OpenTyrian's original writable extent of 0x17f200 bytes. The Jazz packager independently checks load ranges before accepting a binary.

The shared Linux SDK converter was updated after the two-fixture comparison. A physical launch test of the corrected Jazz package remains pending.

OpenTyrian produced byte-identical OELF and eboot files with the original and final converters. The validated 0.04 Jazz PKG was extracted and booted in shadPS4. Diamondus and its music loaded. A full FTP readback of the new package matched SHA-256 f95ec609ee0f31f03642746cc2f771633185fd280646701d5b4d6abcb542b0ae.

The user subsequently confirmed that the 0.04 full-data package works on their physical PS4.

## 0.05 — public engine release

The public package uses a fresh staging directory and an external game path. Extraction showed only the executable, replacement modules, package metadata, icon and license notices. No DOS game resources or prebuilt level catalog were present. In shadPS4 the extracted 0.05 executable loaded Diamondus (LEVEL0.000) and its music from /data/OpenJazz/Jazz/. The level selector discovered 109 stages in the separately supplied full installation. Physical verification applies to the private 0.04 package.

## 0.06 — EutherPort folder and ZIP import

Firefox uploaded the full DOS installation to the extracted EutherPort PKG running in shadPS4. The folder and ZIP tests each started with an empty game directory. The Deflate ZIP had lowercase filenames under `dos/jazz/`. Both imports produced 316 resources identical to the local originals. A ZIP containing only a README produced an error and allowed another selection. The release PKG passed PkgTool validation and contained the engine, setup page, artwork, modules and notices.

The initial handoff to SDL exposed a second process-wide audio initialization. The EutherPort build now reuses the successful initialization and exits the HTTP accept loop after the final response. The game loaded Diamondus after upload, and a subsequent launch skipped the installer. L3 + R3 opened the cheat menu in the level. Hardware testing of this edition is pending.
