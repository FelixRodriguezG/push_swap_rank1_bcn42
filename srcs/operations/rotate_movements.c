/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_movements.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 17:00:41 by felix             #+#    #+#             */
/*   Updated: 2026/12/06 01:56:46 by imelkonj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate(t_stack **src)
{
	if (!src || !*src)
		return ;
	*src = (*src)->next;
}

void	ra(t_stack **a, t_bench *stats)
{
	rotate(a);
	if (stats && stats->enabled)
	{
		stats->ra++;
		stats->total_operations++;
	}
	if (stats)
		ft_putendl_fd("ra", 1);
}

void	rb(t_stack **b, t_bench *stats)
{
	rotate(b);
	if (stats && stats->enabled)
	{
		stats->rb++;
		stats->total_operations++;
	}
	if (stats)
		ft_putendl_fd("rb", 1);
}

void	rr(t_stack **a, t_stack **b, t_bench *stats)
{
	rotate(a);
	rotate(b);
	if (stats && stats->enabled)
	{
		stats->rr++;
		stats->total_operations++;
	}
	if (stats)
		ft_putendl_fd("rr", 1);
}
