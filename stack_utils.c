/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:50:27 by felix             #+#    #+#             */
/*   Updated: 2026/11/27 19:08:33 by felix            ###   ########.fr       */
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
    node->prev = NULL;
    node->next = NULL;
    return (node);
}

void	stack_add_back(t_stack **stack, t_stack *node)
{
    if (!node)
        return ;
    if (!*stack)
	{
        *stack = node; 
		return ;
	}
	
		
}

t_stack contains()