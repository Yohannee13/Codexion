/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:41:03 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/01 19:49:58 by yoandria         ###   ########.fr       */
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
