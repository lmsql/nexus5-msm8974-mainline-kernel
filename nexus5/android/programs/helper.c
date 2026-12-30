// SPDX-License-Identifier: Apache-2.0
//  helper ext4crypt DEV    switch on the ext4 feature "encrypt" of an unmounted file system
//  helper usbawake         no sleep while a computer talks to the phone over USB
//  helper reboot           sync and reboot to the bootloader
//  helper mark TEXT        write a line to the kernel log
#define _GNU_SOURCE
#include <fcntl.h>
#include <linux/reboot.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/syscall.h>
#include <unistd.h>

static void do_reboot(void) {
    sync();
    syscall(SYS_reboot, LINUX_REBOOT_MAGIC1, LINUX_REBOOT_MAGIC2, LINUX_REBOOT_CMD_RESTART2, "bootloader");
}
static void mark(const char *t) {
    int fd = open("/dev/kmsg", O_WRONLY);
    if (fd >= 0) { dprintf(fd, "<4>gsi-init: %s\n", t); close(fd); }
}
// Like the stock msm_otg driver: no sleep while a computer talks to us over USB. A charger or a sleeping
// computer does not count. Off switch: setprop persist.n5.usb_awake 0 (vendor.rc turns it into the file).
static void usb_awake(void) {
    static int u = -1, l = -1; char b[32] = "";
    if (u < 0) u = open("/sys/class/udc/ci_hdrc.0/state", O_RDONLY);
    if (l < 0) l = open("/sys/power/wake_lock", O_WRONLY);
    if (u < 0 || l < 0) return;
    // After OTG host mode the UDC is a new device: the old file only gives errors, so open it again next time.
    if (pread(u, b, 31, 0) <= 0) { close(u); u = -1; return; }
    if (strncmp(b, "configured", 10)) return;
    if (access("/dev/n5_usb_sleep", F_OK)) (void)!write(l, "n5_usb 5000000000", 17);
}

// Same as "tune2fs -O encrypt": a data wipe in the recovery makes a file system without that feature, and Android
// cannot start its file encryption then. Only the first superblock is changed; e2fsck renews the copies.
// 0: on now, 3: the journal must be replayed first (mount and unmount), 1: not touched.
static uint32_t crc32c(const uint8_t *p, size_t n) {
    uint32_t c = ~0u;
    while (n--) { c ^= *p++; for (int i = 0; i < 8; i++) c = c >> 1 ^ (c & 1 ? 0x82f63b78 : 0); }
    return c;
}
static int ext4crypt(const char *dev) {
    uint8_t b[1024]; uint32_t inc, ro, sum; uint16_t magic;
    int fd = open(dev, O_RDWR | O_CLOEXEC);
    if (fd < 0 || pread(fd, b, sizeof b, 1024) != sizeof b) { mark("ext4crypt: cannot read"); return 1; }
    memcpy(&magic, b + 0x38, 2); memcpy(&inc, b + 0x60, 4); memcpy(&ro, b + 0x64, 4); memcpy(&sum, b + 0x3fc, 4);
    if (magic != 0xef53 || !(inc & 0x40)) { mark("ext4crypt: not ext4"); return 1; }                // 0x40 extents
    if ((ro & 0x400) && sum != crc32c(b, 0x3fc)) { mark("ext4crypt: bad superblock checksum"); return 1; }  // 0x400 metadata_csum
    if (inc & 0x10000) return 0;
    if (inc & 4) return 3;
    inc |= 0x10000; memcpy(b + 0x60, &inc, 4);
    if (!b[0x254]) { b[0x254] = 1; b[0x255] = 4; }      // s_encrypt_algos as tune2fs sets them
    if (ro & 0x400) { sum = crc32c(b, 0x3fc); memcpy(b + 0x3fc, &sum, 4); }
    if (pwrite(fd, b, sizeof b, 1024) != sizeof b || fsync(fd)) { mark("ext4crypt: cannot write"); return 1; }
    mark("userdata: encryption feature switched on"); return 0;
}

int main(int c, char **v) {
    if (c < 2) return 2;
    if (!strcmp(v[1], "mark")) { mark(c > 2 ? v[2] : ""); return 0; }
    if (!strcmp(v[1], "reboot")) { do_reboot(); return 1; }
    if (!strcmp(v[1], "ext4crypt") && c > 2) return ext4crypt(v[2]);
    if (!strcmp(v[1], "usbawake")) for (;; sleep(2)) usb_awake();
    return 2;
}
