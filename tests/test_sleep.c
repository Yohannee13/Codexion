#include "codexion.h"

static void	*stopper(void *p)
{
	t_sim	*sim;

	sim = p;
	usleep(20000);
	pthread_mutex_lock(&sim->log_mtx);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->log_mtx);
	return (NULL);
}

int	main(void)
{
	t_sim sim;
	pthread_t th;
	long long t0;
	int ret;

	memset(&sim, 0, sizeof(sim));
	pthread_mutex_init(&sim.log_mtx, NULL);
	t0 = now_us();
	ret = sleep_until(&sim, t0 + 100000);
	printf("sleep 100ms: elapsed=%lld us, returned=%d\n", now_us() - t0, ret);
	pthread_create(&th, NULL, stopper, &sim);
	t0 = now_us();
	ret = sleep_until(&sim, t0 + 1000000);
	printf("sleep 1s + stop at 20ms: elapsed=%lld us, returned=%d\n", now_us()
		- t0, ret);
	pthread_join(th, NULL);
	pthread_mutex_destroy(&sim.log_mtx);
	return (0);
}
