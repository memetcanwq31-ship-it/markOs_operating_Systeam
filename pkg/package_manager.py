#!/usr/bin/env python3
import argparse
import hashlib
import hmac
import json
import os
import shutil
import tarfile
import tempfile
import urllib.request
from pathlib import Path


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as fp:
        for chunk in iter(lambda: fp.read(65536), b""):
            h.update(chunk)
    return h.hexdigest()


def download_file(url: str, dest: Path) -> None:
    with urllib.request.urlopen(url, timeout=30) as response, open(dest, "wb") as fp:
        shutil.copyfileobj(response, fp)


def github_release_url(owner: str, repo: str, tag: str, asset: str) -> str:
    return f"https://github.com/{owner}/{repo}/releases/download/{tag}/{asset}"


def verify_hmac(payload: dict, signature: str, key: bytes) -> bool:
    canonical = json.dumps(payload, sort_keys=True, separators=(",", ":")).encode("utf-8")
    digest = hmac.new(key, canonical, hashlib.sha256).hexdigest()
    return hmac.compare_digest(digest, signature)


def install_archive(archive_path: Path, root: Path) -> None:
    root.mkdir(parents=True, exist_ok=True)
    with tarfile.open(archive_path, "r:gz") as tf:
        tf.extractall(path=root)


def cmd_list(args):
    print(f"Repository: {args.repo}")
    print(f"Tag: {args.tag}")
    print("Packages available via GitHub release index:")
    print("- markos-core.pkg")
    print("- markos-shell.pkg")


def cmd_install(args):
    repo = args.repo
    tag = args.tag
    asset = args.asset
    owner, repo_name = repo.split("/", 1)

    url = github_release_url(owner, repo_name, tag, asset)
    tmpdir = Path(tempfile.mkdtemp(prefix="markos_pkg_"))
    archive = tmpdir / asset
    print(f"Downloading: {url}")
    download_file(url, archive)

    if args.sha256:
        actual = sha256_file(archive)
        if actual != args.sha256:
            raise SystemExit(f"Checksum mismatch: expected {args.sha256}, got {actual}")

    if args.signature and args.key:
        key = Path(args.key).read_bytes().strip()
        with open(args.signature, "r", encoding="utf-8") as fp:
            sig = fp.read().strip()
        manifest = {"asset": asset, "repo": repo, "tag": tag, "sha256": sha256_file(archive)}
        ok = verify_hmac(manifest, sig, key)
        if not ok:
            raise SystemExit("Signature verification failed.")

    install_root = Path(args.root)
    install_archive(archive, install_root)
    print(f"Installed package to: {install_root}")


def cmd_verify(args):
    key = Path(args.key).read_bytes().strip()
    manifest = json.loads(Path(args.manifest).read_text(encoding="utf-8"))
    sig = Path(args.signature).read_text(encoding="utf-8").strip()
    ok = verify_hmac(manifest, sig, key)
    print({"verified": ok})


def build_parser():
    parser = argparse.ArgumentParser(description="MarkOS .pkg package manager")
    sub = parser.add_subparsers(dest="command", required=True)

    list_cmd = sub.add_parser("list", help="List packages available in the repo")
    list_cmd.add_argument("--repo", required=True)
    list_cmd.add_argument("--tag", default="v2026.0.3")
    list_cmd.set_defaults(func=cmd_list)

    install_cmd = sub.add_parser("install", help="Install a .pkg package")
    install_cmd.add_argument("--repo", required=True)
    install_cmd.add_argument("--tag", default="v2026.0.3")
    install_cmd.add_argument("--asset", required=True)
    install_cmd.add_argument("--root", default="./rootfs")
    install_cmd.add_argument("--sha256")
    install_cmd.add_argument("--signature")
    install_cmd.add_argument("--key")
    install_cmd.set_defaults(func=cmd_install)

    verify_cmd = sub.add_parser("verify", help="Verify signed package manifest")
    verify_cmd.add_argument("--manifest", required=True)
    verify_cmd.add_argument("--signature", required=True)
    verify_cmd.add_argument("--key", required=True)
    verify_cmd.set_defaults(func=cmd_verify)

    return parser


def main():
    parser = build_parser()
    args = parser.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()
