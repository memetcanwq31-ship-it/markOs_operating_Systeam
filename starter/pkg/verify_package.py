#!/usr/bin/env python3
import argparse
import hashlib
import hmac
import json
from pathlib import Path


class SignedPackageVerifier:
    def __init__(self, key_path: str):
        self.key = Path(key_path).read_text(encoding="utf-8").strip().encode("utf-8")

    def canonical(self, payload):
        return json.dumps(payload, sort_keys=True, separators=(",", ":")).encode("utf-8")

    def sign(self, payload):
        return hmac.new(self.key, self.canonical(payload), hashlib.sha256).hexdigest()

    def verify(self, manifest_path: str, signature_path: str):
        manifest = json.loads(Path(manifest_path).read_text(encoding="utf-8"))
        expected = self.sign(manifest)
        signed = Path(signature_path).read_text(encoding="utf-8").strip()
        return hmac.compare_digest(expected, signed)


def main():
    p = argparse.ArgumentParser(description="MarkOS signed package verifier")
    p.add_argument("--manifest", required=True)
    p.add_argument("--signature", required=True)
    p.add_argument("--key", required=True)
    args = p.parse_args()

    verifier = SignedPackageVerifier(args.key)
    ok = verifier.verify(args.manifest, args.signature)
    print({"verified": ok})


if __name__ == "__main__":
    main()
