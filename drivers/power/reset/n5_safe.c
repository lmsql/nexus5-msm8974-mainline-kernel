// SPDX-License-Identifier: GPL-2.0-only
/*
 * Nexus 5 test boots that come back by themselves. Command line:
 *   n5_safe=SECS       panic (warm reset to the bootloader) unless 1 is written to
 *                      /sys/module/n5_safe/parameters/ok within SECS
 *   n5_safe_test=N     1 panic right after the memory setup, 2 panic at early_initcall,
 *                      3 one CPU hangs with interrupts off, 4 hang that only the time limit sees
 * The mark "stop in the bootloader" is in IMEM from the first moment on.
 * The SoC watchdog runs from late_initcall on (n5_safe.wdt=0 leaves it off): a work item visits one CPU after
 * the other and feeds it. When a CPU does not answer for 11 s, as in the vendor kernel, the bark interrupt goes
 * to the next one, which panics; if nobody answers any more, the chip resets 3 s later. A phone on which
 * Android had said OK starts Android again, one that had not stops in the bootloader, so that a kernel that
 * cannot start does not go round for ever. Off during system suspend.
 */
#include <linux/delay.h>
#include <linux/hrtimer.h>
#include <linux/init.h>
#include <linux/io.h>
#include <linux/interrupt.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_irq.h>
#include <linux/suspend.h>
#include <linux/workqueue.h>
#include <linux/panic.h>
#include <linux/panic_notifier.h>
#include <linux/smp.h>
#include <linux/thermal.h>
#include <linux/reboot.h>

#define MARK 0x77665500

static unsigned int limit, test;
static void __iomem *mark, *ps_hold;
static struct hrtimer timer;
static bool ok;
#define NORMAL 0x77665501
/* Android said OK: from now on a reset that misses the reboot-mode driver boots Android again */
static int ok_set(const char *val, const struct kernel_param *kp)
{
	int ret = param_set_bool(val, kp);

	if (!ret && ok && mark)
		writel(NORMAL, mark);
	return ret;
}
static const struct kernel_param_ops ok_ops = { .set = ok_set, .get = param_get_bool };
module_param_cb(ok, &ok_ops, &ok, 0644);

static int __init n5_safe_setup(char *s) { return kstrtouint(s, 0, &limit); }
early_param("n5_safe", n5_safe_setup);
static int __init n5_safe_test_setup(char *s) { return kstrtouint(s, 0, &test); }
early_param("n5_safe_test", n5_safe_test_setup);

/* For a panic before the normal restart driver is there; its handler comes first later on */
static int n5_safe_restart(struct notifier_block *nb, unsigned long mode, void *cmd)
{
	/* once Android said OK, an ordinary restart keeps the mode the reboot-mode driver wrote
	 * (this handler runs last, after msm-poweroff's 10 s; it used to turn a slow reset into "stop in the bootloader") */
	if (ok && !oops_in_progress)
		return NOTIFY_DONE;
	writel(ok ? NORMAL : MARK, mark);
	writel(0, ps_hold);
	mdelay(1000);
	return NOTIFY_DONE;
}
static struct notifier_block restart_nb = { .notifier_call = n5_safe_restart, .priority = 1 };
/* first restart handler: log what the bootloader will see (pr_emerg reaches pstore) */
static int n5_safe_report(struct notifier_block *nb, unsigned long mode, void *cmd)
{
	pr_emerg("n5_safe: restart cmd '%s' mark %08x ok %d\n", cmd ? (char *)cmd : "", readl(mark), ok);
	return NOTIFY_DONE;
}
static struct notifier_block report_nb = { .notifier_call = n5_safe_report, .priority = 255 };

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
	register_restart_handler(&report_nb);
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

#define WDT_HZ 32765
static void __iomem *wdt;
static bool use_wdt = true;
module_param_named(wdt, use_wdt, bool, 0444);
static int bark;
static void n5_wdt_visit(struct work_struct *w);
static DECLARE_DELAYED_WORK(wdt_work, n5_wdt_visit);
static struct workqueue_struct *wdt_wq;	/* its own, with a rescuer: no memory needed to feed */

static void n5_wdt_set(unsigned int bark_s, unsigned int bite_s)
{
	writel(0, wdt + 0x8);
	writel(1, wdt + 0x4);
	writel(bark_s * WDT_HZ, wdt + 0x10);
	writel(bite_s * WDT_HZ, wdt + 0x14);
	writel(1, wdt + 0x8);
}

static unsigned int n5_next_cpu(unsigned int cpu)
{
	cpu = cpumask_next(cpu, cpu_online_mask);
	return cpu < nr_cpu_ids ? cpu : cpumask_first(cpu_online_mask);
}

static void n5_wdt_visit(struct work_struct *w)
{
	unsigned int next;

	writel(1, wdt + 0x4);
	cpus_read_lock();
	next = n5_next_cpu(raw_smp_processor_id());
	irq_set_affinity(bark, cpumask_of(n5_next_cpu(next)));
	queue_delayed_work_on(next, wdt_wq, &wdt_work, 3 * HZ);
	cpus_read_unlock();
}

static irqreturn_t n5_wdt_bark(int irq, void *d)
{
	writel(1, wdt + 0x4);
	writel(ok ? NORMAL : MARK, mark);
	panic("n5_safe: a CPU is stuck (watchdog bark)");
	return IRQ_HANDLED;
}

static void n5_wdt_start(void)
{
	n5_wdt_set(11, 14);
	queue_delayed_work(wdt_wq, &wdt_work, 0);
}

/* a panic writes its log and waits 10 s, a shutdown may take its time: both only need to end */
static int n5_wdt_last(struct notifier_block *nb, unsigned long ev, void *d)
{
	if (nb->priority)	/* reboot: no more visits, one last limit */
		cancel_delayed_work_sync(&wdt_work);
	n5_wdt_set(31, 31);
	return NOTIFY_DONE;
}
static struct notifier_block wdt_panic_nb = { .notifier_call = n5_wdt_last };
static struct notifier_block wdt_reboot_nb = { .notifier_call = n5_wdt_last, .priority = -1 };

static int n5_wdt_pm(struct notifier_block *nb, unsigned long ev, void *d)
{
	if (ev == PM_SUSPEND_PREPARE) {
		cancel_delayed_work_sync(&wdt_work);
		writel(0, wdt + 0x8);
	} else if (ev == PM_POST_SUSPEND) {
		n5_wdt_start();
	}
	return NOTIFY_DONE;
}
static struct notifier_block wdt_pm_nb = { .notifier_call = n5_wdt_pm };

static int __init n5_wdt_init(void)
{
	struct device_node *np;

	if (!limit || !use_wdt)
		return 0;
	np = of_find_compatible_node(NULL, NULL, "qcom,kpss-wdt");
	if (!np)
		return -ENODEV;
	wdt = of_iomap(np, 0);
	bark = irq_of_parse_and_map(np, 0);
	of_node_put(np);
	if (!wdt || !bark || request_irq(bark, n5_wdt_bark, IRQF_NOBALANCING, "n5_wdt", NULL)) {
		pr_err("n5_safe: no watchdog\n");
		return -ENODEV;
	}
	wdt_wq = alloc_workqueue("n5_wdt", WQ_HIGHPRI | WQ_MEM_RECLAIM | WQ_PERCPU, 1);
	if (!wdt_wq)
		return -ENOMEM;
	register_pm_notifier(&wdt_pm_nb);
	atomic_notifier_chain_register(&panic_notifier_list, &wdt_panic_nb);
	register_reboot_notifier(&wdt_reboot_nb);
	n5_wdt_start();
	pr_info("n5_safe: watchdog on, bark irq %d\n", bark);
	return 0;
}
late_initcall(n5_wdt_init);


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
