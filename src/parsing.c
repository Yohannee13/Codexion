/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 17:51:15 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/06 12:00:28 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	parse_int(const char *str, int *out)
{
	long long	value;
	int			i;

	if (!str || str[0] == '\0')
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

static int	parse_numbers(char **argv, t_params *p, int *has_error)
{
	if (parse_int(argv[1], &p->n_coders) != 0)
		*has_error = 1;
	if (parse_int(argv[2], &p->burnout_ms) != 0)
		*has_error = 1;
	if (parse_int(argv[3], &p->compile_ms) != 0)
		*has_error = 1;
	if (parse_int(argv[4], &p->debug_ms) != 0)
		*has_error = 1;
	if (parse_int(argv[5], &p->refactor_ms) != 0)
		*has_error = 1;
	if (parse_int(argv[6], &p->n_compiles_required) != 0)
		*has_error = 1;
	if (parse_int(argv[7], &p->cooldown_ms) != 0)
		*has_error = 1;
	if (*has_error)
		return (-1);
	return (0);
}

static int	parse_scheduler(const char *str, t_sched *out, int *has_error)
{
	if (!str)
		return (-1);
	if (strcmp(str, "fifo") == 0)
	{
		*out = SCH_FIFO;
		return (0);
	}
	if (strcmp(str, "edf") == 0)
	{
		*out = SCH_EDF;
		return (0);
	}
	*has_error = 1;
	return (-1);
}

static int	check_ranges(const t_params *p, int *has_error)
{
	if (p->n_coders < 1 || p->burnout_ms < 1 || p->n_compiles_required < 1)
	{
		*has_error = 1;
		return (-1);
	}
	return (0);
}

int	parse_args(int argc, char **argv, t_params *params)
{
	int	has_error;

	if (argc != 9)
	{
		print_usage();
		return (-1);
	}
	memset(params, 0, sizeof(t_params));
	has_error = 0;
	if (parse_numbers(argv, params, &has_error) != 0)
		print_error("invalid number (digits only, fits in int)");
	if (check_ranges(params, &has_error) != 0)
		print_error("coders, burnout and compiles must be >= 1");
	if (parse_scheduler(argv[8], &params->scheduler, &has_error) != 0)
		print_error("scheduler must be exactly fifo or edf");
	if (has_error)
		return (-1);
	return (0);
}
