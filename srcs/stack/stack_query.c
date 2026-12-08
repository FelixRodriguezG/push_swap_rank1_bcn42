/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_query.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 19:51:03 by felix             #+#    #+#             */
/*   Updated: 2026/12/08 19:58:15 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_position(const t_stack *stack, const t_stack *target)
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
	int					len;
	const t_stack		*head;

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
