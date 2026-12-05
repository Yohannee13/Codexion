/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:41:03 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/05 14:43:34 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static long long	edf_key(t_coder *c)
{
	long long	key;

	pthread_mutex_lock(&c->mtx);
	key = c->last_compile_start;
	pthread_mutex_unlock(&c->mtx);
	return (key + (long long)c->sim->params.burnout_ms * 1000);
}

static int	enqueue(t_sim *sim, t_coder *c)
{
	t_request	req;
	long long	edf;
	int			ret;

	edf = 0;
	if (sim->params.scheduler == SCH_EDF)
		edf = edf_key(c);
	req.key = edf;
	pair_lock(sim, c->first, c->second);
	if (sim->params.scheduler == SCH_FIFO)
		req.key = now_us();
	req.coder_id = c->id;
	ret = heap_push(&sim->dongles[c->first].queue, req);
	if (ret != 0)
		return (-1);
	if (c->first != c->second)
		ret = heap_push(&sim->dongles[c->second].queue, req);
	if (ret != 0)
		return (-1);
	pair_unlock(sim, c->first, c->second);
	return (0);
}

static void	take_both(t_sim *sim, t_coder *c)
{
	t_request	dummy;

	heap_pop(&sim->dongles[c->first].queue, &dummy);
	sim->dongles[c->first].held = 1;
	if (c->first != c->second)
	{
		heap_pop(&sim->dongles[c->second].queue, &dummy);
		sim->dongles[c->second].held = 1;
	}
}

int	dongle_acquire(t_sim *sim, t_coder *c)
{
	long long	snap;
	long long	limit;
	long long	now;

	if (enqueue(sim, c) != 0)
		return (-1);
	while (!is_stopped(sim))
	{
		snap = take_snapshot(c);
		pair_lock(sim, c->first, c->second);
		now = now_us();
		if (can_take(sim, c, now))
		{
			take_both(sim, c);
			pair_unlock(sim, c->first, c->second);
			return (0);
		}
		limit = wait_limit(sim, c, now);
		pair_unlock(sim, c->first, c->second);
		wait_wake(c, snap, limit);
	}
	return (1);
}

void	dongle_release(t_sim *sim, t_coder *c)
{
	long long	until;
	int			n;

	n = sim->params.n_coders;
	until = now_us() + (long long)sim->params.cooldown_ms * 1000;
	pair_lock(sim, c->first, c->second);
	sim->dongles[c->first].held = 0;
	sim->dongles[c->first].available_at = until;
	sim->dongles[c->second].held = 0;
	sim->dongles[c->second].available_at = until;
	pair_unlock(sim, c->first, c->second);
	if (n == 1)
		return ;
	wake_neighbour(sim, (c->id - 2 + n) % n);
	wake_neighbour(sim, c->id % n);
}
