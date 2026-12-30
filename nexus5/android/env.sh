# Common settings, sourced by the other scripts. WORK holds everything that is downloaded or built.
set -e -o pipefail
HERE=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
WORK=${WORK:-$HERE/work}; OUT=${OUT:-$WORK/out}; NDK=${NDK:-$WORK/ndk}; JOBS=${JOBS:-$(nproc)}
LLVM=$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin
CC=$LLVM/armv7a-linux-androideabi35-clang; CXX=$CC++
mkdir -p "$WORK" "$OUT"
if [ ! -d "$NDK" ]; then
    f=android-ndk-r27c-linux.zip
    curl -fL -o "$WORK/$f" "https://dl.google.com/android/repository/$f"
    echo "090e8083a715fdb1a3e402d0763c388abb03fb4e  $WORK/$f" | sha1sum -c
    unzip -q "$WORK/$f" -d "$WORK/ndk.tmp"; mv "$WORK"/ndk.tmp/android-ndk-r27c "$NDK"; rmdir "$WORK/ndk.tmp"; rm "$WORK/$f"
fi
