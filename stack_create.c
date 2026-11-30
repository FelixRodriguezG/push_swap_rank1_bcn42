/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_create.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:14:56 by felix             #+#    #+#             */
/*   Updated: 2026/11/30 13:22:43 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack	*stack_new(int value)
{
	t_stack	*node;

	node = malloc(sizeof(t_stack));
	if (!node)
		return (NULL);
	node->value = value;
    node->index = -1;
	node->prev = node;
	node->next = node;
	return (node);
}

void	stack_add_front(t_stack **stack, t_stack *new_head)
{
	t_stack	*old_head;
	t_stack	*tail;
	
	if (!stack || !new_head)
		return ;
	if (!*stack)
	{
		*stack = new_head;
		return ;
	}
	old_head = *stack;
	tail = old_head->prev;
	tail->next = new_head;
	new_head->prev = tail;
	new_head->next = old_head;
	old_head->prev = new_head;
	*stack = new_head;
}

void	stack_add_back(t_stack **stack, t_stack *new_tail)
{
	t_stack	*head;
	t_stack	*old_tail;

	if (!stack || !new_tail)
		return ;
	if (!*stack)
	{
		*stack = new_tail;
		return ;
	}
	head = *stack;
	old_tail = head->prev;
	new_tail->prev = old_tail;
	new_tail->next = head;
	head->prev = new_tail;
	old_tail->next = new_tail;
}