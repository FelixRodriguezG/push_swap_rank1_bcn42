/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 11:40:01 by felix             #+#    #+#             */
/*   Updated: 2026/12/03 22:13:45 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	msd_sort_b(t_msd *ctx, int size, int bit);

static int	get_max_bits(int max_index)
{
	int	bits;

	bits = 0;
	while (max_index >> bits)
		bits++;
	return (bits);
}

static void	msd_sort_a(t_msd *ctx, int size, int bit)
{
	int	zeros;
	int	ones;

	if (size <= 1)
		return ;
	if (size == 2)
	{
		if ((*ctx->a)->index > (*ctx->a)->next->index)
			sa(ctx->a, ctx->stats);
		return ;
	}
	zeros = 1 << bit;
	if (size < zeros)
		zeros = size;
	ones = size - zeros;
	if (ones == 0)
	{
		msd_sort_a(ctx, size, bit - 1);
		return ;
	}
	partition_a(ctx, size, bit, zeros);
	msd_sort_a(ctx, ones, bit - 1);
	msd_sort_b(ctx, zeros, bit - 1);
}

static void	msd_sort_b(t_msd *ctx, int size, int bit)
{
	int	zeros;
	int	ones;

	if (size <= 2)
	{
		msd_small_b(ctx, size);
		return ;
	}
	zeros = 1 << bit;
	if (size < zeros)
		zeros = size;
	ones = size - zeros;
	if (ones == 0)
	{
		msd_sort_b(ctx, size, bit - 1);
		return ;
	}
	partition_b(ctx, size, bit, ones);
	msd_sort_a(ctx, ones, bit - 1);
	msd_sort_b(ctx, zeros, bit - 1);
}

static void	populate_ctx(t_msd *ctx, t_stack **a, t_stack **b, t_bench *stats)
{
	ctx->a = a;
	ctx->b = b;
	ctx->stats = stats;
}

void	complex(t_stack **a, t_stack **b, t_bench *stats)
{
	t_msd	ctx;
	int		size;
	int		bit;

	if (!a || !*a || !b || *b)
		return ;
	size = stack_size(*a);
	if (size < 2)
		return ;
	assign_index(*a);
	populate_ctx(&ctx, a, b, stats);
	bit = get_max_bits(size - 1) - 1;
	msd_sort_a(&ctx, size, bit);
}

/*
static void radix_pass_a(t_stack **a, t_stack **b, int bit, t_bench *stats)
{
	int	index;
	int	size;
	int	i;

	size = stack_size(*a);
	i = 0;
	while (i < size)
	{
		index = (*a)->index;
		if ((index >> bit) & 1)
			ra(a, stats);
		else
			pb(a, b, stats);
		i++;
	}
}

static void radix_pass_b(t_stack **a, t_stack **b, int bit, t_bench *stats)
{
	int	index;
	int	size;
	int	i;

	size = stack_size(*b);
	i = 0;
	while (i < size)
	{
		index = (*b)->index;
		if ((index >> bit) & 1)
			pa(a, b, stats);
		else
			rb(b, stats);
		i++;
	}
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
		radix_pass_b(a, b, bit, stats);
		radix_pass_a(a, b, bit, stats);
		bit++;
	}
	while (*b)
	pa(a, b, stats);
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
*/