/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_options.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 21:28:57 by imelkonj          #+#    #+#             */
/*   Updated: 2026/12/01 23:33:22 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_strategy	get_strategy(char *arg, int *found)
{
	int				i;
	t_strategy_map	strategies[4];

	strategies[0].flag = "--simple";
	strategies[0].strategy = SIMPLE;
	strategies[1].flag = "--medium";
	strategies[1].strategy = MEDIUM;
	strategies[2].flag = "--complex";
	strategies[2].strategy = COMPLEX;
	strategies[3].flag = "--adaptive";
	strategies[3].strategy = ADAPTIVE;
	i = 0;
	*found = 0;
	while (i < 4)
	{
		if (ft_strncmp(arg, strategies[i].flag,
				ft_strlen(strategies[i].flag) + 1) == 0)
		{
			*found = 1;
			return (strategies[i].strategy);
		}
		i++;
	}
	return (ADAPTIVE);
}

static void	handle_selected(t_options *opt, char **argv)
{
	int			found;
	t_strategy	strategy;

	if (ft_strncmp(argv[opt->start], "--bench", ft_strlen("--bench") + 1) == 0)
		opt->bench.enabled = 1;
	else
	{
		strategy = get_strategy(argv[opt->start], &found);
		if (found)
		{
			if (opt->strategy_selected)
				handle_error();
			opt->strategy = strategy;
			opt->strategy_selected = 1;
		}
		else
			handle_error();
	}
	opt->start++;
}

t_options	parse_options(int argc, char **argv)
{
	t_options	opt;

	opt.start = 1;
	opt.strategy_selected = 0;
	opt.strategy = ADAPTIVE;
	ft_bzero(&opt.bench, sizeof(t_bench));
	opt.bench.executed_strategy = NONE;
	while (opt.start < argc && (ft_strncmp(argv[opt.start], "--", 2) == 0))
	{
		handle_selected(&opt, argv);
	}
	if (argc == opt.start)
		handle_error();
	return (opt);
}
