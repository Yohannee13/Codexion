/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 00:29:33 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/04 16:04:58 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static long long	begin_compile(t_coder *c)
{
	long long	start;
	long long	limit;

	limit = (long long)c->sim->params.burnout_ms * 1000;
	pthread_mutex_lock(&c->mtx);
	start = now_us();
	if (start - c->last_compile_start >= limit)
	{
		pthread_mutex_unlock(&c->mtx);
		return (-1);
	}
	c->last_compile_start = start;
	pthread_mutex_unlock(&c->mtx);
	log_event(c->sim, c->id, "has taken a dongle");
	log_event(c->sim, c->id, "has taken a dongle");
	log_event(c->sim, c->id, "is compiling");
	return (start);
}

static int	compile_phase(t_coder *c)
{
	long long	start;
	long long	end;
	int			stopped;

	start = begin_compile(c);
	if (start < 0)
	{
		dongle_release(c->sim, c);
		return (1);
	}
	end = start + (long long)c->sim->params.compile_ms * 1000;
	stopped = sleep_until(c->sim, end);
	if (!stopped)
	{
		pthread_mutex_lock(&c->mtx);
		c->compile_count++;
		pthread_mutex_unlock(&c->mtx);
	}
	dongle_release(c->sim, c);
	return (stopped);
}

static int	timed_phase(t_coder *c, const char *msg, int ms)
{
	int	stopped;

	log_event(c->sim, c->id, msg);
	stopped = sleep_until(c->sim, now_us() + (long long)ms * 1000);
	return (stopped);
}

static void	*solo_routine(t_coder *c)
{
	if (dongle_acquire(c->sim, c) == 0)
		log_event(c->sim, c->id, "has taken a dongle");
	while (!is_stopped(c->sim))
		usleep(SLICE_US);
	return (NULL);
}

void	*coder_routine(void *arg)
{
	t_coder	*c;
	void	*ret;

	c = (t_coder *)arg;
	if (wait_start(c->sim) != 0)
		return (NULL);
	if (c->sim->params.n_coders == 1)
	{
		ret = solo_routine(c);
		return (ret);
	}
	while (dongle_acquire(c->sim, c) == 0)
	{
		if (compile_phase(c))
			break ;
		if (timed_phase(c, "is debugging", c->sim->params.debug_ms))
			break ;
		if (timed_phase(c, "is refactoring", c->sim->params.refactor_ms))
			break ;
	}
	return (NULL);
}
