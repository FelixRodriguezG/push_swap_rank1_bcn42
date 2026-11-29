/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_numbers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:17:42 by felix             #+#    #+#             */
/*   Updated: 2026/11/29 12:57:56 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_int_limit(long res)
{
	return (res > INT_MAX || res < INT_MIN);
}

static void	skip_spaces(const char **str)
{
	while (**str == ' ' || **str == '\t')
		(*str)++;
}

static int	parse_sign(const char **str)
{
	int	sign;

	sign = 1;
	if (**str == '-' || **str == '+')
	{
		if (**str == '-')
			sign = -1;
		(*str)++;
	}
	return (sign);
}

static int	parse_int(const char **str, int *value)
{
	long	result;
	int		sign;

	sign = parse_sign(str);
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
	if (**str != '\0' && **str != ' ' && **str != '\t')
		return (0);
	*value = (int)(result * sign);
	return (1);
}

static int	parse_argument(const char *arg, t_stack **stack)
{
	int		value;
	t_stack	*node;

	if (!arg)
		return (0);
	skip_spaces(&arg);
	if (!*arg)
		return (0);
	while (*arg)
	{
		if (!parse_int(&arg, &value))
			return (0);
		if (stack_contains(*stack, value))
			return (0);
		node = stack_new(value);
		if (!node)
			return (0);
		stack_add_back(stack, node);
		skip_spaces(&arg);
	}
	return (1);
}

t_stack	*parse_numbers(int argc, char **argv, int start)
{
	t_stack	*stack;

	stack = NULL;
	while (start < argc)
	{
		if (!parse_argument(argv[start], &stack))
		{
			stack_clear(&stack);
			ft_putendl_fd("Error", 2);
			exit(EXIT_FAILURE);
		}
		start++;
	}
	return (stack);
}
