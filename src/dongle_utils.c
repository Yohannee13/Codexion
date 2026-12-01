/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 21:07:16 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/01 21:35:34 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	pair_lock(t_sim *sim, int first, int second)
{
	pthread_mutex_lock(&sim->dongles[first].mtx);
	if (first != second)
		pthread_mutex_lock(&sim->dongles[second].mtx);
}

void	pair_unlock(t_sim *sim, int first, int second)
{
	if (first != second)
		pthread_mutex_unlock(&sim->dongles[second].mtx);
	pthread_mutex_unlock(&sim->dongles[first].mtx);
}

static int	is_front(t_dongle *d, int id)
{
	t_request	top;

	if (heap_peek(&d->queue, &top) != 0)
		return (0);
	return (top.coder_id == id);
}

int	can_take(t_sim *sim, t_coder *c, long long now)
{
	t_dongle *a;
	t_dongle *b;

	a = &sim->dongles[c->first];
	b = &sim->dongles[c->second];
	if (!is_front(a, c->id) || !is_front(b, c->id))
		return (0);
	if (a->held || b->held)
		return (0);
	return (now >= a->available_at && now >= b->available_at);
}

long long	wait_limit(t_sim *sim, t_coder *c, long long now)
{
	t_dongle	*a;
	t_dongle	*b;
	long long	ready;

	a = &sim->dongles[c->first];
	b = &sim->dongles[c->second];
	if (a->held || b->held)
		return (now + SLICE_US);
	if (!is_front(a, c->id) || !is_front(b, c->id))
		return (now + SLICE_US);
	ready = a->available_at;
	if (b->available_at > ready)
		ready = b->available_at;
	if (ready < now + SLICE_US)
		return (ready);
	return (now + SLICE_US);
}
