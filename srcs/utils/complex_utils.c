/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 21:50:55 by felix             #+#    #+#             */
/*   Updated: 2026/12/03 22:42:13 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	partition_a(t_msd *ctx, int size, int bit, int pending_pushes)
{
	int	index;
	int	need_restore;
	int	rotations;
	
	rotations = 0;
	need_restore = (size != stack_size(*ctx->a));
	while (pending_pushes > 0)
	{
		index = (*ctx->a)->index;
		if (((index >> bit) & 1) == 1)
		{
			ra(ctx->a, ctx->stats);
			rotations++;
		}
		else
		{
			pb(ctx->a, ctx->b, ctx->stats);
			pending_pushes--;
		}
	}
	while (need_restore && rotations > 0)
	{
		rra(ctx->a, ctx->stats);
		rotations--;
	}
}

void	partition_b(t_msd *ctx, int size, int bit, int pending_pushes)
{
	int	index;
	int	need_restore;
	int	rotations;
	
	rotations = 0;
	need_restore = (size != stack_size(*ctx->b));
	while (pending_pushes > 0)
	{
		index = (*ctx->b)->index;
		if (((index >> bit) & 1) == 0)
		{
			rb(ctx->b, ctx->stats);
			rotations++;
		}
		else
		{
			pa(ctx->a, ctx->b, ctx->stats);
			pending_pushes--;
		}
	}
	while (need_restore && rotations > 0)
	{
		rrb(ctx->b, ctx->stats);
		rotations--;
	}
}

void	msd_small_b(t_msd *ctx, int size)
{
	if (size == 2 && (*ctx->b)->index < (*ctx->b)->next->index)
		sb(ctx->b, ctx->stats);
	while (size > 0)
	{
		pa(ctx->a, ctx->b, ctx->stats);
		size--;
	}
}