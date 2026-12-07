/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 00:29:33 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/07 14:19:57 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	fail_stop(t_coder *c, int status)
{
	if (status != -1)
		return ;
	print_error("could not push requests onto a coder's heap");
	set_stop(c->sim);
}

static void	solo_routine(t_coder *c)
{
	int	status;

	status = dongle_acquire(c->sim, c);
	if (status == 0)
		log_event(c->sim, c->id, "has taken a dongle");
	fail_stop(c, status);
	while (!is_stopped(c->sim))
		usleep(SLICE_US);
}

static int	start_delay(t_coder *c)
{
	t_params	*p;
	long long	origin;
	int			slot;
	int			stopped;

	p = &c->sim->params;
	slot = 2;
	if (c->id % 2 == 0)
		slot = 1;
	else if (c->id < p->n_coders)
		slot = 0;
	pthread_mutex_lock(&c->mtx);
	origin = c->last_compile_start;
	pthread_mutex_unlock(&c->mtx);
	origin += slot * (long long)p->compile_ms * 1000;
	stopped = sleep_until(c->sim, origin);
	return (stopped);
}

static void	coder_loop(t_coder *c)
{
	t_params	*p;
	int			status;

	p = &c->sim->params;
	if (start_delay(c))
		return ;
	status = dongle_acquire(c->sim, c);
	while (status == 0)
	{
		if (compile_phase(c))
			status = 1;
		else if (timed_phase(c, "is debugging", p->debug_ms))
			status = 1;
		else if (timed_phase(c, "is refactoring", p->refactor_ms))
			status = 1;
		else
			status = dongle_acquire(c->sim, c);
	}
	fail_stop(c, status);
}

void	*coder_routine(void *arg)
{
	t_coder	*c;

	c = (t_coder *)arg;
	if (wait_start(c->sim) != 0)
		return (NULL);
	if (c->sim->params.n_coders == 1)
		solo_routine(c);
	else
		coder_loop(c);
	return (NULL);
}
