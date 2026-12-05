#include <sys/sdt.h>

struct node
{
  int x;
  struct node *next;
};

int
main (void)
{
  int m[3][5][8];
  int a5[5];
  int (*pa)[5] = &a5;
  struct node n = { 42, 0 };
  struct node *p = &n;
  struct { int y; } anon = { 9 };
  __typeof__(anon) *ap = &anon;

  m[0][0][0] = 7;
  a5[0] = 11;
  STAP_PROBE (test, tp);
  return (m[0][0][0] + p->x + a5[0] + pa[0][0] + anon.y + ap->y) == 89 ? 0 : 1;
}
