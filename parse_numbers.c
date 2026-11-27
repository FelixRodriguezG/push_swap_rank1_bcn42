/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_numbers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:17:42 by felix             #+#    #+#             */
/*   Updated: 2026/11/27 18:46:37 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_int_limit(long res)
{
	return (res > INT_MAX || res < INT_MIN);
}

static int	parse_int(const char **str, int *value)
{
	long	result;
	int		sign;

    sign = 1;
	if (**str == '-' || **str == '+')
    {
        if (**str == '-')
            sign = -1;
        (*str)++;
    }
	if (!ft_isdigit(**str))
        return (0);
	result = 0;
    while (ft_isdigit(**str))
    {
        result = (result * 10) + (**str - '0');
		if (is_int_limit(result * sign))
			return (0);
    	(*str)++;
    }
	if (**str != '\0' && **str != ' ')
		return (0);
	*value = (int)(result * sign);
    return (1);
}

static void	skip_spaces(const char **str)
{
    while (**str == ' ' || **str == '\t')
        (*str)++;
}

static int		parse_argument(const char *arg, t_stack **a)
{
	int value;
	(void)a;
	
	if (!arg)
    return (0);
	skip_spaces(&arg);
	if (!*arg)
		return (0);
    while (*arg)
    {
		if(parse_int(&arg, &value))
			printf("Value: %d\n", value);
			//(*a)->value = value;
		else
			return (0);
		skip_spaces(&arg);
	}
    return (1);
}

t_stack *parse_numbers(int argc, char **argv, int start)
{
	t_stack	*stack;

	stack = NULL;
	while (start < argc)
	{
		if (!parse_argument(argv[start], &stack))
		{
			ft_putendl_fd("Error", 2);
			exit(EXIT_FAILURE);
		}
		start++;
	}
	return (stack);
}

/*
5. ¿Cuáles son los pasos de parse_int()?
Suponiendo que parse_argument() ya ha saltado los espacios:
1. Inicializar el acumulador y el signo.
2. Detectar un posible signo.
3. Garantizar que existe al menos un dígito.
4. Recorrer y convertir los dígitos, comprobando el rango.
5. Comprobar que el siguiente carácter es un separador válido o '\0'.
6. Guardar el número convertido en *value.
7. Retornar 1 si todo ha ido bien o 0 si hay un error.8
*/