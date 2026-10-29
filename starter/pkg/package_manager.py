#!/usr/bin/env python3
import argparse
import hashlib
import json
import os
import shutil
import tarfile
import tempfile
import urllib.request
from pathlib import Path

DEFAULT_INSTALL_ROOT = Path("./rootfs")


def download_file(url: str, destination: Path) -> None:
    destination.parent.mkdir(parents=True, exist_ok=True)
    with urllib.request.urlopen(url, timeout=30) as response, open(destination, "wb") as fp:
        shutil.copyfileobj(response, fp)


def sha256sum(path: Path) -> str:
    h = hashlib.sha256()
    with open(path, "rb") as fp:
        for chunk in iter(lambda: fp.read(65536), b""):
            h.update(chunk)
    return h.hexdigest()


def github_release_url(owner: str, repo: str, tag: str, asset: str) -> str:
    return f"https://github.com/{owner}/{repo}/releases/download/{tag}/{asset}"


def github_raw_url(owner: str, repo: str, branch: str, path: str) -> str:
    return f"https://raw.githubusercontent.com/{owner}/{repo}/{branch}/{path}"


def install_archive(archive_path: Path, install_root: Path) -> None:
    install_root.mkdir(parents=True, exist_ok=True)
    with tarfile.open(archive_path, "r:gz") as tf:
        tf.extractall(path=install_root)


def load_manifest(path: Path):
    with open(path, "r", encoding="utf-8") as fp:
        return json.load(fp)


def command_info(args):
    manifest = load_manifest(args.manifest)
    print(json.dumps({
        "name": manifest.get("name"),
        "version": manifest.get("version"),
        "description": manifest.get("description"),
        "source": manifest.get("source"),
    }, indent=2))


def command_list(args):
    if args.manifest is None:
        print("No manifest provided. Use --manifest path")
        return
    manifest = load_manifest(args.manifest)
    print(f"Package: {manifest.get('name')} {manifest.get('version')}")
    print(f"Source: {manifest.get('source', {}).get('type')}")


def command_install(args):
    if args.repo and args.asset:
        url = github_release_url(args.repo.split('/')[0], args.repo.split('/')[1], args.tag, args.asset)
    elif args.url:
        url = args.url
    else:
        raise SystemExit("Either --repo/--tag/--asset or --url must be specified")

    install_root = Path(args.install_root)
    download_dir = Path(tempfile.mkdtemp(prefix="markos_pkg_"))
    archive_path = download_dir / Path(url).name
    print(f"Downloading package from {url}")
    download_file(url, archive_path)

    expected = None
    if args.sha256:
        expected = args.sha256
    else:
        expected = load_manifest(Path(args.manifest)).get("checksum", {}).get("sha256") if args.manifest else None

    if expected:
        actual = sha256sum(archive_path)
        print(f"SHA256: {actual}")
        if actual != expected:
            raise SystemExit("Checksum mismatch. Package is corrupt or modified.")

    install_archive(archive_path, install_root)
    print(f"Installed to {install_root}")


def build_parser():
    parser = argparse.ArgumentParser(description="MarkOS GitHub package manager prototype")
    parser.add_argument("--manifest", type=Path, help="Manifest path")
    parser.add_argument("--repo", help="GitHub repo in owner/repo format")
    parser.add_argument("--tag", default="v2026.0.1", help="GitHub tag/release version")
    parser.add_argument("--asset", help="Release asset name")
    parser.add_argument("--url", help="Direct package URL")
    parser.add_argument("--install-root", default=str(DEFAULT_INSTALL_ROOT), help="Install destination")
    parser.add_argument("--sha256", help="Expected SHA256 checksum")
    parser.add_argument("--info", action="store_true", help="Show package info")
    parser.add_argument("--list", action="store_true", help="List package metadata")
    return parser


def main():
    parser = build_parser()
    args = parser.parse_args()

    if args.info:
        command_info(args)
        return
    if args.list:
        command_list(args)
        return

    command_install(args)


if __name__ == "__main__":
    main()
