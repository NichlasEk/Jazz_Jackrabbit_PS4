# Jazz Jackrabbit for PlayStation 4

Play the original 1994 Jazz Jackrabbit campaign on PS4 with the OpenJazz engine, OpenOrbis and SDL2. The in-game cheat menu supports invincibility, extra lives and direct level selection.

## Install with EutherPort (folder or ZIP)

1. Install **OpenJazz-PS4-0.06-EutherPort.pkg** and launch **OpenJazz EutherPort**. [Download the EutherPort release](https://github.com/NichlasEk/Jazz_Jackrabbit_PS4/releases/tag/v0.06)
2. Scan the QR code or open the displayed address on a phone or computer on the same local network.
3. Choose your DOS game folder or a ZIP of that folder. A ZIP can contain a wrapper directory and lowercase filenames. Choose an archive containing exactly one installation. Standard stored and Deflate ZIPs up to 128 MiB are supported.
4. Keep the page open until the transfer finishes. The console starts OpenJazz and uses the installed data on subsequent launches. During play, press L3 + R3 for the cheat menu and level select.

The EutherPort package uses title ID `JZEP01994` and stores game resources under `/data/OpenJazz/EutherPort/Jazz/`. Both editions can be installed together. Both downloads include the engine and require the player's own game data.

## Install with FTP

1. Download **OpenJazz-PS4-0.05.pkg** from the [GitHub release](https://github.com/NichlasEk/Jazz_Jackrabbit_PS4/releases/tag/v0.05).
2. On the console, create `/data/OpenJazz/Jazz/`. Copy the contents of your own Jazz Jackrabbit DOS game directory there. Check that the resulting path is `/data/OpenJazz/Jazz/MENU.000`. Use the same guest path in shadPS4 by placing the files under `data/OpenJazz/Jazz/` in its user directory.
3. Install the PKG and launch **Jazz Jackrabbit**. Press L3 + R3 during gameplay to open the cheat menu.

The download contains the engine and license notices. The registered levels, graphics, music and sound files come from your own installation. The public PKG uses the same title ID as the local full-data build. Copy your data before replacing an older installation. [Jazz Jackrabbit Collection on GOG](https://www.gog.com/en/game/jazz_jackrabbit_collection)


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

The full installation used for testing contains **79 regular and secret stages and 30 bonus maps**. The public release discovers stages in the external data directory.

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

To build the EutherPort package, run `python3 OpenJazz/builds/ps4/package.py --eutherport`. CMake fetches the pinned OrbisRecompProvisioner revision. The installer embeds fflate 0.8.2 and works entirely on the local network. [OrbisRecompProvisioner](https://github.com/NichlasEk/OrbisRecompProvisioner/tree/0d60fe2067b54b8b59282abdf887f89461392d13) · [fflate license](OpenJazz/builds/ps4/eutherport/fflate-LICENSE)

To reproduce the FTP package, run `python3 OpenJazz/builds/ps4/package.py --public`. To build a private all-in-one package, pass the directory containing `MENU.000`, `LEVEL0.000` and the other original files. You can also place them in `data/Jazz/` and omit the argument.

```sh
python3 OpenJazz/builds/ps4/package.py "/path/to/Jazz"
```

The output is **`dist/OpenJazz-PS4-0.05-local.pkg`**, title ID **`JAZZ01994`**. Install that single file using your PS4 homebrew package installer. The package includes the selected game resources under `/app0/Jazz`. OpenJazz uses `/data/OpenJazz` for writable configuration and logs. The original game files and locally built packages stay outside version control.

## Compatibility with older OpenOrbis installations

The packaging script checks the converted Orbis ELF for overlapping load segments. If the SDK converter produces duplicates, it builds the pinned converter and repeats the check before packaging. The corrected converter also includes alignment padding when calculating the writable segment's coverage of BSS.

To build the converter for use in other projects, run `bash OpenJazz/builds/ps4/build-create-fself.sh`. The output is `build/create-fself`. To upgrade a shared Linux SDK, back up its existing `bin/linux/create-fself` before installing the corrected executable at that path. [OpenOrbis converter revision](https://github.com/OpenOrbis/create-fself/tree/f2da6229684ce320f673c06fceac9c218f621788)

## Run in shadPS4

The private all-in-one build also creates a runnable app directory. Start the emulator with the following command, substituting your shadPS4 executable if needed.

```sh
shadps4 -g "$PWD/build/app0/eboot.bin"
```

The screenshots above are emulator captures. See the [test notes](EXPERIMENT.md) for the package checks, stages exercised and physical-console test status.

## Credits and licensing

Jazz Jackrabbit was created by Epic MegaGames. This homebrew port builds on AJ Thomson's OpenJazz and the work of Carsten Teibes and the other contributors. The engine sources in this repository are based on [OpenJazz revision a1626f4](https://github.com/AlisterT/openjazz/tree/a1626f4edd4a7af72c54103021790c56d8ecfced).

OpenJazz is licensed under GPL version 2 or later. Bundled libraries and the OpenOrbis linker script retain their own notices. The home-screen icon is an original AI-generated illustration for this port. [Engine license](OpenJazz/COPYING) · [Third-party notices](OpenJazz/doc/licenses.txt) · [SDL-PS4](https://github.com/OpenOrbis/SDL-PS4) · [Icon and generation prompt](docs/icon.md)
