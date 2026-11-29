/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:42:14 by imelkonj          #+#    #+#             */
/*   Updated: 2026/11/29 13:55:55 by felix            ###   ########.fr       */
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

int main(int argc, char **argv)
{
	t_options opt;
	t_stack *a;
	t_stack *b;

	if (argc < 2)
		return (1);
	opt = parse_options(argc, argv);
	a = parse_numbers(argc, argv, opt.start);
	b = NULL;
	ft_putendl_fd("stack A values", 1);
	print_stack(a);
	ft_putendl_fd("stack B values", 1);
	print_stack(b);
	stack_clear(&a);
	stack_clear(&b);
	return (0);
}
