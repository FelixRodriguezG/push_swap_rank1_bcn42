/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:50:09 by felix             #+#    #+#             */
/*   Updated: 2026/12/07 13:17:21 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_stack	*find_insert_position(t_stack *dst, int value, char id)
{
	t_stack	*current;
	t_stack	*target;
	int		size;

	current = dst;
	target = NULL;
	size = stack_size(dst);
	while (size)
	{
		if (id == 'a' && current->value > value
			&& (!target || current->value < target->value))
			target = current;
		else if (id == 'b' && current->value < value
			&& (!target || current->value > target->value))
			target = current;
		current = current->next;
		size--;
	}
	if (!target && id == 'a')
		target = stack_min(dst);
	else if (!target && id == 'b')
		target = stack_max(dst);
	return (target);
}

static t_greedy	find_best_candidate(t_stack *src, t_stack *dst, char id)
{
	t_stack		*current;
	t_stack		*target;
	t_greedy	candidate;
	t_greedy	best_candidate;
	int			size;

	current = src;
	best_candidate.cost = INT_MAX;
	size = stack_size(src);
	while (size--)
	{
		target = find_insert_position(dst, current->value, id);
		if (id == 'b')
			candidate = get_best_rotation(src, dst, current, target);
		else
			candidate = get_best_rotation(dst, src, target, current);
		if (candidate.cost == 0)
			return (candidate);
		if (candidate.cost < best_candidate.cost)
			best_candidate = candidate;
		current = current->next;
	}
	return (best_candidate);
}

static void	rotate_remaining(t_stack **stack, int rotations,
		char id, t_bench *stats)
{
	while (rotations > 0)
	{
		if (id == 'a')
			ra(stack, stats);
		else if (id == 'b')
			rb(stack, stats);
		rotations--;
	}
	while (rotations < 0)
	{
		if (id == 'a')
			rra(stack, stats);
		else if (id == 'b')
			rrb(stack, stats);
		rotations++;
	}
}

static void	execute_rotations(t_stack **a, t_stack **b,
		t_greedy rotations, t_bench *stats)
{
	while (rotations.rotations_a > 0 && rotations.rotations_b > 0)
	{
		rr(a, b, stats);
		rotations.rotations_a--;
		rotations.rotations_b--;
	}
	while (rotations.rotations_a < 0 && rotations.rotations_b < 0)
	{
		rrr(a, b, stats);
		rotations.rotations_a++;
		rotations.rotations_b++;
	}
	rotate_remaining(a, rotations.rotations_a, 'a', stats);
	rotate_remaining(b, rotations.rotations_b, 'b', stats);
}

void	simple(t_stack **a, t_stack **b, t_bench *stats)
{
	t_greedy	best_candidate;

	if (!a || !*a || !b || *b)
		return ;
	if (stack_size(*a) <= 5)
	{
		small_sort(a, b, stats);
		return ;
	}
	pb(a, b, stats);
	pb(a, b, stats);
	while (stack_size(*a) > 3)
	{
		best_candidate = find_best_candidate(*a, *b, 'b');
		execute_rotations(a, b, best_candidate, stats);
		pb(a, b, stats);
	}
	sort_three(a, stats);
	while (*b)
	{
		best_candidate = find_best_candidate(*b, *a, 'a');
		execute_rotations(a, b, best_candidate, stats);
		pa(a, b, stats);
	}
	move_to_top(a, stack_min(*a), 'a', stats);
}
