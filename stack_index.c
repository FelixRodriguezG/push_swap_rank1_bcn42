/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_index.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 13:24:33 by felix             #+#    #+#             */
/*   Updated: 2026/11/30 14:59:09 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void    assign_index(t_stack *a)
{
    t_stack *current;
    t_stack *compare;
    int     size;
    int     i;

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