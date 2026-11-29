/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 17:51:15 by yoandria          #+#    #+#             */
/*   Updated: 2026/11/29 17:58:25 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	parse_int(const char *str, int *out)
{
	long long	value;
	int			i;

	if (!str || !str[0])
		return (-1);
	value = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		value = value * 10 + (str[i] - '0');
		if (value > INT_MAX)
			return (-1);
		i++;
	}
	*out = (int)value;
	return (0);
}
