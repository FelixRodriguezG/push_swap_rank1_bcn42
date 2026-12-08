/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_metrics.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 19:51:03 by felix             #+#    #+#             */
/*   Updated: 2026/12/08 19:58:15 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	assign_index(t_stack *a)
{
	t_stack	*current;
	t_stack	*compare;
	int		size;
	int		i;

	current = a;
	size = stack_size(a);
	i = 0;
	while (i < size)
	{
		compare = current->next;
		current->index = 0;
		while (compare != current)
		{
			if (current->value > compare->value)
				current->index++;
			compare = compare->next;
		}
		current = current->next;
		i++;
	}
}

double	compute_disorder(const t_stack *stack)
{
	const t_stack	*i;
	const t_stack	*j;
	long			mistakes;
	long			total_pairs;

	if (!stack || stack->next == stack)
		return (0.0);
	mistakes = 0;
	total_pairs = 0;
	i = stack;
	while (i != stack->prev)
	{
		j = i->next;
		while (j != stack)
		{
			if (i->value > j->value)
				mistakes++;
			total_pairs++;
			j = j->next;
		}
		i = i->next;
	}
	return ((double)mistakes / total_pairs);
}
