/*
 * hello.c - Kernel module that prints "Hello world" on a hrtimer.
 */

#include <linux/module.h>
#include <linux/printk.h>
#include <linux/hrtimer.h>
#include <linux/timekeeping.h>

#define INTERVAL_MS 10

static struct hrtimer my_hrtimer;
static ktime_t last_mono;

static enum hrtimer_restart timer_callback(struct hrtimer *timer)
{
    ktime_t now_mono = ktime_get();
    s64 delta_us = ktime_to_us(ktime_sub(now_mono, last_mono));
    last_mono = now_mono;

    struct timespec64 ts;
    ktime_get_real_ts64(&ts);
    pr_info("Hello world - %lld.%09ld (delta: %lld us)\n",
            (long long)ts.tv_sec, ts.tv_nsec, delta_us);

    hrtimer_forward_now(timer, ms_to_ktime(INTERVAL_MS));
    return HRTIMER_RESTART;
}

int init_module(void)
{
    last_mono = ktime_get();
    hrtimer_init(&my_hrtimer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
    my_hrtimer.function = timer_callback;
    hrtimer_start(&my_hrtimer, ms_to_ktime(INTERVAL_MS), HRTIMER_MODE_REL);
    pr_info("Hello timer module loaded.\n");
    return 0;
}

void cleanup_module(void)
{
    hrtimer_cancel(&my_hrtimer);
    pr_info("Hello timer module unloaded.\n");
}

MODULE_LICENSE("GPL");
