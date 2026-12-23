#!/usr/bin/env bash
set -euo pipefail
ROOTFS="${1:-rootfs}"
SUITE="${2:-noble}"
if [[ $EUID -ne 0 ]]; then echo "Run: sudo $0 [rootfs-dir] [ubuntu-suite]"; exit 1; fi
command -v debootstrap >/dev/null || { echo "Install first: sudo apt install debootstrap"; exit 1; }
ARCH="$(dpkg --print-architecture)"
if [[ "$ARCH" == arm64 || "$ARCH" == armhf ]]; then MIRROR="http://ports.ubuntu.com/ubuntu-ports"; else MIRROR="http://archive.ubuntu.com/ubuntu"; fi
mkdir -p "$ROOTFS"
if [[ -x "$ROOTFS/bin/bash" ]]; then echo "Rootfs already exists; skipping."; exit 0; fi
debootstrap --arch="$ARCH" --variant=minbase "$SUITE" "$ROOTFS" "$MIRROR"
mkdir -p "$ROOTFS/proc" "$ROOTFS/.oldroot"
echo "Root filesystem ready at $ROOTFS"
