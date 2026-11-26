/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_options.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imelkonj <imelkonj@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 21:28:57 by imelkonj          #+#    #+#             */
/*   Updated: 2026/11/25 16:35:07 by felixrod         ###   ########.fr       */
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

static char	*get_strategy_name(t_strategy strategy)
{
	char *strategy_name[4];
	strategy_name[0] = "Simple";
	strategy_name[1] = "Medium";
	strategy_name[2] = "Complex";
	strategy_name[3] = "Adaptive";
	return (strategy_name[strategy]);
}

static void	handle_error(void)
{
	ft_putstr_fd("Error\n", 2);
	exit(EXIT_FAILURE);
}

static void	handle_selected(t_options *opt, char **argv)
{
	int			found;
	t_strategy	strategy;

	if (ft_strncmp(argv[opt->start], "--bench", ft_strlen("--bench") + 1) == 0)
		opt->bench = 1;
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
		{
			ft_putstr_fd("Warning> Unkown option -> ", 2);
			ft_putendl_fd(argv[opt->start], 2);
		}
	}
	opt->start++;
}

t_options	parse_options(int argc, char **argv)
{
	t_options	opt;

	opt.bench = 0;
	opt.strategy_selected = 0;
	opt.strategy = ADAPTIVE;
	opt.start = 1;
	while (opt.start < argc && (ft_strncmp(argv[opt.start], "--", 2) == 0))
	{
		handle_selected(&opt, argv);
	}
	ft_putstr_fd("Selecting strategy option -> ", 2);
	ft_putendl_fd(get_strategy_name(opt.strategy), 2);
	return (opt);
}
