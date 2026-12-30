# Builds hostapd (AIDL) for Android 15 from AOSP wpa_supplicant_8 in ~/gfx/wifi (after build-wifi.sh: reuses its libraries).
cd ~/gfx/wifi; W=$HOME/gfx/wifi; T=$HOME/gfx/ndk/toolchains/llvm/prebuilt/linux-x86_64/bin; CC=$T/armv7a-linux-androideabi35-clang; CXX=$CC++
export LD_LIBRARY_PATH=$HOME/gfx/tools/lib64
COM="-O2 -fPIC -ffunction-sections -fdata-sections -fvisibility=hidden -D_GNU_SOURCE"
lib() { L=$1; F=$2; shift 2; mkdir -p o/$L; echo "$F" > o/$L.flags.new
  cmp -s o/$L.flags.new o/$L.flags || rm -f o/$L/*.o; mv o/$L.flags.new o/$L.flags; : > o/$L.err
  for s in "$@"; do n=o/$L/$(echo $s | tr '/.' '__').o; [ $n -nt $s ] || case $s in *.c) echo "$CC $F -c $s -o $n";; *) echo "$CXX -std=c++20 -fno-operator-names $F -c $s -o $n";; esac; done > o/$L.cmds
  xargs -P6 -d '\n' -I{} sh -c '{}' < o/$L.cmds 2>> o/$L.err
  rm -f o/lib$L.a; $T/llvm-ar rc o/lib$L.a o/$L/*.o; echo "$L: $(ls o/$L/*.o | wc -l)/$# objects, $(grep -c 'error:' o/$L.err) errors"; grep 'error:' o/$L.err | head -${ERRS:-12}; }
# --- AIDL: hostapd current (V3) with wifi.common current (V2)
if [ ! -f hgen/ok ]; then rm -rf hgen; mkdir -p hgen/inc hgen/src
  a() { ~/gfx/tools/bin/aidl --lang=ndk --structured --stability=vintf --version $1 --hash $2 --min_sdk_version=35 $4 -I os -I $3 -h hgen/inc -o hgen/src $(find $3 -name '*.aidl') || echo AIDLFAIL $3; }
  WC=wcommon/aidl_api/android.hardware.wifi.common/current
  a 2 notfrozen $WC ""; a 3 notfrozen hapi/aidl_api/android.hardware.wifi.hostapd/current "-I $WC"
  [ $(find hgen/src -name '*.cpp' | wc -l) -gt 10 ] && touch hgen/ok
fi
BND="-I$HOME/gfx/aosp/bndk/include_ndk -I$HOME/gfx/aosp/bndk/include_cpp -I$HOME/gfx/aosp/bndk/include_platform"
lib haidl "$COM -w -Ihgen/inc $BND" $(find hgen/src -name '*.cpp')
# --- sources and flags of the hostapd module, as Android.mk lists them
mkdir -p hstub
printf '%s\n' '$(if $(filter hostapd,$(LOCAL_MODULE)),$(file >$(OUTD)/srcs,$(LOCAL_SRC_FILES))$(file >$(OUTD)/cflags,$(LOCAL_CFLAGS))$(file >$(OUTD)/incs,$(LOCAL_C_INCLUDES)))' > hstub/dump.mk
cat > hstub/Makefile <<E
OUTD := $W/hstub
my-dir = .
CLEAR_VARS := $W/stub/clear.mk
BUILD_EXECUTABLE := $W/hstub/dump.mk
BUILD_SHARED_LIBRARY := $W/stub/empty.mk
BUILD_STATIC_LIBRARY := $W/stub/empty.mk
BUILD_PREBUILT := $W/stub/empty.mk
BOARD_HOSTAPD_DRIVER := NL80211
WPA_SUPPLICANT_VERSION := VER_0_8_X
PLATFORM_VERSION := 15
PLATFORM_SDK_VERSION := 35
TARGET_ARCH := arm
include ./Android.mk
zz_all: ;
E
(cd wpa/hostapd && make -s -f $W/hstub/Makefile zz_all > /dev/null 2>&1); wc -w hstub/srcs hstub/cflags
H=wpa/hostapd
cat > hstub/hdefs.h <<'E'
#pragma once
#define VERSION_STR_POSTFIX "-15"
#define ANDROID_LOG_NAME "hostapd"
#define CONFIG_CTRL_IFACE_CLIENT_DIR "/data/vendor/wifi/hostapd/sockets"
#define CONFIG_CTRL_IFACE_DIR "/data/vendor/wifi/hostapd/ctrl"
#define CONFIG_HOSTAPD_CLI_HISTORY_DIR "/data/vendor/wifi/hostapd"
E
DEF=$(tr ' ' '\n' < hstub/cflags | grep '^-D' | grep -v 'POSTFIX\|LOG_NAME\|_DIR' | tr '\n' ' ')
INC="-Istub/inc -include hstub/hdefs.h -I$H -I$H/src -I$H/src/ap -I$H/src/common -I$H/src/crypto -I$H/src/drivers -I$H/src/eap_common -I$H/src/eap_server -I$H/src/eapol_auth -I$H/src/l2_packet -I$H/src/radius -I$H/src/rsn_supp -I$H/src/utils -I$H/src/wps -I$H/src/pasn -I$H/aidl -Ilibnl/include -Ibssl/src/include"
lib hapd "$COM -w -DANDROID $DEF $INC" $(tr ' ' '\n' < hstub/srcs | grep . | grep -v '^aidl/' | sed "s,^,$H/,")
lib hapdaidl "$COM -w -DANDROID $DEF $INC -Ihgen/inc $BND -Ibase/include" $H/aidl/aidl.cpp $H/aidl/hostapd.cpp
$CXX -fPIE -pie -static-libstdc++ -Wl,--gc-sections -Wl,--allow-shlib-undefined -o o/hostapd -Wl,--start-group o/hapd/*.o o/libhapdaidl.a o/libhaidl.a o/libssl.a o/libcrypto.a o/libnl.a o/libbase.a -Wl,--end-group ~/gsi/km/lib/libbinder_ndk.so -llog 2>&1 | grep -E 'error|undefined' | sort | uniq -c | sort -rn | head -40
ls -l o/hostapd && $T/llvm-strip -o o/hostapd.s o/hostapd && readelf -d o/hostapd.s | grep NEEDED
