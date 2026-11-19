/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imelkonj <imelkonj@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:42:14 by imelkonj          #+#    #+#             */
/*   Updated: 2026/11/18 20:43:31 by imelkonj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_options opt;
	int		i;

	if (argc < 2)
	{
		ft_putendl_fd("Error: Faltan argumentos", 2);
		return (1);
	}

	// Parseamos las opciones con tu función
	opt = parse_options(argc, argv);

	// Imprimimos los resultados para verificar que funciona
	ft_putendl_fd("--- TEST DE PARSE_OPTIONS ---", 1);
	
	if (opt.bench)
		ft_putendl_fd("[✓] Modo BENCH activado", 1);
	else
		ft_putendl_fd("[✗] Modo BENCH desactivado", 1);

	// Mostramos qué estrategia se ha guardado (puedes adaptarlo según tus enums)
	ft_putstr_fd("Estrategia seleccionada (ID): ", 1);
	// Si strategy es un enum, se imprimirá como número entero
	// (SIMPLE = 0, MEDIUM = 1, COMPLEX = 2, ADAPTIVE = 3, por ejemplo)
	printf("%d\n", opt.strategy); 

	ft_putstr_fd("Índice de inicio de los números (opt.start): ", 1);
	printf("%d\n", opt.start);

	// Mostramos los números que quedan por ordenar a partir de opt.start
	ft_putendl_fd("Números a ordenar introducidos:", 1);
	i = opt.start;
	while (i < argc)
	{
		ft_putstr_fd("  -> ", 1);
		ft_putendl_fd(argv[i], 1);
		i++;
	}

	return (0);
}

