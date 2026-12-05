/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:01:06 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/05 12:17:23 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	init_one_dongle(t_dongle *d)
{
	if (pthread_mutex_init(&d->mtx, NULL) != 0)
		return (-1);
	if (heap_init(&d->queue, 2) != 0)
	{
		pthread_mutex_destroy(&d->mtx);
		return (-1);
	}
	d->held = 0;
	d->available_at = 0;
	return (0);
}

static int	init_dongles(t_sim *sim)
{
	int i;

	sim->dongles = (t_dongle *)malloc(sizeof(t_dongle) * sim->params.n_coders);
	if (!sim->dongles)
		return (-1);
	i = 0;
	while (i < sim->params.n_coders)
	{
		if (init_one_dongle(&sim->dongles[i]) != 0)
			return (-1);
		sim->n_dongles_init++;
		i++;
	}
	return (0);
}

static int	init_one_coder(t_sim *sim, int i)
{
	t_coder *c;

	c = &sim->coders[i];
	c->id = i + 1;
	c->left = i;
	c->right = (i + 1) % sim->params.n_coders;
	c->first = c->left;
	if (c->right < c->left)
		c->first = c->right;
	c->second = c->left + c->right - c->first;
	c->last_compile_start = 0;
	c->compile_count = 0;
	c->wake_seq = 0;
	c->sim = sim;
	if (pthread_mutex_init(&c->mtx, NULL) != 0)
		return (-1);
	if (pthread_cond_init(&c->cond, NULL) != 0)
	{
		pthread_mutex_destroy(&c->mtx);
		return (-1);
	}
	return (0);
}

static int	init_coders(t_sim *sim)
{
	int	i;

	sim->coders = (t_coder *)malloc(sizeof(t_coder) * sim->params.n_coders);
	if (!sim->coders)
		return (-1);
	i = 0;
	while (i < sim->params.n_coders)
	{
		if (init_one_coder(sim, i) != 0)
			return (-1);
		sim->n_coders_init++;
		i++;
	}
	return (0);
}

int	sim_init(t_sim *sim)
{
	sim->stop = 0;
	sim->go = 0;
	sim->coders = NULL;
	sim->dongles = NULL;
	sim->log_init = 0;
	sim->n_coders_init = 0;
	sim->n_coders_started = 0;
	sim->n_dongles_init = 0;
	if (pthread_mutex_init(&sim->log_mtx, NULL) != 0)
		return (-1);
	sim->log_init = 1;
	sim->start_time = now_us();
	if (init_dongles(sim) != 0 || init_coders(sim) != 0)
	{
		sim_cleanup(sim);
		return (-1);
	}
	return (0);
}
