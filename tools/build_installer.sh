#!/bin/sh
# Build the web installer folder: the page, one manifest per variant and the
# merged firmware images of a release.
#
#   tools/build_installer.sh <output folder> <folder with the release archives> <version>
#
# The release archives are the NOVAATS-<tag>-<variant>.zip files of a release.
set -eu

OUT="$1"
ARCHIVES="$2"
VERSION="$3"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"

mkdir -p "$OUT"
cp "$ROOT/docs/install/index.html" "$OUT/"

for VARIANT in ospi qspi lilygo-t-embed; do
  ZIP="$(ls "$ARCHIVES"/NOVAATS-*-"$VARIANT".zip | head -n 1)"
  unzip -p "$ZIP" '*/NOVAATS.ino.merged.bin' > "$OUT/NOVAATS-$VARIANT.bin"
  test -s "$OUT/NOVAATS-$VARIANT.bin"
  cat > "$OUT/manifest-$VARIANT.json" <<EOF
{
  "name": "NOVAATS",
  "version": "$VERSION",
  "new_install_prompt_erase": true,
  "builds": [
    {
      "chipFamily": "ESP32-S3",
      "parts": [{ "path": "NOVAATS-$VARIANT.bin", "offset": 0 }]
    }
  ]
}
EOF
done
ls -l "$OUT"
