/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_remove.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:16:28 by felix             #+#    #+#             */
/*   Updated: 2026/11/29 19:17:29 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack	*stack_remove_front(t_stack **stack)
{
	t_stack *isolate_node;
	t_stack	*tail;
	t_stack	*new_head;
	
	if (!stack || !*stack)
		return (NULL);
	isolate_node = *stack;
	if (isolate_node->next == isolate_node)
	{
		*stack = NULL;
		return (isolate_node);
	}
	tail = isolate_node->prev;
	new_head = isolate_node->next;
	new_head->prev = tail;
	tail->next = new_head;
	isolate_node->prev = isolate_node;
	isolate_node->next = isolate_node;
	*stack = new_head;
	return (isolate_node);
}

void	stack_clear(t_stack **stack)
{
	t_stack	*next_node;

	if (!stack || !*stack)
		return ;
	(*stack)->prev->next = NULL;
	while (*stack)
	{
		next_node = (*stack)->next;
		free(*stack);
		*stack = next_node;
	}
}