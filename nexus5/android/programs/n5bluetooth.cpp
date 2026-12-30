// SPDX-License-Identifier: Apache-2.0
// IBluetoothHci/default over the kernel's HCI user channel (hci_uart + btbcm on the BCM4339's serial port).
// The kernel powers the chip and loads its firmware when the channel is opened.
#include <aidl/android/hardware/bluetooth/BnBluetoothHci.h>
#include <atomic>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <android/log.h>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <mutex>
#include <poll.h>
#include <string>
#include <sys/eventfd.h>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>
#define LOG(...) __android_log_print(ANDROID_LOG_INFO, "n5bluetooth", __VA_ARGS__)
using namespace aidl::android::hardware::bluetooth;
using ndk::ScopedAStatus;
using Bytes = std::vector<uint8_t>;
struct sockaddr_hci { sa_family_t family; unsigned short dev, channel; };
enum { CMD = 1, ACL = 2, SCO = 3, EVT = 4, ISO = 5 };

static std::mutex gWarm;
static void probeAgain() {
    for (const char* f : {"unbind", "bind"}) { int d = open((std::string("/sys/bus/serial/drivers/hci_uart_bcm/") + f).c_str(), O_WRONLY | O_CLOEXEC); if (d >= 0) { write(d, "serial0-0", 9); close(d); } usleep(200000); }
}
static int openHci() {
    sockaddr_hci a = {AF_BLUETOOTH, 0, 1 /* HCI_CHANNEL_USER */};
    for (int i = 0; i < 100; i++) {                 // busy while the kernel still sets the chip up
        int fd = socket(AF_BLUETOOTH, SOCK_RAW | SOCK_CLOEXEC, 1 /* BTPROTO_HCI */);
        if (fd < 0) { LOG("socket: %s", strerror(errno)); return -1; }
        if (!bind(fd, (sockaddr*)&a, sizeof a)) return fd;
        int e = errno; close(fd);
        if (i == 40) {                              // the first setup failed (chip not ready): probe it again
            LOG("probing the chip again (%s)", strerror(e));
            probeAgain();
        }
        if (e != EBUSY && e != ENODEV && e != EALREADY && e != EINPROGRESS) { LOG("bind: %s", strerror(e)); return -1; }
        usleep(100000);
    }
    LOG("hci0 not available"); return -1;
}

// Send one command and wait for its Command Complete event; returns the parameters after the opcode.
static bool command(int fd, uint16_t op, const Bytes& p, Bytes* out = nullptr) {
    Bytes b = {CMD, uint8_t(op), uint8_t(op >> 8), uint8_t(p.size())}; b.insert(b.end(), p.begin(), p.end());
    if (write(fd, b.data(), b.size()) != (ssize_t)b.size()) return false;
    for (int i = 0; i < 50; i++) {
        pollfd f = {fd, POLLIN, 0}; if (poll(&f, 1, 2000) <= 0) return false;
        uint8_t r[2048]; ssize_t n = read(fd, r, sizeof r);
        if (n >= 7 && r[0] == EVT && r[1] == 0x0e && r[4] == uint8_t(op) && r[5] == op >> 8) { if (out) out->assign(r + 6, r + n); return r[6] == 0; }
        if (n >= 7 && r[0] == EVT && r[1] == 0x0f && r[5] == uint8_t(op) && r[6] == op >> 8) return r[3] == 0;
    }
    return false;
}

static uint16_t revision(int fd) { Bytes v; return command(fd, 0x1001, {}, &v) && v.size() >= 4 ? v[2] | v[3] << 8 : 0; }
// The kernel loads the chip's firmware once, when it finds the chip. If that is before the file can be reached (seen on 1 of 4 starts), the
// chip runs without it: revision 0, and a search finds almost nothing, off and on does not help. Then the kernel must find it again.
static int openPatched(int tries) {
    int fd = openHci();
    while (fd >= 0 && !revision(fd) && tries-- > 0) {
        __android_log_print(ANDROID_LOG_WARN, "n5bluetooth", "the chip runs without its firmware, probing it again");
        close(fd); probeAgain(); fd = openHci();
        if (fd >= 0) __android_log_print(ANDROID_LOG_WARN, "n5bluetooth", "firmware revision now %x", revision(fd));
    }
    return fd;
}

// This phone's own address, copied once from the persist partition (6 bytes as written); never logged.
static void setAddress(int fd) {
    uint8_t a[6]; int f = open("/data/vendor/bluetooth/bdaddr", O_RDONLY | O_CLOEXEC); ssize_t n = f < 0 ? -1 : read(f, a, 6); if (f >= 0) close(f);
    if (n != 6) { LOG("no own address, using the chip's"); return; }
    command(fd, 0x0c03, {}); LOG("own address: %s", command(fd, 0xfc01, {a[5], a[4], a[3], a[2], a[1], a[0]}) ? "ok" : "refused");
}

// Several LE advertisements at once (command fd54). The chip counts the sets from 1 and takes 1 to 4 (0 is refused with error 12, and
// so is 5, although it reports 5). Android 17 counts from 0 (flag multi_adv_index, fixed in the build) and does not tell the app about
// the refusal. So the numbers move by one on the way, once Android's first number after the start is 0, and it hears of 4 sets.
// Only with the firmware this was measured with: 0113, whose HCI revision is 0x229 (Google's 0079 says 0x153).
struct Adverts {
    std::atomic<bool> on{false};          // firmware 0113 is in the chip
    std::atomic<int> shift{-1};   // -1: no number seen yet
    void start(uint16_t rev) { on = rev == 0x229; shift = -1; LOG("firmware revision %x, advertisement numbers %s", rev, on ? "corrected" : "as they are"); }
    void toChip(uint8_t* c, size_t n) {   // opcode, length, sub-command ...
        if (!on) return;
        static const uint8_t at[6] = {0, 22, 33, 33, 7, 2};   // where each sub-command has the number
        if (n < 4 || c[0] != 0x54 || c[1] != 0xfd || c[3] < 1 || c[3] > 5 || n <= 3u + at[c[3]]) return;
        uint8_t& i = c[3 + at[c[3]]];
        if (shift < 0) { shift = i == 0; LOG("Android counts the advertisements from %d", i); }
        if (shift) i++;
    }
    void toAndroid(uint8_t* e, size_t n) {   // event, length ...
        if (!on) return;
        if (n >= 7 && e[0] == 0x0e && e[3] == 0x53 && e[4] == 0xfd && !e[5] && e[6] == 5) e[6] = 4;
        if (n >= 5 && e[0] == 0xff && e[2] == 0x55 && shift == 1 && e[3]) { LOG("advertisement %d ended, reason %x", e[3] - 1, e[4]); e[3]--; }   // a connection
    }
};

struct Hci : BnBluetoothHci {
    Adverts adverts;
    std::mutex mu; int fd = -1, stop = -1; std::thread rd; std::shared_ptr<IBluetoothHciCallbacks> cb;
    ndk::ScopedAIBinder_DeathRecipient death{AIBinder_DeathRecipient_new([](void* c) { LOG("client died"); ((Hci*)c)->shut(); })};

    static void reader(int fd, int stop, std::shared_ptr<IBluetoothHciCallbacks> cb, Adverts* adverts) {
        Bytes b(4096);
        for (;;) {
            pollfd f[2] = {{fd, POLLIN, 0}, {stop, POLLIN, 0}};
            if (poll(f, 2, -1) < 0) { if (errno == EINTR) continue; break; }
            if (f[1].revents) return;
            if (!(f[0].revents & POLLIN)) { LOG("hci closed (%x)", f[0].revents); break; }
            ssize_t n = read(fd, b.data(), b.size()); if (n < 0 && (errno == EINTR || errno == EAGAIN)) continue;
            if (n <= 1) { LOG("read: %s", n < 0 ? strerror(errno) : "empty"); break; }
            Bytes d(b.begin() + 1, b.begin() + n);
            if (b[0] == EVT) { adverts->toAndroid(d.data(), d.size()); cb->hciEventReceived(d); } else if (b[0] == ACL) cb->aclDataReceived(d);
            else if (b[0] == SCO) cb->scoDataReceived(d); else if (b[0] == ISO) cb->isoDataReceived(d);
        }
        Bytes err = {0x10, 0x01, 0x00}; cb->hciEventReceived(err);   // Hardware Error: the stack restarts itself
    }
    void shut() {
        std::lock_guard<std::mutex> g(mu); if (fd < 0) return;
        eventfd_write(stop, 1); if (rd.joinable()) { if (rd.get_id() == std::this_thread::get_id()) rd.detach(); else rd.join(); }
        ::close(fd); ::close(stop); fd = stop = -1;
        if (cb) AIBinder_unlinkToDeath(cb->asBinder().get(), death.get(), this);
        cb = nullptr; LOG("off");
    }
    ScopedAStatus initialize(const std::shared_ptr<IBluetoothHciCallbacks>& c) override {
        if (!c) return ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
        bool busy; { std::lock_guard<std::mutex> g(mu); busy = fd >= 0; }
        if (busy) { shut(); c->initializationComplete(Status::ALREADY_INITIALIZED); return ScopedAStatus::ok(); }
        std::lock_guard<std::mutex> w(gWarm); int s = openPatched(1);   // waits for warm()
        if (s < 0) { c->initializationComplete(Status::UNABLE_TO_OPEN_INTERFACE); return ScopedAStatus::ok(); }
        setAddress(s);
        uint16_t rev = revision(s);
        {
            std::lock_guard<std::mutex> g(mu); fd = s; stop = eventfd(0, EFD_CLOEXEC); cb = c;
            AIBinder_linkToDeath(c->asBinder().get(), death.get(), this);
            adverts.start(rev); rd = std::thread(reader, fd, stop, c, &adverts);
        }
        LOG("on"); c->initializationComplete(Status::SUCCESS); return ScopedAStatus::ok();
    }
    ScopedAStatus close() override { shut(); return ScopedAStatus::ok(); }
    ScopedAStatus send(uint8_t type, const Bytes& v) {
        if (v.empty()) return ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
        std::lock_guard<std::mutex> g(mu); if (fd < 0) return ScopedAStatus::fromExceptionCode(EX_ILLEGAL_STATE);
        Bytes b; b.reserve(v.size() + 1); b.push_back(type); b.insert(b.end(), v.begin(), v.end());
        if (type == CMD) adverts.toChip(b.data() + 1, v.size());
        ssize_t n; do n = write(fd, b.data(), b.size()); while (n < 0 && (errno == EINTR || errno == EAGAIN));
        if (n != (ssize_t)b.size()) LOG("write type %d: %s", type, strerror(errno));
        return ScopedAStatus::ok();
    }
    ScopedAStatus sendHciCommand(const Bytes& v) override { return send(CMD, v); }
    ScopedAStatus sendAclData(const Bytes& v) override { return send(ACL, v); }
    ScopedAStatus sendScoData(const Bytes& v) override { return send(SCO, v); }
    ScopedAStatus sendIsoData(const Bytes& v) override { return send(ISO, v); }
};

// Get the chip ready before Android asks: its first setup after the boot can fail, and the stack waits only 3 s.
static void warm() { std::lock_guard<std::mutex> w(gWarm); int fd = openPatched(3); LOG("chip %s", fd < 0 ? "not ready" : "ready"); if (fd >= 0) close(fd); }

int main() {
    std::thread(warm).detach();
    auto h = ndk::SharedRefBase::make<Hci>();
    ABinderProcess_setThreadPoolMaxThreadCount(2); ABinderProcess_startThreadPool();
    if (AServiceManager_addService(h->asBinder().get(), "android.hardware.bluetooth.IBluetoothHci/default")) return 1;
    ABinderProcess_joinThreadPool();
}
