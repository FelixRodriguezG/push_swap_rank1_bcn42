/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_movements.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 14:18:07 by felix             #+#    #+#             */
/*   Updated: 2026/12/06 01:54:26 by imelkonj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push(t_stack **src, t_stack **dst)
{
	t_stack	*save;

	if (!src || !dst || !*src)
		return ;
	save = stack_remove_front(src);
	stack_add_front(dst, save);
}

void	pa(t_stack **a, t_stack **b, t_bench *stats)
{
	push(b, a);
	if (stats && stats->enabled)
	{
		stats->pa++;
		stats->total_operations++;
	}
	if (stats)
		ft_putendl_fd("pa", 1);
}

void	pb(t_stack **a, t_stack **b, t_bench *stats)
{
	push(a, b);
	if (stats && stats->enabled)
	{
		stats->pb++;
		stats->total_operations++;
	}
	if (stats)
		ft_putendl_fd("pb", 1);
}
