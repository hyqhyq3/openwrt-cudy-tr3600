#!/usr/bin/env bash
# Prepare an isolated, pinned OpenWrt source tree. No host package installation.
set -euo pipefail
if [[ $# != 2 || ( "$1" != A && "$1" != B ) ]]; then
  echo "Usage: bash usb3-rfc/prepare.sh {A|B} NEW_OUTPUT_DIRECTORY" >&2
  exit 2
fi
variant=$1
out=$2
here=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
source=${OPENWRT_SOURCE:-https://github.com/openwrt/openwrt.git}
common=9cb3f1e6711f77fae2e28d17058b18d99a7e2791
board=046aec0dccd90f5a156cb8e9725c121c81955dd3
[[ ! -e "$out" && ! -L "$out" ]] || { echo "Output directory already exists: $out" >&2; exit 1; }
git init -q -- "$out"
cd -- "$out"
git remote add origin "$source"
git fetch -q --depth=1 origin "$common"
git fetch -q --depth=2 origin "$board"
git checkout -q --detach "$common"
git -c user.name='TR3600 RFC build' -c user.email='build@users.noreply.github.com' \
  -c commit.gpgsign=false cherry-pick "$board"
git apply --check "$here/../cudy-tr3600-v1-fixes.patch"
git apply "$here/../cudy-tr3600-v1-fixes.patch"
cp -- "$here/feeds.conf" feeds.conf
cp -- "$here/device.config" .config
if [[ $variant == B ]]; then
  name=9999-phy-mediatek-usb3-honor-auto-load-valid-rfc.patch
  cp -- "$here/$name" "target/linux/mediatek/patches-6.12/$name"
fi
git diff --check
