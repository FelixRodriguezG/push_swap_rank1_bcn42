/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_order.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 18:25:30 by felix             #+#    #+#             */
/*   Updated: 2026/12/08 19:57:56 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack	*stack_max(t_stack *stack)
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
		if (target->value < stack->value)
			target = stack;
		stack = stack->next;
	}
	return (target);
}

t_stack	*stack_min(t_stack *stack)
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

int	is_sorted(const t_stack *stack)
{
	const t_stack	*current;

	current = stack;
	if (!stack)
		return (1);
	while (current->next != stack)
	{
		if (current->value > current->next->value)
			return (0);
		current = current->next;
	}
	return (1);
}
