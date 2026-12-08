/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 21:28:33 by imelkonj          #+#    #+#             */
/*   Updated: 2026/12/07 20:59:39 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft.h"
# include <stdlib.h>

/* ************************************************************************** */
/*                                   ENUMS                                    */
/* ************************************************************************** */

typedef enum e_strategy
{
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE,
	NONE
}	t_strategy;

typedef enum e_operation
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR
}	t_operation;

/* ************************************************************************** */
/*                                 STRUCTURES                                 */
/* ************************************************************************** */

typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*prev;
	struct s_stack	*next;
}	t_stack;

typedef struct s_strategy_map
{
	char		*flag;
	t_strategy	strategy;
}	t_strategy_map;

typedef struct s_bench
{
	int			enabled;
	double		disorder;
	t_strategy	executed_strategy;
	int			total_operations;
	int			sa;
	int			sb;
	int			ss;
	int			pa;
	int			pb;
	int			ra;
	int			rb;
	int			rr;
	int			rra;
	int			rrb;
	int			rrr;
}	t_bench;

typedef struct s_options
{
	t_strategy	strategy;
	int			strategy_selected;
	int			start;
	t_bench		bench;
}	t_options;

typedef struct s_greedy
{
	int	rotations_a;
	int	rotations_b;
	int	cost;
}	t_greedy;

typedef struct s_msd
{
	t_stack	**a;
	t_stack	**b;
	t_bench	*stats;
}	t_msd;

/* ************************************************************************** */
/*                            PARSING  (parsing/)                             */
/* ************************************************************************** */

t_options	parse_options(int argc, char **argv);
t_stack		*parse_numbers(int argc, char **argv, int start);
int			parse_int(const char **str, int *value);

/* ************************************************************************** */
/*                              STACK  (stack/)                               */
/* ************************************************************************** */

/* stack_create.c */
t_stack		*stack_new(int value);
void		stack_add_front(t_stack **stack, t_stack *node);
void		stack_add_back(t_stack **stack, t_stack *node);

/* stack_remove.c */
t_stack		*stack_remove_front(t_stack **stack);
void		stack_clear(t_stack **stack);

/* stack_query.c */
int			stack_position(const t_stack *stack, const t_stack *target);
int			stack_contains(const t_stack *stack, int value);
int			stack_size(const t_stack *stack);

/* stack_order.c */
t_stack		*stack_max(t_stack *stack);
t_stack		*stack_min(t_stack *stack);
int			is_sorted(const t_stack *stack);

/* stack_metrics.c */
void		assign_index(t_stack *a);
double		compute_disorder(const t_stack *stack);

/* ************************************************************************** */
/*                         OPERATIONS  (operations/)                          */
/* ************************************************************************** */

/* swap_movements.c */
void		sa(t_stack **a, t_bench *stats);
void		sb(t_stack **b, t_bench *stats);
void		ss(t_stack **a, t_stack **b, t_bench *stats);

/* push_movements.c */
void		pa(t_stack **a, t_stack **b, t_bench *stats);
void		pb(t_stack **a, t_stack **b, t_bench *stats);

/* rotate_movements.c */
void		ra(t_stack **a, t_bench *stats);
void		rb(t_stack **b, t_bench *stats);
void		rr(t_stack **a, t_stack **b, t_bench *stats);

/* reverse_rotate_movements.c */
void		rra(t_stack **a, t_bench *stats);
void		rrb(t_stack **b, t_bench *stats);
void		rrr(t_stack **a, t_stack **b, t_bench *stats);

/* move_to_top.c */
void		move_to_top(t_stack **stack, t_stack *target,
				char stack_id, t_bench *stats);

/* ************************************************************************** */
/*                         STRATEGIES  (strategies/)                          */
/* ************************************************************************** */

/* execute_strategy.c */
void		execute_strategy(t_stack **a, t_stack **b, t_options *opt);

/* adaptive/adaptive.c */
t_strategy	adaptive(t_stack **a, t_stack **b, t_bench *stats);

/* small_sort/small_sort.c */
void		small_sort(t_stack **a, t_stack **b, t_bench *stats);
void		sort_three(t_stack **a, t_bench *stats);

/* simple/simple.c, simple/simple_cost.c */
void		simple(t_stack **a, t_stack **b, t_bench *stats);
t_greedy	get_best_rotation(t_stack *a, t_stack *b,
				t_stack *node_a, t_stack *node_b);

/* medium/medium.c, medium/medium_chunks.c */
void		medium(t_stack **a, t_stack **b, t_bench *stats);
int			get_chunk_size(int size);
int			is_in_chunk(int index, int min, int max);
t_stack		*find_closest(t_stack *a, int min, int max);

/* complex/complex.c, complex/complex_partition.c */
void		complex(t_stack **a, t_stack **b, t_bench *stats);
void		partition_a(t_msd *ctx, int size, int bit, int pending_pushes);
void		partition_b(t_msd *ctx, int size, int bit, int pending_pushes);
void		msd_small_b(t_msd *ctx, int size);

/* ************************************************************************** */
/*                            BENCHMARK  (bench/)                             */
/* ************************************************************************** */

void		print_bench(const t_options *opt);
void		print_operations(const t_bench *stats);

/* ************************************************************************** */
/*                              ERROR  (error/)                               */
/* ************************************************************************** */

void		handle_error(void);

#endif
