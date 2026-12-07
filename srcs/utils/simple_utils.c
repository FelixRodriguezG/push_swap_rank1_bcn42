/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 10:27:11 by felix             #+#    #+#             */
/*   Updated: 2026/12/07 13:12:41 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_abs(int value)
{
	if (value < 0)
		value = -value;
	return (value);
}

static int	get_rotation_cost(int rot_a, int rot_b)
{
	int	abs_a;
	int	abs_b;

	abs_a = get_abs(rot_a);
	abs_b = get_abs(rot_b);
	if ((rot_a <= 0 && rot_b <= 0)
		|| (rot_a >= 0 && rot_b >= 0))
	{
		if (abs_a > abs_b)
			return (abs_a);
		else
			return (abs_b);
	}
	return (abs_a + abs_b);
}

static void	update_best_rotation(t_greedy *best_rot, int rot_a, int rot_b)
{
	int	cost;

	cost = get_rotation_cost(rot_a, rot_b);
	if (best_rot->cost > cost)
	{
		best_rot->cost = cost;
		best_rot->rotations_a = rot_a;
		best_rot->rotations_b = rot_b;
	}
}

t_greedy	get_best_rotation(t_stack *a, t_stack *b,
		t_stack *node_a, t_stack *node_b)
{
	t_greedy	best_rotations;
	int			pos_a;
	int			pos_b;
	int			reverse_a;
	int			reverse_b;

	pos_a = stack_position(a, node_a);
	pos_b = stack_position(b, node_b);
	best_rotations.rotations_a = pos_a;
	best_rotations.rotations_b = pos_b;
	best_rotations.cost = get_rotation_cost(pos_a, pos_b);
	reverse_a = pos_a - stack_size(a);
	reverse_b = pos_b - stack_size(b);
	if (pos_a == 0)
		reverse_a = 0;
	if (pos_b == 0)
		reverse_b = 0;
	update_best_rotation(&best_rotations, reverse_a, reverse_b);
	update_best_rotation(&best_rotations, pos_a, reverse_b);
	update_best_rotation(&best_rotations, reverse_a, pos_b);
	return (best_rotations);
}
