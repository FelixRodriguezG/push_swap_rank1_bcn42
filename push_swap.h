/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 21:28:33 by imelkonj          #+#    #+#             */
/*   Updated: 2026/11/29 00:23:28 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
#define PUSH_SWAP_H

#include "libft.h"

typedef enum e_strategy
{
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE
} t_strategy;

typedef struct s_strategy_map
{
	char *flag;
	t_strategy strategy;
} t_strategy_map;

typedef struct s_options
{
	int bench;
	int strategy_selected;
	t_strategy strategy;
	int start;
} t_options;

typedef struct s_stack
{
	int value;
	struct s_stack *prev;
	struct s_stack *next;

} t_stack;

void		stack_add_back(t_stack **stack, t_stack *node);
void		stack_clear(t_stack **stack);
int 		stack_contains(const t_stack *stack, int value);
t_stack		*stack_new(int value);
t_stack 	*parse_numbers(int argc, char **argv, int start);
t_options 	parse_options(int argc, char **argv);

#endif
