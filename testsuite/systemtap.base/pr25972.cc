#include <stdio.h>

static inline void foo()
{
	printf("nothing much here\n");
	return;
}

int main(int argc, char *argv[])
{
	foo();
	return 0;
}
