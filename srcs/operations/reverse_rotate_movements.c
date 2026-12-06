/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate_movements.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 17:32:25 by felix             #+#    #+#             */
/*   Updated: 2026/12/06 01:55:37 by imelkonj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	reverse_rotate(t_stack **src)
{
	if (!src || !*src)
		return ;
	*src = (*src)->prev;
}

void	rra(t_stack **a, t_bench *stats)
{
	reverse_rotate(a);
	if (stats && stats->enabled)
	{
		stats->rra++;
		stats->total_operations++;
	}
	if (stats)
		ft_putendl_fd("rra", 1);
}

void	rrb(t_stack **b, t_bench *stats)
{
	reverse_rotate(b);
	if (stats && stats->enabled)
	{
		stats->rrb++;
		stats->total_operations++;
	}
	if (stats)
		ft_putendl_fd("rrb", 1);
}

void	rrr(t_stack **a, t_stack **b, t_bench *stats)
{
	reverse_rotate(a);
	reverse_rotate(b);
	if (stats && stats->enabled)
	{
		stats->rrr++;
		stats->total_operations++;
	}
	if (stats)
		ft_putendl_fd("rrr", 1);
}
