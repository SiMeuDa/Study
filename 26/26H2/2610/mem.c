#include <string.h>
#include <stdio.h>

int main(void)
{
	int x = 10;

	printf("%d\n", x);
	memset_explicit(&x, 0, sizeof(x));


	printf("%d\n", x);

	return 0;
}
