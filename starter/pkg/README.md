# MarkOS Package Manager Prototype

This directory contains a GitHub-based package system prototype for MarkOS.

## Features

- package manifest file (`manifest.json`)
- package metadata and checksum
- GitHub release asset download support
- archive extraction into a local root filesystem
- install / info / list operations

## Usage

```bash
cd starter/pkg
python3 package_manager.py --repo memetcanwq31-ship-it/markOs_operating_Systeam --tag v2026.0.1 --asset markos-demo-tool.tar.gz --install-root ./rootfs
python3 package_manager.py --list
python3 package_manager.py --info markos-demo-tool
```

## Directory layout

- `package_manager.py` : package manager logic
- `manifest.json` : example package metadata
- `sample-release.json` : example metadata for GitHub release packages
- `README.md` : usage guide

## Design notes

This prototype is intentionally simple and machine-readable. In the full MarkOS kernel, the package manager would be integrated into the kernel/userspace and would fetch package manifests from GitHub releases or a GitHub repository archive.
