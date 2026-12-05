/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gate.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 13:29:00 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/05 12:23:21 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	wait_start(t_sim *sim)
{
	int	go;
	int	stop;

	while (1)
	{
		pthread_mutex_lock(&sim->log_mtx);
		go = sim->go;
		stop = sim->stop;
		pthread_mutex_unlock(&sim->log_mtx);
		if (stop)
			return (1);
		if (go)
			return (0);
		usleep(100);
	}
}

void	open_gate(t_sim *sim)
{
	long long	start;
	int			i;

	start = now_us();
	i = 0;
	while (i < sim->params.n_coders)
	{
		pthread_mutex_lock(&sim->coders[i].mtx);
		sim->coders[i].last_compile_start = start;
		pthread_mutex_unlock(&sim->coders[i].mtx);
		i++;
	}
	pthread_mutex_lock(&sim->log_mtx);
	sim->start_time = start;
	sim->go = 1;
	pthread_mutex_unlock(&sim->log_mtx);
}
