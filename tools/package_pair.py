"""Package the two companion boards for the existing ESP Web Tools installer."""
from pathlib import Path
import json
import re
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
web = root / 'web'
version = re.search(r'#define FW_VERSION "([^"]+)"', (root / 'TamaPoke.ino').read_text())[1]
count = int(re.search(r'#define DEX_COUNT (\d+)', (root / 'dex.h').read_text())[1])
boot = root / 'build/arduino/data/packages/esp32/hardware/esp32/3.3.10/tools/partitions/boot_app0.bin'
packages = []
for board, label in [('175', '1.75 round'), ('216', '2.16 square')]:
    folder = root / 'build' / board / 'firmware'
    app = (folder / 'TamaPoke.ino.bin').read_bytes()
    if (b'Waveshare 2.16 CO5300' in app) != (board == '216'):
        raise SystemExit('Incorrect board profile for ' + board)
    image = (folder / 'TamaPoke.ino.merged.bin').read_bytes()
    chunks = [
        ('bootloader.bin', 0, (folder / 'TamaPoke.ino.bootloader.bin').read_bytes()),
        ('partitions.bin', 0x8000, (folder / 'TamaPoke.ino.partitions.bin').read_bytes()),
        ('boot_app0.bin', 0xe000, boot.read_bytes()),
        ('app.bin', 0x10000, app),
    ]
    for name, offset, data in chunks:
        if not data or image[offset:offset+len(data)] != data:
            raise SystemExit(f'{board} {name} differs from Arduino image')
    packages.append((board, label, chunks, image[:0x10000+len(app)]))

for board, label, chunks, merged in packages:
    directory = web / ('firmware' if board == '175' else 'firmware/216')
    directory.mkdir(parents=True, exist_ok=True)
    parts = []
    for name, offset, data in chunks:
        dest = directory / name
        dest.write_bytes(data)
        parts.append(dict(path=dest.relative_to(web).as_posix(), offset=offset))
    if board == '175':
        (directory / 'tamapoke.bin').write_bytes(merged)
    manifest = dict(name=f'TamaPoke ({label})', version=version, dex_count=count,
                    new_install_prompt_erase=True,
                    builds=[dict(chipFamily='ESP32-S3', parts=parts)])
    path = web / ('manifest.json' if board == '175' else 'manifest-216.json')
    path.write_text(json.dumps(manifest, indent=2) + '\n')
subprocess.run([sys.executable, root / 'tools/check_installer.py'], check=True)
