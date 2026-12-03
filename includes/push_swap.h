/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 21:28:33 by imelkonj          #+#    #+#             */
/*   Updated: 2026/12/03 22:41:23 by felix            ###   ########.fr       */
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

typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*prev;
	struct s_stack	*next;
}	t_stack;

typedef struct s_msd
{
	t_stack **a;
	t_stack **b;
	t_bench *stats;
}	t_msd;

/* ************************************************************************** */
/*                                   PARSING                                  */
/* ************************************************************************** */

t_options	parse_options(int argc, char **argv);
t_stack		*parse_numbers(int argc, char **argv, int start);
int			parse_int(const char **str, int *value);

/* ************************************************************************** */
/*                              STACK MANAGEMENT                              */
/* ************************************************************************** */

t_stack		*stack_new(int value);
t_stack		*stack_remove_front(t_stack **stack);
void		stack_add_front(t_stack **stack, t_stack *node);
void		stack_add_back(t_stack **stack, t_stack *node);
void		stack_clear(t_stack **stack);

/* ************************************************************************** */
/*                                STACK UTILS                                 */
/* ************************************************************************** */

int			stack_size(const t_stack *stack);
int			stack_contains(const t_stack *stack, int value);
int			stack_position(const t_stack *stack, const t_stack *target);
void		assign_index(t_stack *a);
void		move_to_top(t_stack **stack, t_stack *target,
				char stack_id, t_bench *stats);
double		compute_disorder(const t_stack *stack);

/* ************************************************************************** */
/*                                 STRATEGIES                                 */
/* ************************************************************************** */

void		execute_strategy(t_stack **a, t_stack **b, t_options *opt);
void		simple(t_stack **a, t_stack **b, t_bench *stats);
void		medium(t_stack **a, t_stack **b, t_bench *stats);
void		complex(t_stack **a, t_stack **b, t_bench *stats);
t_strategy	adaptive(t_stack **a, t_stack **b, t_bench *stats);

/* ************************************************************************** */
/*                              SWAP OPERATIONS                               */
/* ************************************************************************** */

void		sa(t_stack **a, t_bench *stats);
void		sb(t_stack **b, t_bench *stats);
void		ss(t_stack **a, t_stack **b, t_bench *stats);

/* ************************************************************************** */
/*                              PUSH OPERATIONS                               */
/* ************************************************************************** */

void		pa(t_stack **a, t_stack **b, t_bench *stats);
void		pb(t_stack **a, t_stack **b, t_bench *stats);

/* ************************************************************************** */
/*                             ROTATE OPERATIONS                              */
/* ************************************************************************** */

void		ra(t_stack **a, t_bench *stats);
void		rb(t_stack **b, t_bench *stats);
void		rr(t_stack **a, t_stack **b, t_bench *stats);

/* ************************************************************************** */
/*                         REVERSE ROTATE OPERATIONS                          */
/* ************************************************************************** */

void		rra(t_stack **a, t_bench *stats);
void		rrb(t_stack **b, t_bench *stats);
void		rrr(t_stack **a, t_stack **b, t_bench *stats);

/* ************************************************************************** */
/*                                  BENCHMARK                                 */
/* ************************************************************************** */

void		print_operations(const t_bench *stats);
void		print_bench(const t_options *opt);

/* ************************************************************************** */
/*                               ERROR HANDLING                               */
/* ************************************************************************** */

void		handle_error(void);

/* ************************************************************************** */
/*                                  DEBUGGING                                 */
/* ************************************************************************** */

void		print_stacks(t_stack *a, t_stack *b);


/******************************************************************************/
/*                                    UTILS                                   */
/* ************************************************************************** */

void		partition_a(t_msd *ctx, int size, int bit, int pending_pushes);
void		partition_b(t_msd *ctx, int size, int bit, int pending_pushes);
void		msd_small_b(t_msd *ctx, int size);
int			get_chunk_size(int size);
int			is_in_chunk(int index, int min, int max);
t_stack		*find_closest(t_stack *a, int min, int max);

#endif