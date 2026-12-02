#!/usr/bin/env bash
# Build the joystick object used for the PS4 port against OpenOrbis headers.
set -euo pipefail
script_dir=$(cd "$(dirname "$0")" && pwd)
build_dir=$(cd "$script_dir/../../.." && pwd)/build/sdl2
sdk=${OO_PS4_TOOLCHAIN:-/opt/openorbis/OpenOrbis/PS4Toolchain}
revision=7774cf3e7d04448c44d569c50d1f9a4532a2efe7
mkdir -p "$build_dir"
source_repo=${1:-"$build_dir/upstream"}
if [[ $# == 0 && ! -d "$source_repo" ]]; then
    git clone --quiet https://github.com/OpenOrbis/SDL-PS4.git "$source_repo"
fi
scratch=$(mktemp -d "$build_dir/work.XXXXXXXX")
trap 'rm -rf "$scratch"' EXIT
git -C "$source_repo" archive "$revision" | tar -x -C "$scratch"
patch -s -d "$scratch" -p1 < "$script_dir/sdl2-joystick.patch"
clang --target=x86_64-pc-freebsd12-elf -fPIC -O2 -D__PS4__ -D__ORBIS__ \
    -isysroot "$sdk" -isystem "$sdk/include" -I "$scratch/include" \
    -c "$scratch/src/joystick/ps4/SDL_sysjoystick.c" -o "$scratch/SDL_sysjoystick.c.o"
cp "$sdk/lib/libSDL2.a" "$scratch/libSDL2.a"
llvm-ar r "$scratch/libSDL2.a" "$scratch/SDL_sysjoystick.c.o"
mv "$scratch/libSDL2.a" "$build_dir/libSDL2.a"
