#!/usr/bin/env python3
from pathlib import Path
import sys


def fail(message: str) -> None:
    print(f"FAIL: {message}")
    raise SystemExit(1)


image_path = Path(sys.argv[1] if len(sys.argv) > 1 else "os.img")
if not image_path.is_file():
    fail(f"missing image: {image_path}")

image = image_path.read_bytes()
if len(image) < 1024:
    fail("image is too small")
if image[510:512] != b"\x55\xAA":
    fail("MBR boot signature is missing")
if b"MarkOS" not in image[:512]:
    fail("MarkOS bootloader banner is missing")

print(f"PASS: {image_path} is {len(image)} bytes with a valid MBR signature")
