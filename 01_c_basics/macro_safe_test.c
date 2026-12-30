#include <stdio.h>
#include <assert.h>

#define MIN_SAFE(a, b)  ({   \
	typeof(a) __a = (a);   \
	typeof(b) __b = (b);   \
	(void)(&__a == &__b);	\
	__a < __b ? __a : __b;  \
})

int main()
{
	int x = 3, y = 5;

	assert(MIN_SAFE(x++, y++) == 3);
	assert(x == 4 && y == 6);

	printf("ALL PASSED!\n");
	return 0;
}
