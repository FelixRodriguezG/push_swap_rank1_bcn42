/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:50:27 by felix             #+#    #+#             */
/*   Updated: 2026/11/29 00:22:34 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack	*stack_new(int value)
{
    t_stack *node;
    
    node = malloc(sizeof(t_stack));
    if (!node)
        return (NULL);
    node->value = value;
    node->prev = node;
    node->next = node;
    return (node);
}

void	stack_add_back(t_stack **stack, t_stack *node)
{
    t_stack	*head;
    t_stack	*tail;
    
    if (!stack || !node)
        return ;
    if (!*stack)
	{
        *stack = node; 
		return ;
	}
    head = *stack;
	tail = head->prev;
    node->prev = tail;
    node->next = head;
    head->prev = node;
    tail->next = node;
}

int stack_contains(const t_stack *stack, int value)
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

void	stack_clear(t_stack **stack)
{
    t_stack *next_node;
    
    if (!stack || !*stack)
        return ;
    (*stack)->next->prev = NULL;
    while (*stack)
    {
        next_node = (*stack)->next;
        free(*stack);
        *stack = next_node;
    }
}