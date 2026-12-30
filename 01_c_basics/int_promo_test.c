#include <stdint.h>
#include <assert.h>
#include <stdio.h>
#include <stddef.h>

uint32_t t1 = 0xFFFFFFFCU, t2 = 3U;
int8_t s = -1;
uint8_t u = 0xFFU;

uint16_t a16 = 10, b16 = 20;
uint32_t a32 = 10, b32 = 20;

int safe_add_i32(int32_t a, int32_t b, int32_t *out)
{
	if(out == NULL) return -2;
	if(b > 0 && (INT32_MAX - b < a)) return -1;
	if(b < 0 && (INT32_MIN - b > a)) return -1;

	*out = a + b;
	return 0;
}

int main()
{
	int32_t out;

	assert((uint32_t)(t2 - t1) == 0x7U);
	assert((int32_t)s == -1);
	assert((uint32_t)u == 255);

	assert(a16 - b16 < 0);
	assert(a32 - b32 > 0);

	assert((safe_add_i32(100, 200, &out) == 0) && (out == 300));
	assert((safe_add_i32(INT32_MAX, 1, &out) == -1));
	assert((safe_add_i32(INT32_MIN, -1, &out) == -1));
	assert((safe_add_i32(INT32_MAX, -1, &out) == 0) && (out == INT32_MAX - 1));

	printf("s: -1 = 0x%x\n", (int32_t)s);
	printf("u: 0xFFU = 0x%8x\n", (uint32_t)u);
	printf("ALL PASSED!\n");
	return 0;
}
