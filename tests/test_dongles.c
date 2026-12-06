/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_dongles.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananarivo  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 17:16:34 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/06 17:16:34 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

typedef struct s_check
{
	pthread_mutex_t	mtx;
	int				*owner;
	long long		*free_at;
	int				*counts;
	int				violations;
	int				cd_violations;
	int				rounds;
	int				compile_ms;
	int				cooldown_ms;
}					t_check;

static t_check		g_check;

static void	on_acquire(t_coder *c)
{
	long long	now;
	int			d[2];
	int			i;

	d[0] = c->first;
	d[1] = c->second;
	pthread_mutex_lock(&g_check.mtx);
	now = now_us();
	for (i = 0; i < 2; i++)
	{
		if (i == 1 && d[1] == d[0])
			break ;
		if (g_check.owner[d[i]] != 0)
			g_check.violations++;
		if (now < g_check.free_at[d[i]])
			g_check.cd_violations++;
		g_check.owner[d[i]] = c->id;
	}
	pthread_mutex_unlock(&g_check.mtx);
	pthread_mutex_lock(&c->mtx);
	c->last_compile_start = now;
	pthread_mutex_unlock(&c->mtx);
}

static void	on_release(t_coder *c)
{
	long long	t;

	pthread_mutex_lock(&g_check.mtx);
	t = now_us() + (long long)g_check.cooldown_ms * 1000;
	g_check.owner[c->first] = 0;
	g_check.owner[c->second] = 0;
	g_check.free_at[c->first] = t;
	g_check.free_at[c->second] = t;
	pthread_mutex_unlock(&g_check.mtx);
}

static void	*routine(void *arg)
{
	t_coder	*c;
	int		k;

	c = arg;
	k = 0;
	while (k < g_check.rounds)
	{
		if (dongle_acquire(c->sim, c) != 0)
			break ;
		on_acquire(c);
		usleep(g_check.compile_ms * 1000);
		on_release(c);
		dongle_release(c->sim, c);
		g_check.counts[c->id - 1]++;
		k++;
	}
	return (NULL);
}

int	main(int argc, char **argv)
{
	t_sim		sim;
	pthread_t	*th;
	int			n;
	int			i;
	int			bad;

	if (argc != 6)
		return (printf("usage: n fifo|edf rounds compile_ms cooldown_ms\n"), 2);
	memset(&sim, 0, sizeof(sim));
	n = atoi(argv[1]);
	sim.params.n_coders = n;
	sim.params.burnout_ms = 100000;
	sim.params.cooldown_ms = atoi(argv[5]);
	sim.params.scheduler = strcmp(argv[2], "edf") == 0 ? SCH_EDF : SCH_FIFO;
	g_check.rounds = atoi(argv[3]);
	g_check.compile_ms = atoi(argv[4]);
	g_check.cooldown_ms = sim.params.cooldown_ms;
	if (sim_init(&sim) != 0)
		return (2);
	pthread_mutex_init(&g_check.mtx, NULL);
	g_check.owner = calloc(n, sizeof(int));
	g_check.free_at = calloc(n, sizeof(long long));
	g_check.counts = calloc(n, sizeof(int));
	th = malloc(sizeof(pthread_t) * n);
	for (i = 0; i < n; i++)
		pthread_create(&th[i], NULL, routine, &sim.coders[i]);
	for (i = 0; i < n; i++)
		pthread_join(th[i], NULL);
	printf("n=%d sched=%s rounds=%d compile=%dms cooldown=%dms\n", n, argv[2],
		g_check.rounds, g_check.compile_ms, g_check.cooldown_ms);
	bad = g_check.violations || g_check.cd_violations;
	printf("counts:");
	for (i = 0; i < n && i < 10; i++)
		printf(" %d", g_check.counts[i]);
	for (i = 0; i < n; i++)
		bad |= (g_check.counts[i] != g_check.rounds);
	printf("%s\n", n > 10 ? " ... (first 10 shown)" : "");
	printf("mutual-exclusion violations: %d\n", g_check.violations);
	printf("cooldown violations: %d\n", g_check.cd_violations);
	pthread_mutex_destroy(&g_check.mtx);
	free(g_check.owner);
	free(g_check.free_at);
	free(g_check.counts);
	free(th);
	sim_cleanup(&sim);
	return (bad != 0);
}
