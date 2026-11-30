/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:29:50 by felix             #+#    #+#             */
/*   Updated: 2026/11/30 12:52:00 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	adaptive(t_stack **a, t_stack **b, double disorder)
{
    if (disorder == 0.0)
        return ;
    if (disorder < 0.2)
        simple(*a, *b);
    else if (disorder < 0.5)
        medium();
    else
        complex();
}
