#include "codexion.h"
#include <stdlib.h>

typedef struct s_arg
{
	t_sim	*sim;
	int		id;
	int		lines;
}			t_arg;

static void	*worker(void *p)
{
	t_arg	*a;
	int		i;

	a = p;
	i = 0;
	while (i < a->lines)
	{
		log_event(a->sim, a->id, "is compiling");
		i++;
	}
	return (NULL);
}

static void	*stopper(void *p)
{
	t_sim	*sim;

	sim = p;
	usleep(5000);
	pthread_mutex_lock(&sim->log_mtx);
	sim->stop = 1;
	printf("STOPPED\n");
	pthread_mutex_unlock(&sim->log_mtx);
	return (NULL);
}

int	main(int argc, char **argv)
{
	t_sim sim;
	t_arg *args;
	pthread_t *th;
	pthread_t stop_th;
	int n;

	if (argc < 3)
		return (1);
	n = atoi(argv[1]);
	memset(&sim, 0, sizeof(sim));
	pthread_mutex_init(&sim.log_mtx, NULL);
	sim.start_time = now_us();
	args = malloc(sizeof(t_arg) * n);
	th = malloc(sizeof(pthread_t) * n);
	for (int i = 0; i < n; i++)
	{
		args[i] = (t_arg){&sim, i + 1, atoi(argv[2])};
		pthread_create(&th[i], NULL, worker, &args[i]);
	}
	if (argc > 3)
		pthread_create(&stop_th, NULL, stopper, &sim);
	for (int i = 0; i < n; i++)
		pthread_join(th[i], NULL);
	if (argc > 3)
		pthread_join(stop_th, NULL);
	pthread_mutex_destroy(&sim.log_mtx);
	free(args);
	free(th);
	return (0);
}
