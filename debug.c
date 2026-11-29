/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:06:34 by felix             #+#    #+#             */
/*   Updated: 2026/11/29 19:07:28 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void print_stack(t_stack *stack)
{
	t_stack *head;
	char *num;

	if (!stack)
		return;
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
static void	print_stacks(t_stack *a, t_stack *b)
{
	ft_putendl_fd("-----", 1);
	ft_putendl_fd("Stack A:", 1);
	print_stack(a);
	ft_putendl_fd("Stack B:", 1);
	print_stack(b);
	ft_putendl_fd("-----", 1);
}

void evaluate_movements(t_stack *a, t_stack *b)
{
	print_stacks(a, b);
	sa(&a);
	print_stacks(a, b);
	pb(&a, &b);
	print_stacks(a, b);
	ra(&a);
	print_stacks(a, b);
	rra(&a);
	print_stacks(a, b);
	pa(&a, &b);
	print_stacks(a, b);
}