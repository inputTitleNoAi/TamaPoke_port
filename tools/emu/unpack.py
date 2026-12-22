"""Populate the emulator SD directory from the fork's bundled TPAK files."""
from pathlib import Path
import re
import struct

root = Path(__file__).resolve().parents[2]
dest = root / 'tools/sdcard/mons'
dest.mkdir(parents=True, exist_ok=True)
packs = sorted((root / 'web').glob('sprites-*.pak'))
if not packs:
    raise SystemExit('Missing web/sprites-*.pak')
for pack in packs:
    with pack.open('rb') as f:
        magic, count = struct.unpack('<4sH', f.read(6))
        if magic != b'TPAK':
            raise ValueError(pack)
        entries = []
        for _ in range(count):
            name = f.read(f.read(1)[0]).decode('ascii')
            if not re.fullmatch(r'mons/[\w-]+\.bin', name):
                raise ValueError(name)
            size, = struct.unpack('<I', f.read(4))
            entries.append((dest / Path(name).name, size))
        if f.tell() + sum(size for _, size in entries) != pack.stat().st_size:
            raise ValueError(pack)
        for path, size in entries:
            if path.exists():  # preserve locally generated sprites
                f.seek(size, 1)
            else:
                with path.open('xb') as out:
                    out.write(f.read(size))
