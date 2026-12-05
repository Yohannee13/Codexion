/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 10:00:00 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/05 12:16:17 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_sim	sim;
	int		ret;

	memset((void *)&sim, 0, sizeof(t_sim));
	if (parse_args(argc, argv, &sim.params) != 0)
		return (1);
	if (sim_init(&sim) != 0)
	{
		print_error("initialization failed");
		return (1);
	}
	ret = run_simulation(&sim);
	sim_cleanup(&sim);
	if (ret != 0)
	{
		print_error("could not create threads");
		return (1);
	}
	return (0);
}
