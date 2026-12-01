/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:50:27 by felix             #+#    #+#             */
/*   Updated: 2026/12/01 23:17:36 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int  stack_position(const t_stack *stack, const t_stack *target)
{
	const t_stack	*head;
	int				position;

	head = stack;
	position = 0;
	if (!stack || !target)
		return (-1);
	if (stack == target)
		return (position);
	stack = stack->next;
	position++;
	while (stack != head)
	{
		if (stack == target)
			return (position);
		stack = stack->next;
		position++;
	}
	return (-1);
} 

int	stack_contains(const t_stack *stack, int value)
{
	const t_stack	*head;

	if (!stack)
		return (0);
	head = stack;
	if (head->value == value)
		return (1);
	stack = stack->next;
	while (stack != head)
	{
		if (stack->value == value)
			return (1);
		stack = stack->next;
	}
	return (0);
}

int	stack_size(const t_stack *stack)
{
	int 			len;
	const t_stack	*head;

	if (!stack)
		return (0);
	head = stack;
	len = 1;
	stack = stack->next;
	while (stack != head)
	{
		len++;
		stack = stack->next;
	}
	return (len);
}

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

void move_to_top(t_stack **stack, t_stack *target, 
					char stack_id, t_bench *stats)
{
	t_operation	operation;
	int 		position;
	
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
