/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:33:00 by felix             #+#    #+#             */
/*   Updated: 2026/12/04 16:17:32 by felixrod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_chunk_size(int size)
{
	int	chunk_size;

	if (size <= 0)
		return (0);
	chunk_size = 1;
	while ((long)chunk_size * chunk_size < size)
		chunk_size++;
	return (chunk_size * 3);
}

int	is_in_chunk(int index, int min, int max)
{
	return (index >= min && index <= max);
}

t_stack	*find_closest(t_stack *a, int min, int max)
{
	t_stack	*forward;
	t_stack	*backward;
	int		distance;
	int		size;

	if (!a)
		return (NULL);
	if (is_in_chunk(a->index, min, max))
		return (a);
	forward = a->next;
	backward = a->prev;
	distance = 1;
	size = stack_size(a);
	while (distance <= size / 2)
	{
		if (is_in_chunk(forward->index, min, max))
			return (forward);
		if (is_in_chunk(backward->index, min, max))
			return (backward);
		forward = forward->next;
		backward = backward->prev;
		distance++;
	}
	return (NULL);
}
