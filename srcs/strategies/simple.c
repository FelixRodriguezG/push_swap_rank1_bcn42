/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:50:09 by felix             #+#    #+#             */
/*   Updated: 2026/12/04 16:13:32 by felixrod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_stack	*stack_min(t_stack *stack)
{
	t_stack	*head;
	t_stack	*target;

	if (!stack)
		return (NULL);
	head = stack;
	target = stack;
	stack = stack->next;
	while (stack != head)
	{
		if (target->value > stack->value)
			target = stack;
		stack = stack->next;
	}
	return (target);
}

void	simple(t_stack **a, t_stack **b, t_bench *stats)
{
	t_stack	*target;

	if (!a || !*a || !b || *b)
		return ;
	while (*a)
	{
		target = stack_min(*a);
		move_to_top(a, target, 'a', stats);
		pb(a, b, stats);
	}
	while (*b)
		pa(a, b, stats);
}
