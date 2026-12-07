/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 20:59:11 by imelkonj          #+#    #+#             */
/*   Updated: 2026/12/07 19:59:38 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

static int	execute_line(t_stack **a, t_stack **b, char *line)
{
	if (!(ft_strcmp(line, "sa\n")))
		sa(a, NULL);
	else if (!(ft_strcmp(line, "sb\n")))
		sb(b, NULL);
	else if (!(ft_strcmp(line, "ss\n")))
		ss(a, b, NULL);
	else if (!(ft_strcmp(line, "pa\n")))
		pa(a, b, NULL);
	else if (!(ft_strcmp(line, "pb\n")))
		pb(a, b, NULL);
	else if (!(ft_strcmp(line, "ra\n")))
		ra(a, NULL);
	else if (!(ft_strcmp(line, "rb\n")))
		rb(b, NULL);
	else if (!(ft_strcmp(line, "rr\n")))
		rr(a, b, NULL);
	else if (!(ft_strcmp(line, "rra\n")))
		rra(a, NULL);
	else if (!(ft_strcmp(line, "rrb\n")))
		rrb(b, NULL);
	else if (!(ft_strcmp(line, "rrr\n")))
		rrr(a, b, NULL);
	else
		return (0);
	return (1);
}

static void	free_stacks(t_stack **a, t_stack **b)
{
	stack_clear(a);
	stack_clear(b);
}

static void	validation_stacks(t_stack *a, t_stack *b)
{
	if (is_sorted(a) && !b)
		ft_putendl_fd("OK", 1);
	else
		ft_putendl_fd("KO", 1);
}

int	main(int argc, char **argv)
{
	t_stack		*a;
	t_stack		*b;
	char		*line;

	if (argc < 2)
		return (0);
	a = parse_numbers(argc, argv, 1);
	b = NULL;
	line = get_next_line(0);
	while (line)
	{
		if (!execute_line(&a, &b, line))
		{
			free(line);
			free_stacks(&a, &b);
			get_next_line(-1);
			handle_error();
		}
		free(line);
		line = get_next_line(0);
	}
	validation_stacks(a, b);
	free_stacks(&a, &b);
	return (0);
}
