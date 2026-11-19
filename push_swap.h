/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imelkonj <imelkonj@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 21:28:33 by imelkonj          #+#    #+#             */
/*   Updated: 2026/11/18 21:10:52 by imelkonj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft.h"

typedef enum e_strategy
{
    SIMPLE,
    MEDIUM,
    COMPLEX,
    ADAPTIVE
}   t_strategy;

typedef struct s_strategy_map
{
    char        *flag;
    t_strategy  strategy;
}   t_strategy_map;

typedef struct s_options
{
    int         bench;
    int	strategy_selected;
    t_strategy  strategy;
    int         start;
}   t_options;

t_options	parse_options(int argc, char **argv);

#endif
