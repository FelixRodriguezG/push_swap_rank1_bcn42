/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_strategy.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:26:05 by felix             #+#    #+#             */
/*   Updated: 2026/12/04 16:10:27 by felixrod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	execute_strategy(t_stack **a, t_stack **b, t_options *opt)
{
	t_bench	*stats;

	stats = &opt->bench;
	stats->disorder = compute_disorder(*a);
	if (stats->disorder == 0.0)
	{
		stats->executed_strategy = NONE;
		return ;
	}
	stats->executed_strategy = opt->strategy;
	if (opt->strategy == SIMPLE)
		simple(a, b, stats);
	else if (opt->strategy == MEDIUM)
		medium(a, b, stats);
	else if (opt->strategy == COMPLEX)
		complex(a, b, stats);
	else
		stats->executed_strategy = adaptive(a, b, stats);
}
