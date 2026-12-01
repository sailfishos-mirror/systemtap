#include <linux/timekeeping.h>
void ____autoconf_func(struct timespec64 *ts);
void ____autoconf_func(struct timespec64 *ts)
{
	ktime_get_real_ts64(ts);
}
