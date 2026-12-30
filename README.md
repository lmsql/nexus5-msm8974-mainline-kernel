# Linux 7.3.11 for the LG Nexus 5 (hammerhead, MSM8974), for Android

![Three Nexus 5: SuperTuxKart, the settings, and Android 17 with kernel 7.3.11](nexus5/images/three-phones.jpg)

The kernel source we use to run Android 17 on the Nexus 5: Linux 7.3.11 from kernel.org, followed by one commit per change.
This repository holds the kernel, and our changes to Mesa and libcamera in `nexus5/android`. There is no ROM, no ramdisk and no firmware in it. The finished kernel comes as a zip that goes on top of LineageOS 24.0. It is under [Releases](https://github.com/lmsql/nexus5-msm8974-mainline-kernel/releases), see [Installing the zip](#installing-the-zip).

**Experimental, without any warranty.** The kernel sets CPU voltages and controls charging. You can lose your data or the phone.
Back up the modem partitions (`modemst1`, `modemst2`, `fsg`, `persist`) before you try anything.

<img src="nexus5/images/android-version.png" width="280" alt="Settings: Android 17, kernel 7.3.11-nexus5"> <img src="nexus5/images/browser.png" width="280" alt="The browser of the ROM, with WebView 159">

## What the commits add

- CPU, L2, memory, bus and GPU speed scaling with the voltages of the stock kernel, and stock's heat, battery and charging limits
- Display with its own panel driver (JDI panel with an Orise controller), rotator and overlays, GPU, both behind the IOMMU
- Sound over the ADSP and the WCD9320 codec: speaker, earpiece, headphones, microphones, voice calls
- Both cameras, focus motor, image stabiliser, flash LED, post processor and JPEG encoder
- Hardware video encoding and decoding (Venus)
- Wi-Fi with WPA3 (client and hotspot, both 2.4 GHz and 5 GHz), Bluetooth, NFC, modem, GPS
- Sensors, and a step counter that runs in the motion chip
- Sleep, with wake-up by power key, cover, charger and Wi-Fi
- What Android expects and mainline does not have: per-interface IPv6 route tables, `xt_quota2`, IDLETIMER messages, per-UID statistics, an ashmem shim for memfd

## New in r6

r6 is the first version we give away. Against r5, the last one that ran on our own phones only:

- GPU: stock's 389 MHz step between 320 and 450 MHz, and stock's memory speed at every step. The step is used only on phones with the MSM8974 v2.2, as in stock
- GPU: slows down from 80 °C instead of 70, the same as the CPU
- GPU: its IOMMU stays on for 20 ms after a buffer is freed. About 12 % more pictures per second in GFXBench T-Rex
- GPU: long work is no longer taken for a hang
- Sensors: 3.00 V asked for, as in stock
- OpenGL: faster large shaders (GFXBench ALU 2 about 50 to 60 % faster), a guard band, and 23 fixes from newer Mesa. Two of them cure errors we saw in our own checks: drawings lost after `glGenerateMipmap`, and transform feedback without a position that wrote nothing
- The CPU speeds up when you touch the screen
- Wi-Fi starts with a country that has 5 GHz channels, so known 5 GHz networks are joined sooner after a start

## What works

Everything under "Works" ran on a real Nexus 5. We have three.

### Works

- **Start:** about 70 seconds until Android is up
- **Display:** picture, touch, automatic brightness, rotation
- **Graphics:** OpenGL ES 3.0 (Mesa freedreno), GPU at all four stock speeds up to 450 MHz. 3DMark and four free games in PPSSPP drew correctly
- **Speed:** CPU from 300 to 2265 MHz, with L2, RAM and GPU scaling at stock voltages
- **Wi-Fi:** 2.4 and 5 GHz, WPA2 and WPA3, a random MAC address for each network, reconnects with the screen off
- **Hotspot:** 2.4 and 5 GHz, WPA2 and WPA3
- **Bluetooth:** pairing, music on speakers and headphones (SBC and AAC), receiving files
- **Phone:** calls, call recording, SMS, LTE data and its data limit, changing the SIM while the phone is on, airplane mode. Tried with one SIM
- **Sharing LTE:** hotspot and USB tethering
- **Sound:** speaker, earpiece, both microphones, wired headphones and the headset button, volume keys
- **Cameras:** photos and video with both, 1080p with the rear one and 720p with the front one, autofocus, image stabiliser, flash and torch, manual exposure, RAW (DNG)
- **Video:** H.264 recording, and H.264, VP8, MPEG-4 and H.263 playback, all in hardware. A 1080p film plays at 30 frames per second. Screen recording
- **Sensors:** motion, compass, barometer, light, proximity, magnetic cover, and a step counter that runs in the motion chip
- **GPS:** first fix after 30 and 69 seconds under open sky, without a SIM
- **NFC:** reads tags
- **USB:** charging from a computer or a wall charger, file transfer (MTP and PTP), tethering, MIDI mode, flash drive, mouse
- **Sleep:** asleep 99 % of the time in a test of 8 minutes, screen off and no cable. Wakes by power key, cover, charger and Wi-Fi
- **Other:** vibration, notification light
- **Apps:** Chrome 159, Firefox 162, Brave, VLC, SuperTuxKart (a race at 23 frames per second) and more than 40 others opened
- **Security:** data encryption, SELinux enforcing
- **Heat:** CPU and GPU slow down from 80 °C

*These things were tested on different iterations of the kernel, a few of them only with our earlier Android 15 build. There is a small chance that a later fix broke something that worked before. In that unlikely case, please let me know.*

### Works, with limits

- **Hotspot on 5 GHz:** runs 20 MHz wide, and starts only once the phone knows its country, for example from a mobile network. The one on 2.4 GHz starts without
- **Wired headphones:** the ROM shows no icon for them
- **Headset microphone:** recorded, but weakly. We only had old headsets to try
- **1080p recording:** drops frames when the phone gets hot
- **Hidden objects in games:** the driver can say that an object is hidden while it is visible (occlusion queries). A game that asks could leave it out
- **Shadows and decals in games:** could sit slightly off in some games, because the graphics driver applies the slope part of polygon offset too strongly. We measured it with a test program and have not seen it in a real game
- **Coloured specks in 3DMark:** small ones in the opening scene of the Sling Shot demo. Very probably a fault of our graphics driver. We have not seen them anywhere else so far, and do not know the cause yet
- **Antialiasing (MSAA):** 4 samples are reported because Chrome needs that, but 1 is drawn
- **VLC:** the very first video takes over 3 minutes to start, while VLC builds its list of fonts
- **GPS:** one of our three phones gets no fix. Its signal is much weaker, so we think it is that phone's hardware
- **Chip firmware:** the vendor stopped supporting this phone in October 2016. We do the best we can to keep it going: the kernel and drivers are new, but the closed chip firmware is still the old one. The vendor patch level in Settings (April 2025) is just a leftover fixed value
- **Encryption keys:** kept by software, not by the secure part of the chip

### Does not work

- **Slimport video output:** not in this release
- **VoLTE:** our zip has no part for it
- **Widevine:** not included, so do not expect protected video from streaming services to play
- **OpenGL ES 3.1 and Vulkan:** not available, as on stock

### Not tested

- Google apps, which are not included. Do not expect Play Integrity and banking apps to work
- Bluetooth headset in a call
- Wake-up by a call or an SMS
- Wireless charging
- Battery life over a whole day
- Factory reset from the Android settings. Use the recovery
- Forced power-off by heat. The limits are set, but we never drove a phone that far
- Nexus 5 with the older chip (MSM8974 v2.0 or v2.1). Ours all have v2.2

## Building

Tested with clang and LLD 21.1.8 on Ubuntu 26.04. Besides these it needs `make gcc flex bison bc perl python3 libssl-dev libelf-dev xz-utils kmod`.

```sh
sudo apt install clang-21 lld-21 llvm-21 make gcc flex bison bc perl python3 libssl-dev libelf-dev xz-utils kmod
export PATH=/usr/lib/llvm-21/bin:$PATH
export KBUILD_BUILD_USER=nexus5 KBUILD_BUILD_HOST=mainline     # otherwise your user and computer name end up in the kernel

make ARCH=arm LLVM=1 nexus5_android_defconfig
make ARCH=arm LLVM=1 LOCALVERSION=-nexus5 -j$(nproc) zImage modules qcom/qcom-msm8974-lge-nexus5-hammerhead.dtb
make ARCH=arm LLVM=1 LOCALVERSION=-nexus5 M=$PWD/nexus5/modules modules    # stabiliser, torch, USB state for Android
```

`LOCALVERSION=-nexus5` names the kernel `7.3.11-nexus5`, the same as in the zip. The name is part of every module, so use it in every step.

The kernel in the zip was built with `KBUILD_BUILD_VERSION=1` and `KBUILD_BUILD_TIMESTAMP="Wed Dec 30 13:00:00 UTC 2026"`. With these two you get the same code. The checksum still differs, because the build ids depend on the folder you build in.

All modules must come from the same build as the kernel. Install them with
`make ARCH=arm LLVM=1 LOCALVERSION=-nexus5 INSTALL_MOD_PATH=<folder> INSTALL_MOD_STRIP=1 modules_install`, and copy the three from `nexus5/modules` too.

## Boot image

The bootloader wants the device tree right behind the kernel, and a header of version 0. You need your own ramdisk.

```sh
cat arch/arm/boot/zImage arch/arm/boot/dts/qcom/qcom-msm8974-lge-nexus5-hammerhead.dtb > kernel
mkbootimg --header_version 0 --kernel kernel --ramdisk <your ramdisk> --pagesize 2048 --base 0 \
  --kernel_offset 0x00008000 --ramdisk_offset 0x02900000 --tags_offset 0x02700000 \
  --cmdline '<see below>' -o boot.img
fastboot boot boot.img        # starts it once and writes nothing
```

- The kernel unpacks itself in place. The sum of `0x8000`, `Image`, `zImage`, the device tree and `0x20000` has to stay below `0x2700000`, or it overwrites the tags. In the zip it is `0x24babac`.
- Command line we use: `console=tty0 cma=720M msm.vram=320m msm.allow_vram_carveout=1 printk.devkmsg=ratelimit loglevel=4 panic=10 audit_backlog_limit=8192 reboot=warm reboot=panic_warm androidboot.hardware=hammerhead androidboot.init_fatal_reboot_target=bootloader android_bpf_uname=5.4.300-n5 n5_safe=900 cgroup_disable=pressure rcu_nocbs=0-3 n5_cpufreq.allpvs=1`
- `n5_safe=900`: if user space does not report within 900 seconds that it is up, the phone restarts into the bootloader. Leave it out if nothing in your system does that.
- `android_bpf_uname`: the kernel release that Android's BPF loaders are told.

## Firmware

Not included. The drivers ask for these files:

| Part | Where to get it |
|---|---|
| Wi-Fi BCM4339 6.37.39.113 | linux-firmware, `cypress/cyfmac4339-sdio.bin`. WPA3 works only with this version |
| GPU `a330_pm4.fw`, `a330_pfp.fw` | linux-firmware |
| Audio processor, Venus, camera post processor (`cpp_firmware_v1_2_0.fw`), Bluetooth patch (`BCM4335C0.hcd`) | LineageOS 24.0 for the Nexus 5 has them; the zip keeps them from there |
| Step counter (`inv_mpu6515_dmp.bin`) | InvenSense, part of Google's sensor library for the Nexus 5 |
| Modem | the modem partition of your own phone |

## Installing the zip

The zip replaces the kernel and the `vendor` part of LineageOS 24.0. **It erases everything on the phone.**

- **You have to wipe the data, also if acroreiser's LineageOS 24.0 is already on the phone.** That ROM keeps your data unencrypted and ours needs it encrypted. If you keep the old data, the phone restarts forever.
- **The normal wipe is not enough.** "Swipe to Factory Reset" keeps the internal storage. Use Format Data, which deletes everything on the internal storage too.
- **Backup first.** Copy your files to a computer before Format Data and before you install our zip. Afterwards TWRP cannot open the data any more, so it is too late.
- **Be patient.** The first start after the wipe takes 3 to 4 minutes.

You need an unlocked bootloader, TWRP (we used 3.7.0_9) and `lineage-24.0-20261221-UNOFFICIAL-hammerhead-signed.zip` by acroreiser. Another build of it may be refused: the installer compares the firmware files in it and stops before it changes anything.

1. In TWRP, back up `modemst1`, `modemst2`, `fsg` and `persist`, and copy them to a computer. They hold your IMEI and calibration.
2. Wipe, Format Data, type `yes`.
3. Copy both zips to the phone and install LineageOS 24.0. **Do not start Android yet.**
4. Format Data once more. It has to be fresh for the encryption. This also deletes the zips from the internal storage.
5. Copy our zip to `/tmp` (`adb push <our zip> /tmp/`) and install it from there.
6. Restart. The first start takes 3 to 4 minutes, later ones about 70 seconds.

If LineageOS 24.0 of 21 December is already on the phone, this shorter way is enough:

1. Copy the files you want to keep to a computer, and back up the four partitions of step 1 above.
2. In TWRP: Wipe, Format Data, type yes. This deletes the internal storage too.
3. Send our zip with adb push to /tmp and install it from there.
4. Restart, and wait about 3 minutes for the first start.

Good to know:

- You can format data in TWRP later too. The next start then takes 3 to 4 minutes again.
- The zip can be installed again over itself without formatting. Your data stays.
- VLC: the very first video takes over 3 minutes to start and looks like a hang. VLC is building its list of fonts.
- No Google apps are included, and we have not tested any.
- Android's security patch level is December 2026. The vendor level in Settings (April 2025) is a fixed value of ours, not a patch date: the firmware of the chips is as old as the stock ROM.
- To go back, install the LineageOS zip again and format data.
- A factory reset from the Android settings is not tested. Use the steps above instead.

What stays in it for finding faults:

- The kernel has debugfs, ftrace, kprobes, SysRq and pstore, as you can see in the configuration. Some of our drivers have parameters under `/sys/module`, and some settings of the system start with `persist.n5.`
- At every start a short program, `n5-c2test`, tries the hardware video encoder before Android may use it
- There is no root shell, `adb` is off until you turn it on, and no log is collected

## Folders

- `arch/arm/configs/nexus5_android_defconfig`: the configuration
- `nexus5/modules`: three modules built outside the tree. `lc898111a-seq.h` is cut out of LG's GPL driver by `mkseq.py`
- `nexus5/android`: what the zip changes besides the kernel, with licences and build scripts, see its [README](nexus5/android/README.md)
- `nexus5/images`: the pictures above
- `nexus5/wifi-sae`: assembler source of the code words in `brcmfmac/sae_ap_fw_n5.h`

## Credits

Every commit names its author. A large part of this is the work of others:

- **[msm8974-mainline](https://github.com/msm8974-mainline/linux)**: Luca Weiss, Matti Lehtimäki, Alexey Minnekhanov, Vishwas Rajashekar and others
- **Dmitry Baryshkov**: IOMMU support for the MSM8974
- **Rob Watson**: WCD9320 and MSM8974 sound drivers, from [his Xperia Z2 work](https://github.com/RobLymm/xperia-sirius-linux)
- **Eugene San**: IMX179 camera driver and device tree
- **Stephan Gerhold**: voice call drivers
- **Atanas Filipov**: Qualcomm JPEG encoder
- **[msm8994-mainline](https://github.com/msm8994-mainline/linux)**: a Venus fix
- **Mesa / freedreno**: the OpenGL driver, and the 23 newer fixes in `nexus5/android/mesa` by Alexandre Minette, Emma Anholt, Yichao Yu, Fabricio Akio, Dmitry Baryshkov, Ali Milhim, Mike Blumenkrantz, Timothy Arceri, hamb3r, Pavel Ondračka, Karmjit Mahil and Georg Lehmann
- **Android common kernel**: Isaac J. Manjarres, JP Abgrall, Ashish Sharma, Jin Qian, Lorenzo Colitti, Hridya Valsaraju; `xt_quota2` by Jan Engelhardt
- WPA3 for the BCM4339 follows [our earlier work for the 3.4 kernel](https://github.com/lmsql/nexus5-wpa3-pmf)
- **acroreiser**: LineageOS 24.0 for the Nexus 5, which the zip builds on, and the hook for WPA3-only networks
- **Google, LG, Qualcomm**: the 3.4 kernel of the Nexus 5, our reference for voltages, limits, panels and sensors

## Licence

GPL-2.0, like Linux, see `COPYING`. A few files carry another licence that is compatible with it, named at their top. For `nexus5/android` see the table there.

Not connected to Google, LG, LineageOS or the people named above.
