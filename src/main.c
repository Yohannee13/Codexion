/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 10:00:00 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/02 11:30:37 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_sim	sim;

	memset((void *)&sim, 0, sizeof(t_sim));
	if (parse_args(argc, argv, &sim.params) != 0)
		return (1);
	if (sim_init(&sim) != 0)
	{
		print_error("initialization failed");
		return (1);
	}
	sim_cleanup(&sim);
	return (0);
}
