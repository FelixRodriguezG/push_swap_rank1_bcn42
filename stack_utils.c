/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:50:27 by felix             #+#    #+#             */
/*   Updated: 2026/11/29 19:19:46 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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
