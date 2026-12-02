/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:28:05 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/02 11:27:03 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	destroy_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->n_dongles_init)
	{
		heap_destroy(&sim->dongles[i].queue);
		pthread_mutex_destroy(&sim->dongles[i].mtx);
		i++;
	}
	free(sim->dongles);
	sim->dongles = NULL;
	sim->n_dongles_init = 0;
}

static int	destroy_coders(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->n_coders_init)
	{
		pthread_mutex_destroy(&sim->coders[i].mtx);
		pthread_cond_destroy(&sim->coders[i].cond);
		i++;
	}
	free(sim->coders);
	sim->coders = NULL;
	sim->n_coders_init = 0;
}

void	sim_cleanup(t_sim *sim)
{
	destroy_dongles(sim);
	destroy_coders(sim);
	if (sim->log_init)
	{
		pthread_mutex_destroy(&sim->log_mtx);
		sim->log_init = 0;
	}
}
