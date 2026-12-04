/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 15:25:06 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/04 15:57:41 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	scan_one(t_sim *sim, int i, t_scan *s)
{
	t_coder		*c;
	long long	now;
	long long	last;
	int			count;

	c = &sim->coders[i];
	now = now_us();
	pthread_mutex_lock(&c->mtx);
	last = c->last_compile_start;
	count = c->compile_count;
	pthread_mutex_unlock(&c->mtx);
	if (count < sim->params.n_compiles_required)
		s->all_done = 0;
	if (now - last < (long long)sim->params.burnout_ms * 1000)
		return ;
	if (s->late < 0 || last < s->late_last)
	{
		s->late = i;
		s->late_last = last;
	}
}

static void	scan_all(t_sim *sim, t_scan *s)
{
	int	i;

	s->all_done = 1;
	s->late = -1;
	s->late_last = 0;
	i = 0;
	while (i < sim->params.n_coders)
	{
		scan_one(sim, i, s);
		i++;
	}
}

static void	wake_all(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->params.n_coders)
	{
		wake_neighbour(sim, i);
		i++;
	}
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;
	t_scan	s;

	sim = (t_sim *)arg;
	if (wait_start(sim) != 0)
		return (NULL);
	while (!is_stopped(sim))
	{
		scan_all(sim, &s);
		if (s.all_done)
		{
			set_stop(sim);
			wake_all(sim);
			return (NULL);
		}
		if (s.late >= 0)
		{
			log_burnout(sim, s.late + 1);
			wake_all(sim);
			return (NULL);
		}
		usleep(SLICE_US);
	}
	return (NULL);
}
