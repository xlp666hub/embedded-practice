#include <stdint.h>
#include <assert.h>
#include <stddef.h>
#include <stdio.h>

int16_t frame[6];
int16_t imu_buf[4][6];

int (*mode_ops[3])(uint8_t id, int16_t *out);

int ops_1(uint8_t id, int16_t *out)
{
	assert(id == 1 && *out == 10);
	return 1;
}

int ops_2(uint8_t id, int16_t *out)
{	
	assert(id == 2 && *out == 20);
	return 2;
}

int ops_3(uint8_t id, int16_t *out)
{
	assert(id == 3 && *out == 30);
	return 3;
}

size_t func(int16_t *arr)
{
	return (sizeof(arr));
}

int func2(int16_t (*arr)[6])
{
	assert((uintptr_t)(arr + 1) - (uintptr_t)arr == 12);
	assert(*(*(arr + 2) + 5) == 5);
	return 1;
}

int main()
{
	uint8_t id[3] = {1, 2, 3};
	int16_t p[3] = {10, 20, 30};
	int16_t *out[3] = {&p[0], &p[1], &p[2]};

	imu_buf[2][5] = 5;
	
	mode_ops[0] = ops_1;
	mode_ops[1] = ops_2;
	mode_ops[2] = ops_3;

	assert(sizeof(frame) == 12);
	assert(func(frame) == sizeof(int16_t *));
	assert((uintptr_t)(&frame + 1) - (uintptr_t)(&frame) == 12);
	assert(func2(imu_buf) == 1);

	for(int i=0;i<3;i++)
	{
		assert((mode_ops[i])(id[i], out[i]) == i + 1);
	}
	printf("SUCCESS!\n");
	return 0;
}

