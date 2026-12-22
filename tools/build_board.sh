#!/bin/bash
# Build only. No serial port or connected device required.
set -euo pipefail
cd "$(dirname "$0")/.."
export ARDUINO_BUILD_CACHE_PATH="$PWD/build/arduino/cache"
export ARDUINO_DIRECTORIES_DATA="$PWD/build/arduino/data"
export ARDUINO_DIRECTORIES_DOWNLOADS="$PWD/build/arduino/downloads"
export ARDUINO_DIRECTORIES_USER="$PWD/build/arduino/user"
export ARDUINO_BOARD_MANAGER_ADDITIONAL_URLS="https://espressif.github.io/arduino-esp32/package_esp32_index.json"
board=${1:-216}
case "$board" in
  175) flags="" ;;
  216) flags="-DTP_BOARD_216" ;;
  *) echo "Use 175 or 216" >&2; exit 2 ;;
esac
shift
if [[ ${1:-} == --setup ]]; then
  arduino-cli core update-index
  arduino-cli core install esp32:esp32@3.3.10
  arduino-cli lib install "GFX Library for Arduino@1.7.0" SensorLib@0.5.2 XPowersLib@0.3.3
fi
fqbn="esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashSize=16M,PSRAM=opi,PartitionScheme=app3M_fat9M_16MB"
sketch="$PWD/build/$board/TamaPoke"
mkdir -p "$sketch"
for src in *.ino *.h *.cpp; do
  cmp -s "$src" "$sketch/$src" || cp "$src" "$sketch/"
done
arduino-cli compile --fqbn "$fqbn" --build-property "compiler.cpp.extra_flags=$flags" \
  --output-dir "$PWD/build/$board/firmware" "$sketch"
