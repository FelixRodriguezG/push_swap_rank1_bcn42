/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 11:40:01 by felix             #+#    #+#             */
/*   Updated: 2026/12/01 23:22:11 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_max_bits(int max_index)
{
	int	bits;

	bits = 0;
	while (max_index >> bits)
		bits++;
	return (bits);
}

static void	radix_pass(t_stack **a, t_stack **b, int bit, t_bench *stats)
{
	int size;
	int	index;
	int	i;

	i = 0;
	size = stack_size(*a);
	while (i < size)
	{
		index = (*a)->index;
		if ((index >> bit) & 1)
			ra(a, stats);
		else
			pb(a, b, stats);
		i++;
	}
	while (*b)
		pa(a, b, stats);
}

void	complex(t_stack **a, t_stack **b, t_bench *stats)
{
	int	size;
	int	max_bits;
	int	bit;
	
	if (!a || !*a || !b || *b)
		return ;
	size = stack_size(*a);
	if (size < 2)
		return ;
	assign_index(*a);
	max_bits = get_max_bits(size - 1);
	bit = 0;
	while (bit < max_bits)
	{
		radix_pass(a, b, bit, stats);
		bit++;
	}
}