/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_order.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananarivo  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 17:19:26 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/06 17:19:26 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

typedef struct s_job
{
	t_coder				*c;
	int					delay_ms;
	int					hold_ms;
}						t_job;

static pthread_mutex_t	g_mtx = PTHREAD_MUTEX_INITIALIZER;
static int				g_first = 0;

static void	*job_run(void *arg)
{
	t_job	*j;

	j = arg;
	usleep(j->delay_ms * 1000);
	if (dongle_acquire(j->c->sim, j->c) != 0)
		return (NULL);
	pthread_mutex_lock(&g_mtx);
	if (g_first == 0 && j->c->id != 1)
		g_first = j->c->id;
	pthread_mutex_unlock(&g_mtx);
	usleep(j->hold_ms * 1000);
	dongle_release(j->c->sim, j->c);
	return (NULL);
}

int	main(int argc, char **argv)
{
	t_sim		sim;
	t_job		jobs[3];
	pthread_t	th[3];
	int			i;

	if (argc != 4)
		return (printf("usage: fifo|edf ls2_ms ls3_ms\n"), 2);
	memset(&sim, 0, sizeof(sim));
	sim.params.n_coders = 3;
	sim.params.burnout_ms = 1000;
	sim.params.scheduler = strcmp(argv[1], "edf") == 0 ? SCH_EDF : SCH_FIFO;
	if (sim_init(&sim) != 0)
		return (2);
	sim.coders[1].last_compile_start = sim.start_time + atoi(argv[2]) * 1000LL;
	sim.coders[2].last_compile_start = sim.start_time + atoi(argv[3]) * 1000LL;
	jobs[0] = (t_job){&sim.coders[0], 0, 100};
	jobs[1] = (t_job){&sim.coders[2], 20, 20};
	jobs[2] = (t_job){&sim.coders[1], 40, 20};
	for (i = 0; i < 3; i++)
		pthread_create(&th[i], NULL, job_run, &jobs[i]);
	for (i = 0; i < 3; i++)
		pthread_join(th[i], NULL);
	printf("first=%d\n", g_first);
	sim_cleanup(&sim);
	return (0);
}
