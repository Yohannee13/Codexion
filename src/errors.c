/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 10:00:00 by yoandria          #+#    #+#             */
/*   Updated: 2026/11/29 22:48:02 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	print_error(const char *msg)
{
	fprintf(stderr, "Error: %s\n", msg);
	return (-1);
}

int	print_usage(void)
{
	fprintf(stderr, "Error: expected exactly 8 arguments\n");
	fprintf(stderr, "Usage: ./codexion number_of_coders time_to_burnout\n");
	fprintf(stderr, "       time_to_compile time_to_debug time_to_refactor\n");
	fprintf(stderr, "       number_of_compiles_required dongle_cooldown\n");
	fprintf(stderr, "       scheduler (fifo|edf)\n");
	return (-1);
}
