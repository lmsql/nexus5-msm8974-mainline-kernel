// The power service of Android (IPower/default).
// Screen off: top CPU speed 1036.8 MHz, so that short wakes do not jump to 2.26 GHz. Off: persist.n5.screenoff_cap 0
#include <aidl/android/hardware/power/BnPower.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <chrono>
#include <condition_variable>
#include <fcntl.h>
#include <mutex>
#include <stdio.h>
#include <thread>
#include <string.h>
#include <unistd.h>
#include <sys/system_properties.h>
static void cap(bool screenOn) {
    char v[PROP_VALUE_MAX] = {};
    if (!screenOn && __system_property_get("persist.n5.screenoff_cap", v) > 0 && v[0] == '0') return;
    for (int c = 0; c < 4; c++) {
        char p[96], top[16] = "2265600";
        snprintf(p, sizeof p, "/sys/devices/system/cpu/cpu%d/cpufreq/cpuinfo_max_freq", c);
        int f = open(p, O_RDONLY | O_CLOEXEC);
        if (f >= 0) { ssize_t n = read(f, top, sizeof top - 1); close(f); if (n > 0) top[n] = 0; }
        snprintf(p, sizeof p, "/sys/devices/system/cpu/cpu%d/cpufreq/scaling_max_freq", c);
        f = open(p, O_WRONLY | O_CLOEXEC);
        if (f < 0) continue;
        const char* s = screenOn ? top : "1036800";
        if (write(f, s, strlen(s)) < 0) {}
        close(f);
        break;   // one policy for all four cores
    }
}
// Touch: at least 1190.4 MHz until 0.5 s after the last movement, as the governor alone falls to 422-960 MHz within a swipe.
// Only scaling_min_freq is raised: the kernel lets every upper limit win (heat, camera, screen off).
// Off: persist.n5.boost 0. Other values: persist.n5.boost "<kHz>,<ms>"
static constexpr int kIdleKhz = 300000;
static std::mutex gLock;
static std::condition_variable gWake;
using Clock = std::chrono::steady_clock;
static Clock::time_point gTouchEnd;
static int gTouchKhz = 0;
static bool gScreenOn = true;
static void writeMin(int khz) {
    int f = open("/sys/devices/system/cpu/cpu0/cpufreq/scaling_min_freq", O_WRONLY | O_CLOEXEC);   // one policy for all four cores
    if (f < 0) return;
    char s[16]; int n = snprintf(s, sizeof s, "%d", khz);
    if (write(f, s, n) < 0) {}
    close(f);
}
static void boostThread() {
    std::unique_lock<std::mutex> l(gLock);
    int set = kIdleKhz;
    for (;;) {
        bool touch = gScreenOn && gTouchEnd > Clock::now();
        int want = touch ? gTouchKhz : kIdleKhz;
        if (want != set) { set = want; l.unlock(); writeMin(want); l.lock(); continue; }   // the end may have moved meanwhile
        if (touch) gWake.wait_until(l, gTouchEnd); else gWake.wait(l);
    }
}
static void touchBoost() {   // comes every 100 ms while a finger moves
    int khz = 1190400, ms = 500, a, b; char v[PROP_VALUE_MAX] = {};
    if (__system_property_get("persist.n5.boost", v) > 0) {
        if (!strcmp(v, "0")) return;
        if (sscanf(v, "%d,%d", &a, &b) == 2 && a >= kIdleKhz && a <= 2265600 && b > 0 && b <= 3000) { khz = a; ms = b; }
    }
    std::lock_guard<std::mutex> l(gLock);
    auto now = Clock::now(); bool idle = gTouchEnd <= now;
    gTouchKhz = khz; gTouchEnd = now + std::chrono::milliseconds(ms);
    if (idle) gWake.notify_one();   // while a boost runs, the thread looks at the new end by itself
}
static void screenState(bool on) { std::lock_guard<std::mutex> l(gLock); gScreenOn = on; gWake.notify_one(); }
using namespace aidl::android::hardware::power;
using ndk::ScopedAStatus;
static ScopedAStatus no() { return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION); }
struct Power : BnPower {
    ScopedAStatus setMode(Mode m, bool on) override { if (m == Mode::INTERACTIVE) { cap(on); screenState(on); } return ScopedAStatus::ok(); }
    ScopedAStatus isModeSupported(Mode m, bool* o) override { *o = m == Mode::INTERACTIVE; return ScopedAStatus::ok(); }
    ScopedAStatus setBoost(Boost b, int32_t) override { if (b == Boost::INTERACTION) touchBoost(); return ScopedAStatus::ok(); }
    ScopedAStatus isBoostSupported(Boost b, bool* o) override { *o = b == Boost::INTERACTION; return ScopedAStatus::ok(); }
    ScopedAStatus createHintSession(int32_t, int32_t, const std::vector<int32_t>&, int64_t, std::shared_ptr<IPowerHintSession>*) override { return no(); }
    ScopedAStatus getHintSessionPreferredRate(int64_t*) override { return no(); }
    ScopedAStatus createHintSessionWithConfig(int32_t, int32_t, const std::vector<int32_t>&, int64_t, SessionTag, SessionConfig*, std::shared_ptr<IPowerHintSession>*) override { return no(); }
    ScopedAStatus getSessionChannel(int32_t, int32_t, ChannelConfig*) override { return no(); }
    ScopedAStatus closeSessionChannel(int32_t, int32_t) override { return ScopedAStatus::ok(); }
};
int main() {
    auto p = ndk::SharedRefBase::make<Power>();
    ABinderProcess_setThreadPoolMaxThreadCount(0);
    if (AServiceManager_addService(p->asBinder().get(), "android.hardware.power.IPower/default")) return 1;
    std::thread(boostThread).detach();   // only once registered: a waiting thread would hold up an exit
    ABinderProcess_joinThreadPool();
}
