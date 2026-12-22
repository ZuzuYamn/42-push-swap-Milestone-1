/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:50:32 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 22:20:15 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>
# include "libft/libft.h"
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

char	*get_next_line(int fd);
char	*ft_strchr(const char *s, int c);
size_t	ft_strlen(const char *str);
char	*ft_nstrjoin(char *s1, char const *s2);
char	*trim_buf(char *buf);
char	*dup_from_index(char *buf, size_t start);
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

int					stack_init(t_stack *stack, int capacity);
int					stack_at(t_stack *stack, int i);
void				stack_push_front(t_stack *stack, int value);
int					stack_pop_front(t_stack *stack);
void				stack_push_back(t_stack *stack, int value);
int					stack_pop_back(t_stack *stack);
void				stack_rotate(t_stack *stack);
void				stack_reverse_rotate(t_stack *stack);
void				stack_swap(t_stack *stack);
int					is_flag(const char *arg);
int					set_flag(t_input *input, const char *str);
void				exec_op(t_ps *ps, int op);
void				log_op(t_ps *ps, int op);
char				*op_name(int op);
void				push_phase(t_ps *ps, int offset);
int					is_space(char chr);
int					read_number(const char **cursor, int *out);
int					parse_string(const char *str, t_input *input);
int					parse_args(int argc, char **argv, t_input *input);
void				put_disorder(t_ps *ps);
void				quick_sort_int(int *array, int low, int high);
int					has_duplicate(int *sorted, int count);
int					rank_of(int *sorted, int count, int value);
void				put_count(int op, long number, char *separator);
int					ps_init(t_ps *ps, t_input *input);
void				ps_free(t_ps *ps);

void				print_ops(t_ps *ps);

long				count_inversions(t_stack *stack);

void				sort_small(t_ps *ps);

int					is_sorted(t_stack *stack);
int					find_pos(t_stack *stack, int value);
void				rotate_to_top(t_ps *ps, int on_a, int pos);
int					rotation_cost(t_stack *stack, int value);
void				sort_select(t_ps *ps);

void				sort_small(t_ps *ps);

int					int_sqrt(int number);
void				sort_chunk(t_ps *ps);

int					peek(t_ps *ps, int loc);
void				move_to(t_ps *ps, int from, int to);
void				set_chunk(t_chunk *chunk, int loc, int low, int size);
void				split_chunk(t_ps *ps, t_chunk *chunk, t_chunk *parts);
void				quick_small_chunk(t_ps *ps, t_chunk *chunk);
void				sort_quick(t_ps *ps);

int					mark_lis(t_ps *ps, int *keep);
int					min_index(t_stack *stack);
void				find_best_plan(t_ps *ps, t_plan *best);
void				execute_plan(t_ps *ps, t_plan *plan);
void				sort_lis(t_ps *ps);

void				print_bench(t_ps *ps);
char				*cls_name(int mode);
char				*big_o(int algo);
void				put_str(int fd, const char *str);
void				put_nbr(int fd, long number);
int					str_equal(const char *first, const char *second);
void				fatal_error(t_ps *ps);

#endif
