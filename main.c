/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:42:14 by imelkonj          #+#    #+#             */
/*   Updated: 2026/11/29 19:06:47 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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
	evaluate_movements(a, b);
	//print_stacks(a, b);
	stack_clear(&a);
	stack_clear(&b);
	return (0);
}
