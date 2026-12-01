#include <linux/cpufreq.h>
void ____autoconf_func(struct cpufreq_freqs *f);
void ____autoconf_func(struct cpufreq_freqs *f)
{
	(void) f->policy;
}
