#!/usr/bin/env python3
import argparse
import hashlib
import json
import shutil
import sqlite3
import tarfile
import tempfile
import urllib.request
from pathlib import Path


def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with open(path, "rb") as fp:
        for chunk in iter(lambda: fp.read(65536), b""):
            h.update(chunk)
    return h.hexdigest()


def download_file(url: str, dest: Path) -> None:
    with urllib.request.urlopen(url, timeout=30) as resp, open(dest, "wb") as fp:
        shutil.copyfileobj(resp, fp)


def list_packages(repo_index: dict):
    for pkg in repo_index.get("packages", []):
        print(f"{pkg['name']} {pkg['version']} :: {pkg['description']}")


def install_package(pkg: dict, install_root: Path):
    install_root.mkdir(parents=True, exist_ok=True)
    url = pkg["source_url"]
    tmp = Path(tempfile.mkdtemp(prefix="markos_pkg_"))
    archive = tmp / Path(url).name
    download_file(url, archive)

    if pkg.get("checksum") and pkg["checksum"] != "REPLACE_WITH_REAL_SHA256":
        actual = sha256(archive)
        if actual != pkg["checksum"]:
            raise SystemExit(f"Checksum mismatch for {pkg['name']}: {actual} vs {pkg['checksum']}")

    with tarfile.open(archive, "r:gz") as tf:
        tf.extractall(path=install_root)

    print(f"Installed {pkg['name']} {pkg['version']} into {install_root}")


def repo_index(path: Path):
    with open(path, "r", encoding="utf-8") as fp:
        return json.load(fp)


def cmd_list(args):
    data = repo_index(Path(args.index))
    list_packages(data)


def cmd_install(args):
    data = repo_index(Path(args.index))
    package_name = args.package
    for pkg in data.get("packages", []):
        if pkg["name"] == package_name:
            install_package(pkg, Path(args.root))
            return
    raise SystemExit(f"Package not found: {package_name}")


def cmd_db(args):
    db_path = Path(args.db)
    conn = sqlite3.connect(db_path)
    cursor = conn.cursor()
    cursor.execute("CREATE TABLE IF NOT EXISTS packages (name TEXT, version TEXT, install_root TEXT)")
    cursor.execute("SELECT name, version, install_root FROM packages ORDER BY name")
    for row in cursor.fetchall():
        print(row)
    conn.close()


def build_parser():
    parser = argparse.ArgumentParser(description="MarkOS package manager")
    sub = parser.add_subparsers(dest="command", required=True)

    list_cmd = sub.add_parser("list", help="List packages in the repository index")
    list_cmd.add_argument("--index", default="starter/pkg/repo_index.json")
    list_cmd.set_defaults(func=cmd_list)

    install_cmd = sub.add_parser("install", help="Install a package into a root directory")
    install_cmd.add_argument("package")
    install_cmd.add_argument("--index", default="starter/pkg/repo_index.json")
    install_cmd.add_argument("--root", default="starter/pkg/rootfs")
    install_cmd.set_defaults(func=cmd_install)

    db_cmd = sub.add_parser("db", help="List installed packages in the database")
    db_cmd.add_argument("--db", default="starter/pkg/packages.db")
    db_cmd.set_defaults(func=cmd_db)

    return parser


def main():
    parser = build_parser()
    args = parser.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()
