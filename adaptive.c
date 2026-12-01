/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:29:50 by felix             #+#    #+#             */
/*   Updated: 2026/12/01 22:09:53 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_strategy	adaptive(t_stack **a, t_stack **b, t_bench *stats)
{
	if (stats->disorder < 0.2)
	{
		simple(a, b, stats);
		return (SIMPLE);
	}
	else if (stats->disorder < 0.5)
	{
		medium(a, b, stats);
		return (MEDIUM);
	}
	else
	{
		complex(a, b, stats);
		return (COMPLEX);
	}
}
