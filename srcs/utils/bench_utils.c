/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:53:46 by felix             #+#    #+#             */
/*   Updated: 2026/12/02 14:05:27 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_operation(char *label, int count, int newline)
{
	ft_putstr_fd(label, 2);
	ft_putnbr_fd(count, 2);
	if (newline)
		ft_putchar_fd('\n', 2);
}

void	print_operations(const t_bench *stats)
{
	print_operation("[bench] total_ops: ", stats->total_operations, 1);
	print_operation("[bench] sa: ", stats->sa, 0);
	print_operation(" sb: ", stats->sb, 0);
	print_operation(" ss: ", stats->ss, 1);
	print_operation("[bench] pa: ", stats->pa, 0);
	print_operation(" pb: ", stats->pb, 1);
	print_operation("[bench] ra: ", stats->ra, 0);
	print_operation(" rb: ", stats->rb, 0);
	print_operation(" rr: ", stats->rr, 1);
	print_operation("[bench] rra: ", stats->rra, 0);
	print_operation(" rrb: ", stats->rrb, 0);
	print_operation(" rrr: ", stats->rrr, 1);
}

