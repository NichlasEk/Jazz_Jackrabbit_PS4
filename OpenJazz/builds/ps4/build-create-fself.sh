#!/usr/bin/env bash
# Build the converter from pinned sources, preserving the input checkout.
set -euo pipefail
script_dir=$(cd "$(dirname "$0")" && pwd)
build_dir=$(cd "$script_dir/../../.." && pwd)/build
revision=f2da6229684ce320f673c06fceac9c218f621788
source_repo="$build_dir/create-fself-source"
mkdir -p "$build_dir"
if [[ ! -d "$source_repo" ]]; then
    git clone --quiet https://github.com/OpenOrbis/create-fself.git "$source_repo"
fi
scratch=$(mktemp -d "$build_dir/fself.XXXXXXXX")
trap 'rm -rf "$scratch"' EXIT
git -C "$source_repo" archive "$revision" | tar -x -C "$scratch"
patch -s -d "$scratch" -p1 < "$script_dir/create-fself-layout.patch"
cd "$scratch/cmd/create-fself"
sed -E 's@\\+@/@g' go.mod > linux.mod
go build -trimpath -modfile linux.mod -o "$scratch/create-fself" .
mv "$scratch/create-fself" "$build_dir/create-fself"
