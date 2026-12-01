/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_wait.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 21:41:05 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/01 21:50:31 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long long	take_snapshot(t_coder *c)
{
	long long	snap;

	pthread_mutex_lock(&c->mtx);
	snap = c->wake_seq;
	pthread_mutex_unlock(&c->mtx);
	return (snap);
}

void	wait_wake(t_coder *c, long long snap, long long limit)
{
	struct timespec	ts;

	ts.tv_sec = limit / 1000000;
	ts.tv_nsec = (limit % 1000000) * 1000;
	pthread_mutex_lock(&c->mtx);
	while (c->wake_seq == snap && now_us() < limit)
		pthread_cond_timedwait(&c->cond, &c->mtx, &ts);
	pthread_mutex_unlock(&c->mtx);
}

void	wake_neighbour(t_sim *sim, int id)
{
	t_coder	*c;

	c = &sim->coders[id];
	pthread_mutex_lock(&c->mtx);
	c->wake_seq++;
	pthread_cond_signal(&c->cond);
	pthread_mutex_unlock(&c->mtx);
}
