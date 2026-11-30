/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:08:07 by felix             #+#    #+#             */
/*   Updated: 2026/11/30 21:06:16 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static  int	get_chunk_size(int size)
{
	int	chunk_size;

    if (size <= 0)
		return (0);
	chunk_size = 1;
    while ((long)chunk_size * chunk_size < size)
        chunk_size++;
    return (chunk_size);
}

static  int is_in_chunk(int index, int min , int max)
{
    return (index >= min && index <= max);
}

static void	push_chunks(t_stack **a, t_stack **b)
{
    int     size;
	int     chunk_size;
	int     min;
	int     max;
    int     i;

    chunk_size = get_chunk_size(stack_size(*a));
    min = 0;
    max = chunk_size - 1;
    while (*a)
    {
        size = stack_size(*a);
        i = 0;
        while (i < size)
        {
            if (is_in_chunk((*a)->index, min, max))
                pb(a, b);
            else
                ra(a);
            i++;
        }
        min = max + 1;
        max = max + chunk_size;
    }
}

static t_stack	*stack_max(t_stack *stack)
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
        if (target->value < stack->value)
            target = stack;
        stack = stack->next;
    }
    return (target);
}

void	medium(t_stack **a, t_stack **b)
{
    t_stack *target;
    
    assign_index(*a);
	push_chunks(a, b);
    while (*b)
    {
        target = stack_max(*b);
        move_to_top(b, target, 'b');
		pa(a, b);
    }
}