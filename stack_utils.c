/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:50:27 by felix             #+#    #+#             */
/*   Updated: 2026/11/30 20:28:32 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int  stack_position(const t_stack *stack, const t_stack *target)
{
    int     position;
	const 	t_stack	*head;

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
				char stack_id, int reverse)
{
	while (*stack != target)
	{
		if (stack_id == 'a' && reverse == 0)
			ra(stack);
		else if (stack_id == 'a' && reverse == 1)
			rra(stack);
		else if (stack_id == 'b' && reverse == 0)
			rb(stack);
		else if (stack_id == 'b' && reverse == 1)
			rrb(stack);
	}
}

void move_to_top(t_stack **stack, t_stack *target, char stack_id)
{
    int size;
    int position;
    int middle;

    if (!stack || !*stack || !target 
		|| (stack_id != 'a' && stack_id != 'b'))
		return ;
    position = stack_position(*stack, target);
    if (position == -1)
		return ;
    size = stack_size(*stack);
    middle = size / 2;
	if (position <= middle)
		rotate_to_target(stack, target, stack_id, 0);
	else
		rotate_to_target(stack, target, stack_id, 1);
}
