#!/bin/bash
set -e
cd "$(dirname "$0")"
export PATH="/opt/homebrew/bin:/usr/local/bin:$PATH"
python3 tools/emu/unpack.py
emu=tools/emu/tamapoke-emu
if [[ ! -x "$emu" ]] || [[ -n "$(find . -maxdepth 1 \( -name '*.ino' -o -name '*.cpp' -o -name '*.h' \) -newer "$emu" -print -quit)" ]] ||
   [[ -n "$(find tools/emu -maxdepth 1 -type f -newer "$emu" \( -name '*.cpp' -o -name '*.hpp' -o -name '*.h' -o -name '*.sh' -o -name 'genproto.py' \) -print -quit)" ]]; then
  bash tools/emu/build.sh
fi
exec "$emu" --square480 --scale 1 --save tools/emu/tamapoke.nvs.480 "$@"
