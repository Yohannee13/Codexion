/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 13:41:44 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/04 13:46:01 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	start_coders(t_sim *sim)
{
	t_coder	*c;
	int		i;

	i = 0;
	while (i < sim->params.n_coders)
	{
		c = &sim->coders[i];
		if (pthread_create(&c->thread, NULL, coder_routine, c) != 0)
			return (-1);
		sim->n_coders_started++;
		i++;
	}
	return (0);
}

static void	join_coders(t_sim *sim)
{
	t_coder	*c;
	int		i;

	i = 0;
	while (i < sim->n_coders_started)
	{
		c = &sim->coders[i];
		pthread_join(&c->thread, NULL);
		i++;
	}
}
