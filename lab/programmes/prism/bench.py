#!/usr/bin/env python3
"""Independent Prism benchmark, run by the lab harness (never by the agent's
own numbers): encode each Kodak-24 image with the freshly built codec, decode
it, require a pixel-exact round trip, and report mean per-sample bpp
(8 * compressed bytes / (width * height * 3)).

Usage: bench.py --bin PATH --kodak DIR [--effort N] [--limit N]
Prints a progress line per image and a final JSON line:
  {"value": <mean per-sample bpp>, "detail": {...}}
Exits nonzero if any image fails to round-trip or the corpus is incomplete.
"""

import argparse
import json
import subprocess
import sys
import tempfile
import time
from pathlib import Path


def read_ppm(path: Path):
    data = path.read_bytes()
    fields, i = [], 0
    while len(fields) < 4:
        while data[i:i + 1].isspace():
            i += 1
        if data[i:i + 1] == b"#":
            while data[i:i + 1] not in (b"\n", b""):
                i += 1
            continue
        j = i
        while not data[j:j + 1].isspace():
            j += 1
        fields.append(data[i:j])
        i = j
    if fields[0] != b"P6" or int(fields[3]) != 255:
        raise ValueError(f"{path}: expected 8-bit P6 PPM")
    w, h = int(fields[1]), int(fields[2])
    pixels = data[i + 1:i + 1 + w * h * 3]
    if len(pixels) != w * h * 3:
        raise ValueError(f"{path}: truncated pixel data")
    return w, h, pixels


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--bin", required=True)
    ap.add_argument("--kodak", required=True)
    ap.add_argument("--effort", type=int, default=3)
    ap.add_argument("--limit", type=int, default=0, help="only the first N images (smoke test)")
    args = ap.parse_args()

    images = sorted(Path(args.kodak).glob("kodim*.ppm"))
    if args.limit:
        images = images[:args.limit]
    elif len(images) != 24:
        print(f"expected 24 Kodak images in {args.kodak}, found {len(images)}", file=sys.stderr)
        return 2

    per_image, total_bits, total_samples = {}, 0, 0
    started = time.time()
    with tempfile.TemporaryDirectory() as tmp:
        for img in images:
            w, h, src = read_ppm(img)
            enc = Path(tmp) / (img.stem + ".prism")
            dec = Path(tmp) / (img.stem + ".dec.ppm")
            subprocess.run([args.bin, "enc", str(img), str(enc), "--effort", str(args.effort)],
                           check=True, stdout=subprocess.DEVNULL, timeout=600)
            subprocess.run([args.bin, "dec", str(enc), str(dec)],
                           check=True, stdout=subprocess.DEVNULL, timeout=600)
            dw, dh, out = read_ppm(dec)
            if (dw, dh) != (w, h) or out != src:
                print(f"ROUND TRIP FAILED: {img.name}", file=sys.stderr)
                return 1
            size = enc.stat().st_size
            bpp = 8.0 * size / (w * h * 3)
            per_image[img.stem] = round(bpp, 5)
            total_bits += 8 * size
            total_samples += w * h * 3
            print(f"{img.stem}: {size} bytes, {bpp:.4f} bpp per sample", flush=True)

    mean = sum(per_image.values()) / len(per_image)
    result = {
        "value": round(mean, 5),
        "detail": {
            "unit": "mean per-sample bpp (lower is better)",
            "effort": args.effort,
            "images": len(per_image),
            "pooled_bpp": round(total_bits / total_samples, 5),
            "seconds": round(time.time() - started, 1),
            "per_image": per_image,
        },
    }
    print(json.dumps(result))
    return 0


if __name__ == "__main__":
    sys.exit(main())
