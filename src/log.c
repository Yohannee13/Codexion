/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:19:50 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/04 15:31:22 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	is_stopped(t_sim *sim)
{
	int	stopped;

	pthread_mutex_lock(&sim->log_mtx);
	stopped = sim->stop;
	pthread_mutex_unlock(&sim->log_mtx);
	return (stopped);
}

void	set_stop(t_sim *sim)
{
	pthread_mutex_lock(&sim->log_mtx);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->log_mtx);
}

void	log_event(t_sim *sim, int id, const char *msg)
{
	pthread_mutex_lock(&sim->log_mtx);
	if (sim->stop == 0)
		printf("%lld %d %s\n", elapsed_ms(sim->start_time), id, msg);
	pthread_mutex_unlock(&sim->log_mtx);
}

void	log_burnout(t_sim *sim, int id)
{
	pthread_mutex_lock(&sim->log_mtx);
	if (sim->stop == 0)
	{
		sim->stop = 1;
		printf("%lld %d burned out\n", elapsed_ms(sim->start_time), id);
	}
	pthread_mutex_unlock(&sim->log_mtx);
}
