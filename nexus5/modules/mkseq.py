#!/usr/bin/python3
"""Cut the LC898111A register sequences out of LG's GPL driver.

usage: mkseq.py lgit_ois_onsemi.c lgit_ois_onsemi.h > lc898111a-seq.h
Code and numbers stay as LG wrote them; only what the 7.3 kernel needs differs.
"""
import re
import sys

src = open(sys.argv[1], encoding="latin-1").read()
hdr = open(sys.argv[2], encoding="latin-1").read()

# header: constants, types and register names
h = hdr[hdr.index("#define FS_SEL"):hdr.rindex("#endif")]
h = re.sub(r"struct STCMDTBL \{.*?\n\};\n", "", h, flags=re.S)
h = re.sub(r"/\*\*\* caution.*?typedef union DWDVAL UnDwdVal;\n", "", h, flags=re.S)
h = h.replace("unsigned long UlRamDat", "u32 UlRamDat")
h = re.sub(r"unsigned long (UlG[xy]gVal)", r"u32 \1", h)

# limits, globals and tables
a = src.index("#define OIS_FW_POLLING_PASS")
b = src.index("static void with_time")
top = src[a:b]
top = re.sub(r"#define OIS_FW_POLLING_PASS.*", "#define OIS_FW_POLLING_PASS      0", top)
top = re.sub(r"#define OIS_FW_POLLING_FAIL.*", "#define OIS_FW_POLLING_FAIL      -ETIMEDOUT", top)
top = re.sub(r"^const struct", "static const struct", top, flags=re.M)
top = re.sub(r"^(stCalDat|unsigned char|unsigned short) ", r"static \1 ", top, flags=re.M)
top = re.sub(r"static unsigned char UcOscAdjFlg;.*\n", "", top)


def func(name):
    m = re.search(r"^static [\w ]+ \*?" + name + r"\([^)]*\)\n\{.*?^\}\n", src, re.S | re.M)
    if not m:
        sys.exit("function not found: " + name)
    return m.group(0)


names = """version_info init_clk init_io_port acc_wait init_digital_gyro init_mon drv_sw
init_srv clear_gyro set_pan_tilt_mode init_gyro init_hll_filter init_gyro_filter
auto_gain_ctrl_sw init_adjust srv_con stanby_on return_center s2_process gyro_control
ois_enable ois_diable vs_mode_convert""".split()
body = "\n".join(func(n) for n in names)
body = re.sub(r"\n\tCDBG\([^;]*;", "", body)
body = body.replace("\tspigyrocheck = UcRamIni0;\n", "")
body = body.replace("\tUcOscAdjFlg = 0; /* Osc adj flag */\n\n", "")

print("/* SPDX-License-Identifier: GPL-2.0-only */")
print("/* Copyright (c) 2013, The LG Electronics. All rights reserved. */")
print("/* Made by mkseq.py from lgit_ois_onsemi.[ch] of Google's msm 3.4 kernel. */\n")
print(h + "\n" + top + "\n" + body)
