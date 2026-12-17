struct S {
  short a;
  short b;
  int c;
  int d;
};

struct S mk (void)
{
  struct S s;
  s.a = -3;
  s.b = -7;
  s.c = -123456;
  s.d = -987654;
  return s;
}

int main (void)
{
  struct S s = mk ();
  return !(s.a == -3 && s.b == -7 && s.c == -123456 && s.d == -987654);
}
