#include <stdint.h>
#include <stdio.h>
#include <assert.h>

void set_tim_prescale(volatile uint32_t *reg, uint32_t prescale)
{
	uint32_t tmp = *reg;
	tmp = ((tmp & ~(uint32_t)(0x7U << 8)) | ((prescale & 0x7U) << 8));
	*reg = tmp;
}

int is_little_endian(void)
{
	uint32_t x = 0x12345678U;
	uint8_t c = *(uint8_t *)&x;
	if(c == 0x78)
		return 1;
	return 0;
}

void pack_u32_be(uint8_t out[4], uint32_t val)
{
	for(uint8_t i=0;i<4;i++)
	{
		out[i] = (uint8_t)(val >> (24 - 8 * i));
	}
}

int main()
{
	volatile uint32_t reg = 0xFFFF07FFU;
	set_tim_prescale(&reg, 5);
	assert(reg == 0xFFFF05FFU);

	set_tim_prescale(&reg, 0xFFU);
	assert(reg == 0xFFFF07FFU);

	assert(is_little_endian() == 1);

	uint8_t buf[4];
	pack_u32_be(buf, 0x12345678U);
	assert(buf[0] == 0x12 && buf[1] == 0x34 && buf[2] == 0x56 && buf[3] == 0x78);

	printf("ALL PASSED!\n");
	return 0;
}
