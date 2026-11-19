/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_options.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imelkonj <imelkonj@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 21:28:57 by imelkonj          #+#    #+#             */
/*   Updated: 2026/11/19 16:59:20 by imelkonj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_strategy	get_strategy(char *arg, int *found)
{
	int					i;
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
		if (ft_strncmp(arg, strategies[i].flag, ft_strlen(arg)) == 0)
		{
			*found = 1;
			return (strategies[i].strategy);
		}
		i++;
	}
	return (ADAPTIVE);
}

static void	handle_selected(t_options *opt, char **argv, int *found)
{
	opt->strategy = get_strategy(argv[opt->start], found);
	if (*found)
	{
		opt->strategy_selected = 1;
		opt->start++;
	}
	else
	{
		ft_putstr_fd("Warning> Unkown option; ", 2);
		ft_putendl_fd(argv[opt->start], 2);
		ft_putendl_fd("Usiing default strategy: ADAPTIVE", 2);
	}
}

t_options	parse_options(int argc, char **argv)
{
	t_options	opt;
	int	found;

	opt.bench = 0;
	opt.strategy = ADAPTIVE;
	opt.start = 1;
	if (opt.start < argc && ft_strncmp(argv[opt.start],
			"--bench", ft_strlen("--bench")) == 0)
	{
		opt.bench = 1;
		opt.start++;
	}
	if (opt.start < argc)
	{
		handle_selected(&opt, argv, &found);
	}
	return (opt);
}
