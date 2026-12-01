/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:41:03 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/01 21:20:26 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	edf_key(t_coder *c)
{
	int	key;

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
	if (ret == 0 && c->first != c->second)
		ret = heap_push(&sim->dongles[c->second].queue, req);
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
		sim->dongles[c->second].held = = 1;
	}
}
