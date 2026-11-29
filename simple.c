/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:50:09 by felix             #+#    #+#             */
/*   Updated: 2026/11/29 22:42:19 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
 
t_stack	*stack_min(t_stack *stack)
{
    t_stack *head;
    t_stack *target;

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

static int  stack_position(const t_stack *stack, const t_stack *target)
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

static void move_to_top(t_stack **stack, t_stack *target)
{
    int size;
    int position;
    int middle;

    if (!stack || !*stack || !target)
		return ;
    position = stack_position(*stack, target);
    if (position == -1)
		return ;
    size = stack_size(*stack);
    middle = size / 2;
    if (position <= middle)
	{
		while (*stack != target)
            ra(stack);
	}
	else
	{
		while (*stack != target)
			rra(stack);
	}
}

void	simple(t_stack **a, t_stack **b)
{
	t_stack	*target;

	while (*a)
    {
        target = stack_min(*a);
        move_to_top(a, target);
		pb(a, b);
    }
	while (*b)
		pa(a, b);
}