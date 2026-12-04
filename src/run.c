/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 13:41:44 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/04 14:03:38 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	start_coders(t_sim *sim)
{
	t_coder	*c;
	int		i;

	i = 0;
	while (i < sim->params.n_coders)
	{
		c = &sim->coders[i];
		if (pthread_create(&c->thread, NULL, coder_routine, c) != 0)
			return (-1);
		sim->n_coders_started++;
		i++;
	}
	return (0);
}

static void	join_coders(t_sim *sim)
{
	t_coder	*c;
	int		i;

	i = 0;
	while (i < sim->n_coders_started)
	{
		c = &sim->coders[i];
		pthread_join(&c->thread, NULL);
		i++;
	}
}

static int	all_done(t_sim *sim)
{
	t_coder	*c;
	int		i;
	int		count;

	i = 0;
	while (i < sim->params.n_coders)
	{
		c = &sim->coders[i];
		pthread_mutex_lock(&c->mtx);
		count = c->compile_count;
		pthread_mutex_lock(&c->mtx);
		if (count < sim->params.n_compiles_required)
			return (0);
		i++;
	}
	return (1);
}

static void	wait_until_done(t_sim *sim)
{
	while (!is_stopped(sim))
	{
		if (all_done(sim))
		{
			set_stop(sim);
			return ;
		}
		usleep(SLICE_US);
	}
}

int	run_simulation(t_sim *sim)
{
	if (start_coders(sim) != 0)
	{
		set_stop(sim);
		join_coders(sim);
		return (-1);
	}
	open_gate(sim);
	wait_until_done(sim);
	join_coders(sim);
	return (0);
}
