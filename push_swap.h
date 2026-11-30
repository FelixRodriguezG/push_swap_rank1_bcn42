/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 21:28:33 by imelkonj          #+#    #+#             */
/*   Updated: 2026/11/30 20:38:27 by felix            ###   ########.fr       */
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
	char		*flag;
	t_strategy	strategy;
} t_strategy_map;

typedef struct s_options
{
	int			bench;
	int			strategy_selected;
	t_strategy	strategy;
	int			start;
} t_options;

typedef struct s_stack
{
	int 			value;
	int				index;
	struct s_stack	*prev;
	struct s_stack	*next;

} t_stack;

// Stack instructions
t_stack		*stack_new(int value);
t_stack		*stack_remove_front(t_stack **stack);
void    	assign_index(t_stack *a);
void		stack_add_front(t_stack **stack, t_stack *node);
void		stack_add_back(t_stack **stack, t_stack *node);
void 		move_to_top(t_stack **stack, t_stack *target, char stack_id);
void		stack_clear(t_stack **stack);
int 		stack_contains(const t_stack *stack, int value);
int			stack_position(const t_stack *stack, const t_stack *target);
int			stack_size(const t_stack *stack);

// Parsing
t_options 	parse_options(int argc, char **argv);
t_stack 	*parse_numbers(int argc, char **argv, int start);
int			parse_int(const char **str, int *value);

// Execute strategy
void		execute_strategy(t_stack **a, t_stack **b,
			t_strategy strategy, double disorder);

// Disorder
double		compute_disorder(const t_stack *stack);

// Algoritms
void		simple(t_stack **a, t_stack **b);
void		medium(t_stack **a, t_stack **b);
void		adaptive(t_stack **a, t_stack **b, double disorder);

// All movements
// ----	push movements
void		pa(t_stack **a, t_stack **b);
void		pb(t_stack **a, t_stack **b);
// ----	swap movements
void		sa(t_stack **a);
void		sb(t_stack **b);
void		ss(t_stack **a, t_stack **b);
// ---- rotate movements
void		ra(t_stack **a);
void		rb(t_stack **b);
void		rr(t_stack **a, t_stack **b);
// ---- reverse rotate 
void		rra(t_stack **a);
void		rrb(t_stack **b);
void		rrr(t_stack **a, t_stack **b);

//debuging
void 		evaluate_movements(t_stack *a, t_stack *b);
void		print_stacks(t_stack *a, t_stack *b);
#endif

