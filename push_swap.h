/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:50:32 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/10 19:55:01 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdbool.h>
# include <limits.h>
# include "libft.h"
# include "ft_printf.h"

typedef struct s_stack
{
    int             value;
    int             index;
    int             push_cost;
    bool            above_median;
    bool            cheapest;
    struct s_stack  *next;
    struct s_stack  *prev;
    struct s_stack  *largest_node;
}   s_stack;

#endif