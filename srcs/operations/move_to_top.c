/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_to_top.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:50:27 by felix             #+#    #+#             */
/*   Updated: 2026/12/08 19:58:05 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate_to_target(t_stack **stack, t_stack *target,
								t_operation operation, t_bench *stats)
{
	while (*stack != target)
	{
		if (operation == RA)
			ra(stack, stats);
		else if (operation == RRA)
			rra(stack, stats);
		else if (operation == RB)
			rb(stack, stats);
		else if (operation == RRB)
			rrb(stack, stats);
		else
			return ;
	}
}

void	move_to_top(t_stack **stack, t_stack *target,
					char stack_id, t_bench *stats)
{
	t_operation	operation;
	int			position;

	if (!stack || !*stack || !target
		|| (stack_id != 'a' && stack_id != 'b'))
		return ;
	position = stack_position(*stack, target);
	if (position == -1)
		return ;
	if (position <= stack_size(*stack) / 2)
	{
		if (stack_id == 'a')
			operation = RA;
		else
			operation = RB;
	}
	else
	{
		if (stack_id == 'a')
			operation = RRA;
		else
			operation = RRB;
	}
	rotate_to_target(stack, target, operation, stats);
}
