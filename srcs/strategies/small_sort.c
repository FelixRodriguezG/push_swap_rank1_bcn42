/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   small_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 19:06:23 by felix             #+#    #+#             */
/*   Updated: 2026/12/06 20:23:22 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_two(t_stack **a, t_bench *stats)
{
	if (!is_sorted(*a))
		sa(a, stats);
}

static void	sort_three(t_stack **a, t_bench *stats)
{
	t_stack	*target;
	int		position;

	target = stack_max(*a);
	position = stack_position(*a, target);
	if (position == 0)
		ra(a, stats);
	else if (position == 1)
		rra(a, stats);
	sort_two(a, stats);
}

static void	sort_four_five(t_stack **a, t_stack **b, t_bench *stats)
{
	t_stack	*target;
	int		stack_len;

	if (!a || !*a || !b || *b)
		return ;
	stack_len = stack_size(*a);
	while (stack_len > 3)
	{
		target = stack_min(*a);
		move_to_top(a, target, 'a', stats);
		pb(a, b, stats);
		stack_len--;
	}
	sort_three(a, stats);
	while (*b)
		pa(a, b, stats);
}

void	small_sort(t_stack **a, t_stack **b, t_bench *stats)
{
	int		stack_len;

	if (!a || !*a || !b || *b)
		return ;
	if (is_sorted(*a))
		return ;
	stack_len = stack_size(*a);
	if (stack_len > 3 && stack_len <= 5)
		sort_four_five(a, b, stats);
	else if (stack_len == 3)
		sort_three(a, stats);
	else if (stack_len == 2)
		sort_two(a, stats);
}
