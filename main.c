/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:42:14 by imelkonj          #+#    #+#             */
/*   Updated: 2026/11/27 18:14:11 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int main(int argc, char **argv)
{
	t_options opt;
	t_stack *a;
	t_stack *b;
	//int i;

	if (argc < 2)
		return (1);
	opt = parse_options(argc, argv);
	/*
	ft_putendl_fd("--- TEST DE PARSE_OPTIONS ---", 1);
	ft_putstr_fd("Bench: ", 1);
	ft_putnbr_fd(opt.bench, 1);
	ft_putstr_fd("\nStrategy: ", 1);
	ft_putnbr_fd(opt.strategy, 1);
	ft_putstr_fd("\nStrategy selected: ", 1);
	ft_putnbr_fd(opt.strategy_selected, 1);
	ft_putstr_fd("\nStart: ", 1);
	ft_putnbr_fd(opt.start, 1);
	ft_putstr_fd("\nNumeros:\n", 1);
	i = opt.start;
	while (i < argc)
	{
		ft_putendl_fd(argv[i], 1);
		i++;
	}*/
	a = parse_numbers(argc, argv, opt.start);
	b = NULL;

	printf("valor de a y b: %p  y %p", a , b);
	return (0);
}
