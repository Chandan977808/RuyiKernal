# RuyiKernal

<p align="center">
  <img src="ruyi-kernel-poster.png" alt="Ruyi Kernel V1 Poster" width="100%">
</p>

Custom GKI kernel for **duchamp** (Poco X6 Pro, MT6897), based on Google's Android Common Kernel `android14-6.1`.

## Features

| | |
|---|---|
| Base | Google ACK `android14-6.1` (6.1.195) |
| Kernel name | `6.1.195-RUYI-SAAN-V2.0` |
| Root | [BakaSU](https://github.com/Baka-SU/BakaSU), pinned to `e2a78aaa` (git submodule in `KernelSU/`) |
| SUSFS | v2.4.0 kernel patch (`fs/susfs.c`, hooks across `fs/`, `kernel/`, `mm/`, `security/`) |
| TCP | BBRv3, on by default |
| I/O scheduler | ADIOS 3.3.0, on by default |
| CPU governor | Reflex 0.4.0, selectable (not the default) |
| Memory | Multi-Gen LRU and le9uo working set protection, on by default |
| NTSync | `/dev/ntsync` for Wine-based apps (may need permissions set by root, see below) |
| Charging | OEM bypass charging (charge pause) interface |
| Modules | Loads stock modules despite version or symbol CRC mismatches |
| LTO | ThinLTO (`CONFIG_LTO_CLANG_THIN=y`) |
| Toolchain | AOSP clang `r487747c` |

BakaSU and SUSFS are version-matched. Update them together.

## How it works with your phone

This is a generic GKI kernel. It carries no duchamp device trees or vendor drivers: the stock vendor modules and device tree come from your ROM's `vendor_boot` and `vendor_dlkm`. For those modules to load, the kernel's KMI generation must match your stock kernel (`android14-11`). Check `uname -r` on stock.

## Flash

Back up your stock boot image first.

1. **With recovery or a kernel flasher:** flash the AnyKernel3 zip.
2. **Without recovery:** download the provided `boot.img` and flash it with fastboot:

   ```sh
   fastboot flash boot_ab boot.img
   ```

3. Install the BakaSU manager app. SUSFS also needs its userspace tool or module (`ksu_susfs`), which is not part of this repo.

If the phone does not boot, restore your stock boot image.

## NTSync

If `/dev/ntsync` shows as root-only, apps cannot open it. Set its permissions after boot:

```sh
su -c 'chmod 666 /dev/ntsync; chcon u:object_r:gpu_device:s0 /dev/ntsync'
```

## Bypass charging

Bypass charging is controlled with [Duchamp Essential](https://github.com/Chandan977808/Duchamp-Essential), which offers Immediate or 20/40/80/90% thresholds and a Quick Settings tile.

1. Install the Duchamp Essential module ZIP through your root manager, then reboot and enable it. Its README lists KernelSU Next Manager and Magisk; BakaSU Manager is untested.
2. Open Duchamp Essential, go to Charging Control, and turn on bypass charging.

The kernel provides the `bypass_charging_supported`, `bypass_charging` and `bypass_charging_active` nodes on top of Xiaomi's charging policy, so your ROM's charger drivers must supply the required attributes. It pauses charging under OEM control; it does not electrically isolate the battery. See the [bypass charging notes](https://github.com/Chandan977808/Duchamp-Essential/blob/main/docs/BYPASS_CHARGING.md).

## Support

- Questions, bug reports and updates: [Telegram support group](https://t.me/saan_os_discussions)
- If you like Ruyi Kernel, you can support its development: **[Donate](https://t.me/saan_os/80)**

## Credits

- Google, Android Common Kernel
- chainonyourdoor, LuminaireKernel-6.1
- Baka-SU, BakaSU
- simonpunk, SUSFS
- osm0sis, AnyKernel3
- MiCode, Xiaomi kernel source
- NEESCHAL-3, Rodin Essential

## License

GPL-2.0, like the Linux kernel. See `COPYING`.
