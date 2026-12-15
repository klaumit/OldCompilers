#!/bin/bash

set -e -o pipefail
cd $(dirname "$0")
our_dir="`pwd`"
arcbase="gcc-ia16-toolchain-windows"

if [ -z "$HERE" ]; then
  HERE="$(cd $(dirname $0) && pwd)"
fi
PREFIX_HOST="$HERE/prefix"
PREFIX_WINDOWS="$HERE/prefix-windows"
REDIST_WINDOWS="$HERE/redist-windows"

#cp -Rup "$PREFIX_HOST/ia16-elf/lib" "$PREFIX_WINDOWS/ia16-elf"
#cp -Rup "$PREFIX_HOST/ia16-elf/include" "$PREFIX_WINDOWS/ia16-elf"


if ! [ -d "$REDIST_WINDOWS" ]; then
  mkdir "$REDIST_WINDOWS"
fi

rm -f "$REDIST_WINDOWS/$arcbase.tar.zst"
rm -f "$REDIST_WINDOWS/$arcbase-nosymlink.tar.zst"
rm -f "$REDIST_WINDOWS/$arcbase.zip"

tar --use-compress-program="zstd -19" -h -cvf "$REDIST_WINDOWS/$arcbase.tar.zst" prefix-windows
tar --use-compress-program="zstd -19" -h --hard-dereference -cvf "$REDIST_WINDOWS/$arcbase-nosymlink.tar.zst" prefix-windows
zip -9rD "$REDIST_WINDOWS/$arcbase.zip" prefix-windows
