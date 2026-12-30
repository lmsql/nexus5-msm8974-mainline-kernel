#!/bin/bash
# OpenGL ES for the Adreno 330: libdrm 2.4.125 (unchanged) and Mesa 26.3.2 with mesa/*.patch.
. "$(dirname "$0")/env.sh"
P=$WORK/prefix; mkdir -p "$P"; cd "$WORK"
if [ ! -d libdrm ]; then
    curl -fL -o libdrm.tar.xz https://dri.freedesktop.org/libdrm/libdrm-2.4.125.tar.xz || curl -fL -o libdrm.tar.xz http://archive.ubuntu.com/ubuntu/pool/main/libd/libdrm/libdrm_2.4.125.orig.tar.xz
    echo "d4bae92797a50f81a93524762e0410a49cd84cfa0f997795bc0172ac8fb1d96a  libdrm.tar.xz" | sha256sum -c
    mkdir libdrm; tar -xJf libdrm.tar.xz -C libdrm --strip-components=1
fi
if [ ! -d mesa ]; then
    curl -fL -o mesa.tar.xz https://archive.mesa3d.org/mesa-26.3.2.tar.xz
    echo "a517285df253e605b5f5cb3ed600c2b2d44540e32ce46aa118d244bec89b103d  mesa.tar.xz" | sha256sum -c
    mkdir mesa; tar -xJf mesa.tar.xz -C mesa --strip-components=1
fi
[ -f mesa/.n5 ] || { for p in "$HERE"/mesa/*.patch; do patch -d mesa -p1 < "$p"; done; touch mesa/.n5; }
cat > cross.ini <<X
[binaries]
ar = '$LLVM/llvm-ar'
c = ['$CC', '-Wno-error']
cpp = ['$CXX', '-Wno-error', '-static-libstdc++']
c_ld = 'lld'
cpp_ld = 'lld'
strip = '$LLVM/llvm-strip'
pkg-config = ['env', 'PKG_CONFIG_LIBDIR=$P/lib/pkgconfig', '/usr/bin/pkg-config']
[host_machine]
system = 'android'
cpu_family = 'arm'
cpu = 'armv7a'
endian = 'little'
X
rm -rf build-libdrm build-mesa
meson setup build-libdrm libdrm --cross-file cross.ini --prefix "$P" --libdir lib -Ddefault_library=static -Dintel=disabled -Dradeon=disabled -Damdgpu=disabled -Dnouveau=disabled \
    -Dvmwgfx=disabled -Dfreedreno=enabled -Dvc4=disabled -Detnaviv=disabled -Dcairo-tests=disabled -Dman-pages=disabled -Dvalgrind=disabled -Dtests=false > libdrm.log
ninja -C build-libdrm install >> libdrm.log
meson setup build-mesa mesa --cross-file cross.ini --prefix /vendor --libdir lib --buildtype release -Dplatforms=android -Dplatform-sdk-version=35 -Dandroid-stub=true -Dandroid-libbacktrace=disabled \
    -Dgallium-drivers=freedreno,softpipe -Dfreedreno-kmds=msm -Dvulkan-drivers= -Dllvm=disabled -Degl=enabled -Dgles1=enabled -Dgles2=enabled -Dglx=disabled -Dgbm=disabled \
    -Dshader-cache=disabled -Dzstd=disabled -Dvideo-codecs= -Dtools= -Dbuild-tests=false > mesa.log
ninja -C build-mesa -j "$JOBS" >> mesa.log || { grep -m5 -A5 'error:' mesa.log; exit 1; }
rm -rf mesa-out; DESTDIR=$WORK/mesa-out ninja -C build-mesa install >> mesa.log
mkdir -p "$OUT/vendor/lib/egl"
for f in $(cd mesa-out/vendor/lib && find . -name '*.so' -type f); do
    case $f in *EGL*|*GLES*) d=egl/$(basename "$f" .so)_mesa.so ;; *) d=$(basename "$f") ;; esac
    d=${d/_mesa_mesa/_mesa}; "$LLVM/llvm-strip" -o "$OUT/vendor/lib/$d" "mesa-out/vendor/lib/$f"; echo "vendor/lib/$d"
done
