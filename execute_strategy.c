/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_strategy.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:26:05 by felix             #+#    #+#             */
/*   Updated: 2026/11/30 20:40:52 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	execute_strategy(t_stack **a, t_stack **b,
							t_strategy strategy, double disorder)
{
	(void)disorder;
	if (strategy == SIMPLE)
		simple(a, b);
	else if (strategy == MEDIUM)
	{
		ft_putendl_fd("Executing MEDIUM", 2);
		medium(a, b);
	}
}