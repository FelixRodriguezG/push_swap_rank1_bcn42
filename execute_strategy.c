/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_strategy.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:26:05 by felix             #+#    #+#             */
/*   Updated: 2026/11/29 22:39:03 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	execute_strategy(t_stack **a, t_stack **b,
							t_strategy strategy, double disorder)
{
	(void)disorder;
	if (strategy == SIMPLE)
		simple(a, b);
}