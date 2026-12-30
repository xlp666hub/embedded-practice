#include <stdio.h>
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

int my_atoi(const char *s)
{
	if(s == NULL) return 0;

	int64_t value = 0;
	uint8_t flag = 0; //默认为正

	while(*s == ' ' || *s == '\t') s++;

	if(*s == '-' || *s == '+')
	{
		if(*s == '-') flag = 1;
		s++;
	}

	while(*s >= '0' && *s <= '9')
	{
		value = value * 10 + (*s - '0');

		if(flag == 0)
		{
			if(value > INT_MAX) return INT_MAX;
		}
		else
		{
			if(value > ((int64_t)INT_MAX + 1)) return INT_MIN; 
		}
		s++;
	}
	return (flag == 0) ? (int)value : (int)(-value);
}

int main()
{
	assert(my_atoi(NULL) == 0);
	assert(my_atoi("   -42abc") == -42);
	assert(my_atoi("+12345") == 12345);
	assert(my_atoi("2147483647") == INT_MAX);
	assert(my_atoi("99999999999") == INT_MAX);
	assert(my_atoi("-2147483648") == INT_MIN);
	assert(my_atoi("-99999999999") == INT_MIN);

	printf("ALL PASSED!\n");
	return 0;
}
