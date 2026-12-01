#include <linux/smp.h>

static void no_op(void *arg)
{
	(void) arg;
}

void ____autoconf_func(void);
void ____autoconf_func(void)
{
	/* v6.13 "smp: Inline on_each_cpu_cond() and on_each_cpu()" made
	   on_each_cpu() return void instead of int. */
	_Static_assert(__builtin_types_compatible_p(__typeof__(on_each_cpu(no_op, NULL, 0)), void),
		       "on_each_cpu() returns void");
}
