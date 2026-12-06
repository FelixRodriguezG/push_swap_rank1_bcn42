/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_movements.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 15:52:46 by felix             #+#    #+#             */
/*   Updated: 2026/12/06 01:58:02 by imelkonj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap(t_stack **src)
{
	t_stack	*first;
	t_stack	*second;

	if (!src || !*src || (*src)->next == *src)
		return ;
	first = stack_remove_front(src);
	second = stack_remove_front(src);
	stack_add_front(src, first);
	stack_add_front(src, second);
}

void	sa(t_stack **a, t_bench *stats)
{
	swap(a);
	if (stats && stats->enabled)
	{
		stats->sa++;
		stats->total_operations++;
	}
	if (stats)
		ft_putendl_fd("sa", 1);
}

void	sb(t_stack **b, t_bench *stats)
{
	swap(b);
	if (stats && stats->enabled)
	{
		stats->sb++;
		stats->total_operations++;
	}
	if (stats)
		ft_putendl_fd("sb", 1);
}

void	ss(t_stack **a, t_stack **b, t_bench *stats)
{
	swap(a);
	swap(b);
	if (stats && stats->enabled)
	{
		stats->ss++;
		stats->total_operations++;
	}
	if (stats)
		ft_putendl_fd("ss", 1);
}
