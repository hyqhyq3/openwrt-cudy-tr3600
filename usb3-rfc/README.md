# TR3600 v1 USB3 cold-boot diagnostic RFC

See [issue #1](https://github.com/hyqhyq3/openwrt-cudy-tr3600/issues/1). This is a candidate, not a release or a verified fix. Thanks to Alexmona for the same-hardware comparison and original RFC, based on MediaTek/Cudy GPL patch `999-2613`. The TR3600 board support commit retains its original author.

A and B use the same OpenWrt 25.12 revision (Linux 6.12.122), board fixes, feed commits and target configuration. B alone adds the USB3 validity check. The change leaves USB2, PCIe, device trees and xHCI unchanged. A read value of 1 keeps hardware auto-load enabled; absence, a non-1 value or a non-deferral error retains the normal software-calibration path. A provider that is not ready still defers probe.

Run in an existing supported OpenWrt build environment as an ordinary user:

```sh
bash usb3-rfc/prepare.sh A /path/to/new/openwrt-a
bash usb3-rfc/prepare.sh B /path/to/new/openwrt-b
```

For each prepared directory, run:

```sh
./scripts/feeds update -a
./scripts/feeds install -a
make defconfig
make -j6 download
make -j6
```

Compare the two generated `.config` files before testing. Outputs are in each tree under `bin/targets/mediatek/filogic/`. Both local images built successfully and passed SHA-256 checks; the new branch's source-preparation path is separate from the earlier local build. An eight-case host logic check is available as `cc -Wall -Wextra -Werror usb3-rfc/test-alv.c -o /tmp/tr3600-alv-test && /tmp/tr3600-alv-test`. It does not exercise the PHY or replace hardware testing.

Only test on a spare TR3600 v1 with a known recovery path. On the same TR3600, F50, cable and settings, perform at least five full-power-loss starts on each build. Record stable SuperSpeed enumeration and WAN recovery. Do not unplug and reconnect during a run. Warm reboot with the F50 still powered is a separate control. No physical tests have been performed for either of these builds.
