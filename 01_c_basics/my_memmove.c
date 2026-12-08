#include <stdint.h>
#include <stddef.h>

void *my_memmove(void *dst, const void *src, size_t n)
{
	if(dst == NULL || src == NULL) return NULL;
	if(dst == src || n == 0) return dst;

	unsigned char *d = (unsigned char *)dst;
	const unsigned char *s = (const unsigned char *)src;

	uintptr_t du = (uintptr_t)dst;
	uintptr_t su = (uintptr_t)src;

	//重叠且会引起错误的情况
	if(du > su && (du - su) < n)
	{
		for(size_t i = n; i>0; i--)
		{
			d[i-1] = s[i-1];
		}
		return dst;
	}

	for(size_t i=0; i<n; i++)
	{
		d[i] = s[i];
	}
	return dst;
}

