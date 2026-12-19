#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <pthread.h>

volatile int g_vol_cnt = 0;
int g_safe_cnt = 0;

void *woker(void *arg)
{
	pthread_mutex_t *lock = (pthread_mutex_t *)arg;

	for(uint32_t i=0; i<1000000; i++)
	{
		g_vol_cnt++;

		pthread_mutex_lock(lock);

		g_safe_cnt++;

		pthread_mutex_unlock(lock);

	}
	return NULL;
}

int main()
{
	pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

	pthread_t t1, t2;
	pthread_create(&t1, NULL, woker, &lock);
	pthread_create(&t2, NULL, woker, &lock);

	pthread_join(t1, NULL);
	pthread_join(t2, NULL);

	printf("g_vol_cnt = %d  g_safe_cnt = %d\n", g_vol_cnt, g_safe_cnt);

	return 0;
}
