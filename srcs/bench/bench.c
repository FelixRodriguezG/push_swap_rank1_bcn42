/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:19:16 by felix             #+#    #+#             */
/*   Updated: 2026/12/02 14:01:03 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static char	*get_strategy_name(t_strategy strategy)
{
	char	*strategy_name[5];

	if (strategy > NONE || strategy < SIMPLE)
		return ("Unknown");
	strategy_name[SIMPLE] = "Simple";
	strategy_name[MEDIUM] = "Medium";
	strategy_name[COMPLEX] = "Complex";
	strategy_name[ADAPTIVE] = "Adaptive";
	strategy_name[NONE] = "None";
	return (strategy_name[strategy]);
}

static char	*get_strategy_complexity(t_strategy strategy)
{
	char	*strategy_complexity[5];

	if (strategy > NONE || strategy < SIMPLE)
		return ("Unknown");
	strategy_complexity[SIMPLE] = "O(n^2)";
	strategy_complexity[MEDIUM] = "O(n sqrt(n))";
	strategy_complexity[COMPLEX] = "O(n log n)";
	strategy_complexity[ADAPTIVE] = "Variable";
	strategy_complexity[NONE] = "O(1)";
	return (strategy_complexity[strategy]);
}

static void	print_disorder(double disorder)
{
	int	scaled;
	int	integer;
	int	decimal;

	scaled = (int)(disorder * 10000 + 0.5);
	integer = scaled / 100;
	decimal = scaled % 100;
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(integer, 2);
	ft_putchar_fd('.', 2);
	if (decimal < 10)
		ft_putchar_fd('0', 2);
	ft_putnbr_fd(decimal, 2);
	ft_putendl_fd("%", 2);
}

static void	print_strategy(t_strategy requested, t_strategy executed)
{
	ft_putstr_fd("[bench] strategy: ", 2);
	ft_putstr_fd(get_strategy_name(requested), 2);
	if (requested == ADAPTIVE)
	{
		ft_putchar_fd('(', 2);
		ft_putstr_fd(get_strategy_name(executed), 2);
		ft_putchar_fd(')', 2);
	}
	ft_putstr_fd(" / ", 2);
	ft_putendl_fd(get_strategy_complexity(executed), 2);
}

void	print_bench(const t_options *opt)
{
	const t_bench	*stats;
	
	if (!opt)
		return ;
	stats = &opt->bench;
	if (!stats->enabled)
		return ;
	print_disorder(stats->disorder);
	print_strategy(opt->strategy, stats->executed_strategy);
	print_operations(stats);
}