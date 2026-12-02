#include <sys/time.h>

struct foo
{
  int bar;
  struct
  {
    int baz;
  } nest;
};

static struct foo foo;

__attribute__((noinline)) void sub(const char *file)
{
  struct timeval times[2];
  times[0].tv_sec = 1;
  times[0].tv_usec = 2;
  times[1].tv_sec = 3;
  times[1].tv_usec = 4;
  utimes (file, times);
  foo.bar -= 2; /* 40 */
}

int
main (int argc, char **argv)
{
  foo.bar = 41 + argc; /* 42 */
  foo.nest.baz = 43;
  /* Prevent GCC 14/15 from delaying or optimizing away the memory write */
  asm volatile ("" : : "m" (foo.bar));
  asm volatile ("" : : "m" (foo.nest.baz));
  sub(argv[0]);
  return 0;
}
