# Builds wpa_supplicant (AIDL) for Android 15 from the AOSP sources in ~/gfx/wifi.
# Enterprise certificates from keystore2 are left out; home networks (WPA2/WPA3) do not need them.
cd ~/gfx/wifi; B=refs/heads/android15-qpr2-release; G=https://android.googlesource.com/platform
[ -d base ] || { mkdir base; curl -fsSL "$G/system/libbase/+archive/$B.tar.gz" | tar xz -C base; }
T=$HOME/gfx/ndk/toolchains/llvm/prebuilt/linux-x86_64/bin; CC=$T/armv7a-linux-androideabi35-clang; CXX=$CC++
export LD_LIBRARY_PATH=$HOME/gfx/tools/lib64
COM="-O2 -fPIC -ffunction-sections -fdata-sections -fvisibility=hidden -D_GNU_SOURCE"
# cc LIB FLAGS SOURCES...: compile into o/LIB/*.o (only what changed) and archive
lib() { L=$1; F=$2; shift 2; mkdir -p o/$L; echo "$F" > o/$L.flags.new
  cmp -s o/$L.flags.new o/$L.flags || rm -f o/$L/*.o; mv o/$L.flags.new o/$L.flags; : > o/$L.err
  for s in "$@"; do n=o/$L/$(echo $s | tr '/.' '__').o; [ $n -nt $s ] || case $s in *.c) echo "$CC $F -c $s -o $n";; *.S) echo "$CC $F -c $s -o $n";; *) echo "$CXX -std=c++20 -fno-operator-names $F -c $s -o $n";; esac; done > o/$L.cmds
  xargs -P6 -d '\n' -I{} sh -c '{}' < o/$L.cmds 2>> o/$L.err
  rm -f o/lib$L.a; $T/llvm-ar rc o/lib$L.a o/$L/*.o; echo "$L: $(ls o/$L/*.o | wc -l)/$# objects, $(grep -c 'error:' o/$L.err) errors"; grep 'error:' o/$L.err | head -${ERRS:-12}; }
mkdir -p o stub/inc/aidl
# --- AIDL interfaces
mkdir -p os/android/os; echo 'package android.os; @JavaOnlyStableParcelable @NdkOnlyStableParcelable parcelable PersistableBundle cpp_header "binder/PersistableBundle.h" ndk_header "android/persistable_bundle_aidl.h";' > os/android/os/PersistableBundle.aidl
if [ ! -f gen/ok ]; then rm -rf gen; mkdir -p gen/inc gen/src
  W=wcommon/aidl_api/android.hardware.wifi.common/1; S=supp/aidl_api/android.hardware.wifi.supplicant/current
  a() { ~/gfx/tools/bin/aidl --lang=ndk --structured --stability=vintf --version $1 --hash $2 --min_sdk_version=35 $4 -I os -I $3 -h gen/inc -o gen/src $(find $3 -name '*.aidl') || echo AIDLFAIL $3; }
  a 1 $(tail -1 $W/.hash) $W ""; a 4 notfrozen $S "-I $W"
  [ $(find gen/src -name '*.cpp' | wc -l) -gt 60 ] && touch gen/ok
fi
BND="-I$HOME/gfx/aosp/bndk/include_ndk -I$HOME/gfx/aosp/bndk/include_cpp -I$HOME/gfx/aosp/bndk/include_platform"
lib aidl "$COM -w -Igen/inc $BND" $(find gen/src -name '*.cpp')
# --- BoringSSL, libnl, libbase
BC=$(make -s -f - <<'E'
LOCAL_PATH := bssl
include bssl/sources.mk
$(info $(addprefix bssl/,$(crypto_sources)))
x: ;
E
)
lib crypto "$COM -w -DBORINGSSL_IMPLEMENTATION -DOPENSSL_NO_ASM -DOPENSSL_SMALL -Ibssl/src/include -Ibssl/include -Ibssl/src/crypto -Ibssl/src" $BC
BS=$(ls bssl/src/ssl/*.cc | grep -v _test)
lib ssl "$COM -w -DBORINGSSL_IMPLEMENTATION -DOPENSSL_NO_ASM -Ibssl/src/include -Ibssl/include -Ibssl/src -fno-exceptions -fno-rtti" $BS
NS=$(sed -n '/^    srcs: \[/,/^    \]/p' libnl/Android.bp | grep -o '"[^"]*\.c"' | tr -d '"' | sed 's,^,libnl/,')
lib nl "$COM -w -D_BSD_SOURCE -D_NL_SYSCONFDIR_LIBNL=\\\"/etc/libnl\\\" -Ilibnl/include -Ilibnl -Ilibnl/lib" $NS
lib base "$COM -w -Ibase/include -I$HOME/gfx/aosp/cutils" base/file.cpp base/strings.cpp base/stringprintf.cpp base/posix_strerror_r.cpp base/logging.cpp base/threads.cpp
# --- wpa_supplicant
cat > stub/inc/stub.h <<'E'
#pragma once
E
mkdir -p stub/inc/aidl/android/system/keystore2 stub/inc/cutils stub/inc/private stub/inc/log
for h in IKeystoreService ResponseCode; do echo '#pragma once' > stub/inc/aidl/android/system/keystore2/$h.h; done
cat > stub/inc/cutils/properties.h <<'E'
#pragma once
#include <string.h>
#include <sys/system_properties.h>
#define PROPERTY_VALUE_MAX 92
#define PROPERTY_KEY_MAX 128
static inline int property_get(const char *k, char *v, const char *d) {
    int n = __system_property_get(k, v);
    if (n <= 0 && d) { n = (int)strlen(d); memcpy(v, d, n + 1); }
    return n;
}
static inline int property_set(const char *k, const char *v) { return __system_property_set(k, v); }
E
cat > stub/inc/cutils/sockets.h <<'E'
#pragma once
#include <stdio.h>
#include <stdlib.h>
#define ANDROID_SOCKET_ENV_PREFIX "ANDROID_SOCKET_"
static inline int android_get_control_socket(const char *name) {
    char k[96]; snprintf(k, sizeof k, "ANDROID_SOCKET_%s", name);
    const char *v = getenv(k); return v ? atoi(v) : -1;
}
E
cat > stub/inc/log/log.h <<'E'
#pragma once
#include <android/log.h>
#ifndef LOG_TAG
#define LOG_TAG "wpa_supplicant"
#endif
#define ALOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#define ALOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define ALOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define ALOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define android_errorWriteLog(a, b) ((void)0)
E
cat > stub/inc/log/log_event_list.h <<'E'
#pragma once
// The security log of system_server is not fed from here.
typedef void *android_log_context;
static inline android_log_context create_android_logger(unsigned t) { (void)t; return 0; }
#define android_log_write_int32(...) (0)
#define android_log_write_string8(...) (0)
#define android_log_write_list(...) (0)
#define android_log_destroy(...) (0)
#define LOG_ID_SECURITY 6
E
cat > stub/certs.cpp <<'E'
// Stands in for aidl/vendor/certificate_utils.cpp and libkeystore-engine: no keystore2 certificates.
#include "certificate_utils.h"
namespace aidl::android::hardware::wifi::supplicant::certificate_utils {
std::optional<std::vector<uint8_t>> getCertificate(const std::string& alias, const std::shared_ptr<INonStandardCertCallback>& cb) {
    std::vector<uint8_t> blob;
    if (cb && cb->getBlob(alias, &blob).isOk()) return blob;
    return std::nullopt;
}
std::optional<std::vector<std::string>> listAliases(const std::string& prefix, const std::shared_ptr<INonStandardCertCallback>& cb) {
    std::vector<std::string> v;
    if (cb && cb->listAliases(prefix, &v).isOk()) return v;
    return std::nullopt;
}
}
extern "C" __attribute__((visibility("default"))) EVP_PKEY* EVP_PKEY_from_keystore(const char*) { return nullptr; }
E
W=wpa/wpa_supplicant; V=$W/aidl/vendor
DEF=$(sed 's/-Wall -Werror//; s/"/\\"/g; s/\\\\"/\\"/g' stub/cflags)
DEF=$(tr ' ' '\n' < stub/cflags | grep '^-D' | grep -v 'POSTFIX\|LOG_NAME\|_DIR\|CIPHERS' | tr '\n' ' ')
cat > stub/inc/wpadefs.h <<'E'
#pragma once
#define VERSION_STR_POSTFIX "-15"
#define ANDROID_LOG_NAME "wpa_supplicant"
#define CONFIG_CTRL_IFACE_CLIENT_DIR "/data/vendor/wifi/wpa/sockets"
#define CONFIG_CTRL_IFACE_DIR "/data/vendor/wifi/wpa/sockets"
#define TLS_DEFAULT_CIPHERS "DEFAULT:!EXP:!LOW"
E
INC="-Istub/inc -include stub/inc/wpadefs.h -I$W -I$W/src -I$W/src/common -I$W/src/drivers -I$W/src/eap_common -I$W/src/eapol_supp -I$W/src/eap_peer -I$W/src/eap_server -I$W/src/l2_packet -I$W/src/rsn_supp -I$W/src/utils -I$W/src/wps -I$W/src/pasn -I$W/aidl -I$V -I$W/aidl/shared -Ilibnl/include -Ibssl/src/include"
lib wpa "$COM -w -DANDROID $DEF $INC" $(tr ' ' '\n' < stub/srcs | grep . | sed "s,^,$W/,")
VS=$(ls $V/*.cpp | grep -v certificate_utils)
lib wpaaidl "$COM -w -DANDROID $DEF $INC -Igen/inc $BND -Ibase/include" $VS stub/certs.cpp
$CXX -fPIE -pie -static-libstdc++ -Wl,--gc-sections -Wl,--allow-shlib-undefined -o o/wpa_supplicant -Wl,--start-group o/wpa/*.o o/libwpaaidl.a o/libaidl.a o/libssl.a o/libcrypto.a o/libnl.a o/libbase.a -Wl,--end-group ~/gsi/km/lib/libbinder_ndk.so -llog 2>&1 | grep -E 'error|undefined' | sort | uniq -c | sort -rn | head -40
ls -l o/wpa_supplicant && $T/llvm-strip -o o/wpa_supplicant.s o/wpa_supplicant && readelf -d o/wpa_supplicant.s | grep NEEDED
