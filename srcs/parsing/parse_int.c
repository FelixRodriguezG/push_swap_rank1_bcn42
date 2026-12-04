/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_int.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:11:26 by felix             #+#    #+#             */
/*   Updated: 2026/12/04 16:07:09 by felixrod         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_int_limit(long res)
{
	return (res > INT_MAX || res < INT_MIN);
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

int	parse_int(const char **str, int *value)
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
