#!/usr/bin/env bash
# Harness benchmark for the Prism programme. Builds the codec from the
# working tree, provisions the Kodak-24 corpus from harness-owned code (never
# from the programme's own scripts, which agents may edit), verifies it
# against the pinned SHA-256 list in this folder, and prints the bench.py
# JSON as the last line.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../../.." && pwd)
build=${PRISM_BUILD_DIR:-$root/research/prism/build}
kodak=${KODAK_DIR:-$HOME/.cache/lab/kodak}

cmake -S "$root/research/prism" -B "$build" -DCMAKE_BUILD_TYPE=Release -DPRISM_BUILD_TESTS=OFF >/dev/null
cmake --build "$build" -j"$(nproc)" --target prism >/dev/null

if ! (cd "$kodak" 2>/dev/null && sha256sum --quiet -c "$here/kodak.sha256") >/dev/null 2>&1; then
  mkdir -p "$kodak"
  python3 - "$kodak" >&2 <<'PY'
import io, sys, urllib.request
from PIL import Image
out = sys.argv[1]
for i in range(1, 25):
    url = f"https://r0k.us/graphics/kodak/kodak/kodim{i:02d}.png"
    data = urllib.request.urlopen(urllib.request.Request(url, headers={"User-Agent": "random-lab"}), timeout=60).read()
    im = Image.open(io.BytesIO(data)).convert("RGB")
    w, h = im.size
    open(f"{out}/kodim{i:02d}.ppm", "wb").write(b"P6\n%d %d\n255\n" % (w, h) + im.tobytes())
print("fetched Kodak-24")
PY
  (cd "$kodak" && sha256sum --quiet -c "$here/kodak.sha256") >&2
fi

python3 -I "$here/bench.py" --bin "$build/prism" --kodak "$kodak" --effort 3
