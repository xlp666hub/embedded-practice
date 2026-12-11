#include <stddef.h>
#include <stdio.h>
#include <assert.h>
#include <stdint.h>

/* (((type *)0)->member)正常是会被编译器安排成实际访问内存的操作的，但是前面加上&就不一样了，编译器能直接计算出当前的地址，最后再用size_t强转为字节 */
#define MY_OFFSETOF(type, member) ((size_t)&(((type *)0)->member))

/* __mptr用于校验传入ptr的类型是否合法，强转为char *是为了让指针运算时能按照单字节走 */
#define MY_CONTAINER_OF(ptr, type, member) ({ \
		const typeof(((type *)0)->member) *__mptr = (ptr);  \
		(type *)((char *)__mptr - MY_OFFSETOF(type, member)); \
})

struct gimbal_dev{
	uint8_t id;
	uint16_t cdev;
	uint16_t angle;
};

int main()
{
	struct gimbal_dev dev = {0};

	assert(&dev == MY_CONTAINER_OF(&dev.cdev, struct gimbal_dev, cdev));

	printf("container_of success");

	return 0;
}

