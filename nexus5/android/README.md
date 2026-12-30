# What the zip changes around Android

The zip holds more than the kernel. These are our changes to other people's libraries, and some of our own programs.

| Folder | What | Licence |
|---|---|---|
| `mesa` | patches for Mesa 26.3.2, `build-mesa.sh` builds it with an unchanged libdrm 2.4.125 | MIT |
| `libcamera` | patches for libcamera at `9b18b4427c28a51ceb895f92847adc5f60cfbdfd`, settings of the camera, `build-libcamera.sh` | LGPL-2.1-or-later, `imx179.yaml` CC0-1.0 |
| `wifi` | the scripts that build wpa_supplicant and hostapd from Android's own sources | BSD-3-Clause |
| `programs` | programs of ours in the zip, see below | Apache-2.0 |
| `overlay` | a setting for the launcher of the ROM, see below | Apache-2.0 |

- The build scripts need `curl meson ninja-build pkg-config python3 python3-mako python3-yaml python3-ply patch unzip flex bison`, and download the Android NDK r27c.
- The two scripts in `wifi` are kept as we use them. They expect the sources of `external/wpa_supplicant_8`, `external/libnl`, `external/boringssl` and the interface files of Android in `~/gfx/wifi`, and a few files made from `Android.mk`. They do not fetch these by themselves.
- Mesa patches 0001 to 0008 are ours. 0009 to 0031 are fixes from Mesa's own main branch that are newer than 26.3.2, each with its author.
- Mesa reports 4 samples for multisampling and draws with one. Chrome wants OpenGL ES 3.0, which asks for the 4.

## Programs

| File | What | In the zip |
|---|---|---|
| `n5audio.c`, `log_shim.h` | sound: speaker, earpiece, headphones, microphones, calls | `/vendor/lib/hw/audio.primary.hammerhead.so` |
| `n5bluetooth.cpp` | Bluetooth, between Android and the kernel's HCI channel | `/vendor/bin/n5bluetooth` |
| `helper.c` | switches on the ext4 feature that Android's encryption needs, and allows no sleep while a computer is connected | boot image, `/vendor/bin/n5helper` |
| `n5power.cpp` | the power service of Android: CPU at least at 1190 MHz for half a second when the screen is touched, at most at 1036 MHz while it is off | `/vendor/bin/n5power` |
| `n5v6rule.c` | a route rule that IPv6 on the hotspot needs | `/vendor/bin/n5v6rule` |

The headers and AIDL files come from Android: `hardware/libhardware`, `system/media`, `system/core`, `hardware/interfaces` and `libbinder_ndk` from `frameworks/native`. `log_shim.h` goes to `inc/log/log.h`.

```sh
armv7a-linux-androideabi35-clang -O2 -fPIC -Wall -Wno-unused-parameter -shared -fvisibility=hidden -Iinc \
  -Wl,-soname,audio.primary.hammerhead.so -o audio.primary.hammerhead.so n5audio.c -llog -ldl

aidl --lang=ndk --structured --stability=vintf --version 1 --hash notfrozen --min_sdk_version=35 -I aidl -h gen/inc -o gen/src $(find aidl -name '*.aidl')
armv7a-linux-androideabi35-clang++ -std=c++20 -O2 -fPIE -pie -static-libstdc++ -fvisibility=hidden -w -Igen/inc -Iinclude_ndk -Iinclude_cpp -Iinclude_platform \
  -o n5bluetooth n5bluetooth.cpp $(find gen/src -name '*.cpp') -Wl,--gc-sections -Wl,--allow-shlib-undefined libbinder_ndk.so -llog
```

`n5power` is built like `n5bluetooth`, from the AIDL files of `android.hardware.power` version 5, `android.hardware.common` version 2 and `android.hardware.common.fmq` version 1.
`setprop persist.n5.boost 0` turns the touch part off.

## Settings

| Where | What | Why |
|---|---|---|
| `brcmfmac4339-sdio.txt` in the Wi-Fi firmware folder | `ccode=X2`, `regrev=0` | the country the Wi-Fi chip starts with. It has 5 GHz channels, so a known 5 GHz network is found before Android knows the real country |
| `init.hammerhead.rc` | `net.core.rmem_max` and `wmem_max` 2097152 | as in the stock system |
| `/vendor/build.prop` | `dalvik.vm.isa.arm.variant=krait`, `dalvik.vm.isa.arm.features=default` | apps that you install are compiled with the divide instruction of the CPU, like those of the ROM |

## Overlay

`/vendor/overlay/n5-launcher.apk` hides the buttons Translate and Listen in the screen of recent apps, because both crash the launcher of the ROM. `framework-res.apk` comes from `/system/framework` of the ROM, and any key will do.

```sh
cd overlay
aapt2 compile --dir res -o c.zip
aapt2 link -o u.apk --manifest AndroidManifest.xml -I framework-res.apk --auto-add-overlay c.zip
apksigner sign --ks KEYSTORE.jks --out n5-launcher.apk u.apk
```
