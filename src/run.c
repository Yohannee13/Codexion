/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 13:41:44 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/04 16:08:28 by yoandria         ###   ########.fr       */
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
		pthread_join(c->thread, NULL);
		i++;
	}
}

static void	abort_start(t_sim *sim)
{
	set_stop(sim);
	join_coders(sim);
}

int	run_simulation(t_sim *sim)
{
	if (start_coders(sim) != 0)
	{
		abort_start(sim);
		return (-1);
	}
	if (pthread_create(&sim->monitor, NULL, monitor_routine, sim) != 0)
	{
		abort_start(sim);
		return (-1);
	}
	open_gate(sim);
	pthread_join(sim->monitor, NULL);
	join_coders(sim);
	return (0);
}
