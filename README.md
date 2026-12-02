# Jazz Jackrabbit for PlayStation 4

Play the original 1994 Jazz Jackrabbit campaign on PS4 with the OpenJazz engine, OpenOrbis and SDL2. Version **0.04** corrects the executable layout produced by older OpenOrbis SDKs. The in-game cheat menu supports invincibility, extra lives and direct level selection. Bring the files from your own DOS installation to build a single local PKG.

![Jazz running through Diamondus in shadPS4](docs/screenshots/diamondus.png)

## Controls

| Action | DualShock 4 | shadPS4 default keyboard |
| --- | --- | --- |
| Move | D-pad or left stick | Arrow keys or WASD |
| Jump, swim or confirm | Cross | N |
| Fire | Square | V |
| Change weapon | Triangle | C |
| Back or open the game menu | Circle | B |
| Pause | Options | Enter |
| Open or close the cheat menu during play | Click L3 and R3 together | Press X and M together |

## Cheat menu and level select

Open the menu during single-player gameplay. The level clock pauses while you choose. Use up and down to highlight an option, Cross to select and Circle to return.

| Option | Effect |
| --- | --- |
| Invincibility | Toggles damage and death protection for the current player. Falling below the map returns Jazz to his checkpoint. The setting carries over when you change levels in the same game. |
| Extra life | Adds one life per press, up to 99. The menu shows the current count. |
| Level select | Lists the stages found in your copy of the game. Up and down select a stage. Left and right move seven entries at a time. Cross starts the selected stage from its beginning. |
| Resume game | Returns to the current level. |

| Cheat menu | Level select |
| --- | --- |
| ![Invincibility enabled and four lives in shadPS4](docs/screenshots/cheat-menu.png) | ![Level selection with Medivo highlighted in shadPS4](docs/screenshots/level-select.png) |

The full installation used for testing contains **79 regular and secret stages and 30 bonus maps**. The build generates the list from the files it packages.

## Build a local PKG

On Linux, install Git, Python 3, CMake, Ninja, Go, Clang, LLD, llvm-ar, patch and the OpenOrbis PS4 Toolchain with its SDL2 library, sample modules and Linux packaging tools. Set `OO_PS4_TOOLCHAIN` to the SDK directory containing `include/`, `lib/`, `samples/` and `bin/linux/`. [OpenOrbis PS4 Toolchain](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain)

Clone the repository and prepare SDL2. This builds the PS4 joystick driver with a fix for analog sticks that keep moving after returning to center.

```sh
git clone https://github.com/NichlasEk/Jazz_Jackrabbit_PS4.git
cd Jazz_Jackrabbit_PS4
export OO_PS4_TOOLCHAIN=/opt/openorbis/OpenOrbis/PS4Toolchain
bash OpenJazz/builds/ps4/prepare-sdl2.sh
cmake -S OpenJazz -B build/native -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/OpenJazz/builds/ps4/toolchain.cmake" \
  -DOPENJAZZ_SDL2_ARCHIVE="$PWD/build/sdl2/libSDL2.a"
```

Pass the directory containing `MENU.000`, `LEVEL0.000` and the other original files. You can also place them in `data/Jazz/` and omit the argument.

```sh
python3 OpenJazz/builds/ps4/package.py "/path/to/Jazz"
```

The output is **`dist/OpenJazz-PS4-0.04.pkg`**, title ID **`JAZZ01994`**. Install that single file using your PS4 homebrew package installer. The package includes the selected game resources under `/app0/Jazz`. OpenJazz uses `/data/OpenJazz` for writable configuration and logs. The original game files and locally built packages stay outside version control.

## Compatibility with older OpenOrbis installations

The packaging script checks the converted Orbis ELF for overlapping load segments. If the SDK converter produces duplicates, it builds the pinned converter and repeats the check before packaging. The corrected converter also includes alignment padding when calculating the writable segment's coverage of BSS.

To build the converter for use in other projects, run `bash OpenJazz/builds/ps4/build-create-fself.sh`. The output is `build/create-fself`. To upgrade a shared Linux SDK, back up its existing `bin/linux/create-fself` before installing the corrected executable at that path. [OpenOrbis converter revision](https://github.com/OpenOrbis/create-fself/tree/f2da6229684ce320f673c06fceac9c218f621788)

## Run in shadPS4

The packager also creates a runnable app directory. Start the emulator with the following command, substituting your shadPS4 executable if needed.

```sh
shadps4 -g "$PWD/build/app0/eboot.bin"
```

The screenshots above are emulator captures. See the [test notes](EXPERIMENT.md) for the package checks, stages exercised and physical-console test status.

## Credits and licensing

Jazz Jackrabbit was created by Epic MegaGames. This homebrew port builds on AJ Thomson's OpenJazz and the work of Carsten Teibes and the other contributors. The engine sources in this repository are based on [OpenJazz revision a1626f4](https://github.com/AlisterT/openjazz/tree/a1626f4edd4a7af72c54103021790c56d8ecfced).

OpenJazz is licensed under GPL version 2 or later. Bundled libraries and the OpenOrbis linker script retain their own notices. The home-screen icon is an original AI-generated illustration for this port. [Engine license](OpenJazz/COPYING) · [Third-party notices](OpenJazz/doc/licenses.txt) · [SDL-PS4](https://github.com/OpenOrbis/SDL-PS4) · [Icon and generation prompt](docs/icon.md)
