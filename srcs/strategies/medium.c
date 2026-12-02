/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:08:07 by felix             #+#    #+#             */
/*   Updated: 2026/12/02 20:02:40 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	resolve_pending_rb(t_stack **a, t_stack **b,
			t_stack *target, t_bench *stats)
{
	int	position;
	int	size;

	if (!a || !b || !stats)
		return ;

	if (!target || !*a)
	{
		rb(b, stats);
		return ;
	}
	position = stack_position(*a, target);
	size = stack_size(*a);
	if (position > 0 && position <= size / 2)
		rr(a, b, stats);
	else
		rb(b, stats);
}

static void increment_min_max(int *min, int *max, int chunk_size)
{
	*min =  *max + 1;
	*max +=  chunk_size;
}

static void	push_chunks(t_stack **a, t_stack **b, t_bench *stats)
{
	t_stack	*target;
	int		chunk_size;
	int		min;
	int		max;

	chunk_size = get_chunk_size(stack_size(*a));
	min = 0;
	max = chunk_size - 1;
	while (*a)
	{
		target = find_closest(*a, min, max);
		if (target)
		{
			move_to_top(a, target, 'a', stats);
			pb(a, b, stats);
			if (target->index <= min + (max - min) / 2)
			{
				target = find_closest(*a, min, max);
				resolve_pending_rb(a, b, target, stats);
			}
		}
		else
			increment_min_max(&min, &max, chunk_size);
	}
}

static t_stack	*stack_max(t_stack *stack)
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

void	medium(t_stack **a, t_stack **b, t_bench *stats)
{
	t_stack	*target;
	
	if (!a || !*a || !b || *b)
		return ;
	assign_index(*a);
	push_chunks(a, b, stats);
	while (*b)
	{
		target = stack_max(*b);
		move_to_top(b, target, 'b', stats);
		pa(a, b, stats);
	}
}