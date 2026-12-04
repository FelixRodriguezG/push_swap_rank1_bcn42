/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:06:34 by felix             #+#    #+#             */
/*   Updated: 2026/12/04 15:56:17 by felixrod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_stack(t_stack *stack)
{
	t_stack	*head;
	char	*num;

	if (!stack)
		return ;
	head = stack;
	num = ft_itoa(head->value);
	if (!num)
		return ;
	ft_putendl_fd(num, 1);
	free(num);
	stack = stack->next;
	while (stack != head)
	{
		num = ft_itoa(stack->value);
		if (!num)
			return ;
		ft_putendl_fd(num, 1);
		free(num);
		stack = stack->next;
	}
}

void	print_stacks(t_stack *a, t_stack *b)
{
	ft_putendl_fd("-----", 1);
	ft_putendl_fd("Stack A:", 1);
	print_stack(a);
	ft_putendl_fd("Stack B:", 1);
	print_stack(b);
	ft_putendl_fd("-----", 1);
}
