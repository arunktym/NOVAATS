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

# Four separate parts are written instead of the merged image: the merged image
# spans the whole flash and would overwrite the settings area.
for VARIANT in ospi qspi lilygo-t-embed; do
  ZIP="$(ls "$ARCHIVES"/NOVAATS-*-"$VARIANT".zip | head -n 1)"
  for PART in bootloader partitions; do
    unzip -p "$ZIP" "*/NOVAATS.ino.$PART.bin" > "$OUT/NOVAATS-$VARIANT-$PART.bin"
    test -s "$OUT/NOVAATS-$VARIANT-$PART.bin"
  done
  unzip -p "$ZIP" '*/boot_app0.bin' > "$OUT/NOVAATS-$VARIANT-boot_app0.bin"
  unzip -p "$ZIP" '*/NOVAATS.ino.bin' > "$OUT/NOVAATS-$VARIANT-app.bin"
  test -s "$OUT/NOVAATS-$VARIANT-boot_app0.bin"
  test -s "$OUT/NOVAATS-$VARIANT-app.bin"
  cat > "$OUT/manifest-$VARIANT.json" <<EOF
{
  "name": "NOVAATS",
  "version": "$VERSION",
  "new_install_prompt_erase": true,
  "builds": [
    {
      "chipFamily": "ESP32-S3",
      "parts": [
        { "path": "NOVAATS-$VARIANT-bootloader.bin", "offset": 0 },
        { "path": "NOVAATS-$VARIANT-partitions.bin", "offset": 32768 },
        { "path": "NOVAATS-$VARIANT-boot_app0.bin", "offset": 57344 },
        { "path": "NOVAATS-$VARIANT-app.bin", "offset": 65536 }
      ]
    }
  ]
}
EOF
done
ls -l "$OUT"
