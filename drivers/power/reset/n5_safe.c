// SPDX-License-Identifier: GPL-2.0-only
/*
 * Nexus 5 test boots that come back by themselves. Command line:
 *   n5_safe=SECS       panic (warm reset to the bootloader) unless 1 is written to
 *                      /sys/module/n5_safe/parameters/ok within SECS
 *   n5_safe_test=N     1 panic right after the memory setup, 2 panic at early_initcall,
 *                      3 one CPU hangs with interrupts off, 4 hang that only the time limit sees
 * The mark "stop in the bootloader" is in IMEM from the first moment on. Not covered: all CPUs stuck with
 * interrupts off, or a kernel that does not get as far as n5_safe_early().
 */
#include <linux/delay.h>
#include <linux/hrtimer.h>
#include <linux/init.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/panic.h>
#include <linux/reboot.h>

#define MARK 0x77665500

static unsigned int limit, test;
static void __iomem *mark, *ps_hold;
static struct hrtimer timer;
static bool ok;
module_param(ok, bool, 0644);

static int __init n5_safe_setup(char *s) { return kstrtouint(s, 0, &limit); }
early_param("n5_safe", n5_safe_setup);
static int __init n5_safe_test_setup(char *s) { return kstrtouint(s, 0, &test); }
early_param("n5_safe_test", n5_safe_test_setup);

/* For a panic before the normal restart driver is there; its handler comes first later on */
static int n5_safe_restart(struct notifier_block *nb, unsigned long mode, void *cmd)
{
	writel(MARK, mark);
	writel(0, ps_hold);
	mdelay(1000);
	return NOTIFY_DONE;
}
static struct notifier_block restart_nb = { .notifier_call = n5_safe_restart, .priority = 1 };

static enum hrtimer_restart n5_safe_fire(struct hrtimer *t)
{
	if (!ok) {
		writel(MARK, mark);
		panic("n5_safe: no OK from Android after %u s", limit);
	}
	return HRTIMER_NORESTART;
}

void __init n5_safe_early(void)
{
	if (!limit)
		return;
	mark = ioremap(0xfe80565c, 4);
	ps_hold = ioremap(0xfc4ab000, 4);
	if (!mark || !ps_hold) {
		pr_err("n5_safe: no access, off\n");
		limit = 0;
		return;
	}
	writel(MARK, mark);
	if (readl(mark) != MARK) {
		pr_err("n5_safe: the mark does not stick, off\n");
		limit = 0;
		return;
	}
	register_restart_handler(&restart_nb);
	pr_info("n5_safe: mark set, limit %u s\n", limit);
	if (test == 1)
		panic("n5_safe: test 1");
}

static int __init n5_safe_start(void)
{
	if (!limit)
		return 0;
	hrtimer_setup(&timer, n5_safe_fire, CLOCK_MONOTONIC, HRTIMER_MODE_ABS_HARD);
	hrtimer_start(&timer, ktime_set(limit, 0), HRTIMER_MODE_ABS_HARD);
	if (test == 2)
		panic("n5_safe: test 2");
	return 0;
}
early_initcall(n5_safe_start);

static int __init n5_safe_hang(void)
{
	if (!limit || test < 3)
		return 0;
	pr_info("n5_safe: test %u, hanging now\n", test);
	if (test == 3)
		local_irq_disable();
	for (;;)
		if (test == 3)
			cpu_relax();
		else
			msleep(1000);
}
late_initcall_sync(n5_safe_hang);
