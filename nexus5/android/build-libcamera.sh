#!/bin/bash
# libcamera with libcamera/*.patch: the image pipeline for the VFE of the MSM8974 and its software image processor.
. "$(dirname "$0")/env.sh"
cd "$WORK"
if [ ! -d libcamera ]; then
    git init -q libcamera; c=9b18b4427c28a51ceb895f92847adc5f60cfbdfd
    git -C libcamera fetch -q --depth 1 https://git.libcamera.org/libcamera/libcamera.git $c || git -C libcamera fetch -q --depth 1 https://github.com/libcamera-org/libcamera $c
    git -C libcamera checkout -q FETCH_HEAD
fi
[ -f libcamera/.n5 ] || { for p in "$HERE"/libcamera/*.patch; do patch -d libcamera -p1 < "$p" >/dev/null; done; touch libcamera/.n5; }
sed "s#@LLVM@#$LLVM#g" "$HERE/libcamera/android32.ini.in" > android32.ini
[ -d build-libcamera ] || meson setup build-libcamera libcamera --cross-file android32.ini -Dbuildtype=release -Dwerror=false -Dpipelines=simple -Dipas=softisp -Dandroid=disabled -Dcam=disabled -Dqcam=disabled \
    -Dgstreamer=disabled -Dpycamera=disabled -Dv4l2=disabled -Dtracing=disabled -Dlc-compliance=disabled -Ddocumentation=disabled -Dtest=false -Dudev=disabled -Dsoftisp-gpu=disabled \
    -Dlibdw=disabled -Dlibunwind=disabled --wrap-mode=default > libcamera.log
ninja -C build-libcamera -j "$JOBS" >> libcamera.log || { grep -m5 -A5 'error:' libcamera.log; exit 1; }
mkdir -p "$OUT/vendor/lib/n5cam"
for f in src/libcamera/libcamera.so src/libcamera/base/libcamera-base.so src/ipa/simple/ipa_softisp.so; do "$LLVM/llvm-strip" -o "$OUT/vendor/lib/n5cam/$(basename $f)" build-libcamera/$f; echo "$f"; done
cp "$LLVM/../sysroot/usr/lib/arm-linux-androideabi/libc++_shared.so" "$OUT/vendor/lib/n5cam/"
