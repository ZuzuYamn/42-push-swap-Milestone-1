/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jyammine <jyammine@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:50:32 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/12 15:29:03 by jyammine         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

enum e_op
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
	RRR,
	OP_COUNT
};

enum e_mode
{
	M_ADAPTIVE,
	M_SIMPLE,
	M_MEDIUM,
	M_COMPLEX
};

enum e_algo
{
	A_SELECT,
	A_LIS,
	A_CHUNK,
	A_QUICK,
};

enum e_loc
{
	TOP_A,
	BOT_A,
	TOP_B,
	BOT_B
};

typedef struct s_stack
{
	int				*data;
	int				capacity;
	int				head;
	int				size;
}	t_stack;

typedef struct s_input
{
	int				*values;
	int				count;
	int				mode;
	int				strategy_set;
	int				bench;
}	t_input;

typedef struct s_ps
{
	t_stack			a;
	t_stack			b;
	unsigned char	*history;
	size_t			len;
	size_t			capacity;
	long			inversions;
	long			pairs;
	int				count;
	int				mode;
	int				algo;
	int				bench;
}	t_ps;

typedef struct s_chunk
{
	int				loc;
	int				low;
	int				size;
}	t_chunk;

typedef struct s_plan
{
	int				a_index;
	int				b_index;
	int				mode;
	int				cost;
}	t_plan;

int					stack_at(t_stack *stack, int i);
int					stack_pop_front(t_stack *stack);
int					stack_pop_back(t_stack *stack);
void				stack_rotate(t_stack *stack);
void				stack_reverse_rotate(t_stack *stack);

#endif