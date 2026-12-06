/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:50:09 by felix             #+#    #+#             */
/*   Updated: 2026/12/06 20:27:31 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	simple(t_stack **a, t_stack **b, t_bench *stats)
{
	t_stack	*target;
	int		stack_len;

	if (!a || !*a || !b || *b)
		return ;
	stack_len = stack_size(*a);
	if (stack_len <= 5)
	{
		small_sort(a, b, stats);
		return ;
	}
	while (*a)
	{
		target = stack_min(*a);
		move_to_top(a, target, 'a', stats);
		pb(a, b, stats);
	}
	while (*b)
		pa(a, b, stats);
}
