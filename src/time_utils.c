/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:24:53 by yoandria          #+#    #+#             */
/*   Updated: 2026/11/30 12:31:45 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long long	now_us(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((long long)tv.tv_sec * 1000000 + tv.tv_usec);
}

long long	elapsed_ms(long long start_us)
{
	long long	now;

	now = now_us();
	return ((now - start_us) / 1000);
}

int	sleep_until(t_sim *sim, long long target_us)
{
	long long	remaining;

	while (1)
	{
		if (is_stopped(sim))
			return (-1);
		remaining = target_us - now_us();
		if (remaining <= 0)
			return (0);
		if (remaining > SLICE_US)
			remaining = SLICE_US;
		usleep((useconds_t)remaining);
	}
}
