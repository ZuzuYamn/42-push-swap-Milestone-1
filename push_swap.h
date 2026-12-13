/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jyammine <jyammine@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 19:50:32 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/13 13:04:37 by jyammine         ###   ########.fr       */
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

int					stack_init(t_stack *stack, int capacity);
int					stack_at(t_stack *stack, int i);
void				stack_push_front(t_stack *stack, int value);
int					stack_pop_front(t_stack *stack);
void				stack_push_back(t_stack *stack, int value);
int					stack_pop_back(t_stack *stack);
void				stack_rotate(t_stack *stack);
void				stack_reverse_rotate(t_stack *stack);
void				stack_swap(t_stack *stack);

static void			do_swap(t_ps *ps, int op);
static void			do_push(t_ps *ps, int op);
static void			do_rot(t_ps *ps, int op);
void				exec_op(t_ps *ps, int op);
void				log_op(t_ps *ps, int op);
char				*op_name(int op);
static char			*name_low(int op);
static int			fuse_ops(int prev, int cur);
static int			inverse_op(int op);
static void			log_grow(t_ps *ps);

int					is_space(char chr);
static int			read_sign(const char **cursor);
int					read_number(const char **cursor, int *out);
int					parse_string(const char *str, t_input *input);
static int			is_flag(const char *arg);
static int			set_strategy(t_input *input, int strategy);
static int			set_flag(t_input *input, const char *str);
static int			count_tokens(const char *str);
static int 			scan_args(int argc, char **argv, t_input *input);
static int			parse_args(int argc, char **argv, t_input *input);
static int			error_exit(t_input *input);

static int			hoare_partition(int *array, int low, int high);
void				quick_sort_int(int *array, int low, int high);
int					has_duplicate(int *sorted, int count);
int					rank_of(int *sorted, int count, int value);

static void			init_fields(t_ps *ps, t_input *input);
static void			fill_stack(t_ps *ps, t_input *input, int *sorted);
int					ps_init(t_ps *ps, t_input *input);
void				ps_free(t_ps *ps);

static void			write_all(const char *buf, size_t len);
void				print_ops(t_ps *ps);

static void			fenwick_add(int *tree, int size, int i);
static int			fenwick_sum(int *tree, int i);
long				count_inversions(t_stack *stack);

static int			pick_algo(t_ps *ps);
void				solve(t_ps *ps);

int					is_sorted(t_stack *stack);
int					find_pos(t_stack *stack, int value);
void				rotate_to_top(t_ps *ps, int on_a, int pos);
int					rotation_cost(t_stack *stack, int value);
void				sort_select(t_ps *ps);

static void			sort_three(t_ps *ps);
void				sort_small(t_ps *ps);

static int			inverse_op(int op);
static int			fuse_ops(int previous, int current);
static void			log_grow(t_ps *ps);

int					int_sqrt(int number);
static int			nearest_in_window(t_stack *stack, int limit);
static void			push_phase(t_ps *ps, int offset);
static int			second_is_closer(t_ps *ps, int want);
static void			pull_phase(t_ps *ps);
void				sort_chunk(t_ps *ps);

static int			is_a_location(int loc);
static int			is_top_location(int loc);
int					peek(t_ps *ps, int loc);
void				move_to(t_ps *ps, int from, int to);
void				set_chunk(t_chunk *chunk, int loc, int low, int size);
static int			destination_of(int loc, int kind);
static void 		init_parts(t_chunk *chunk, t_chunk *parts);
void				split_chunk(t_ps *ps, t_chunk *chunk, t_chunk *parts);
static void			sort_top_three(t_ps *ps);
void				quick_small_chunk(t_ps *ps, t_chunk *chunk);
static void			quick_recursive(t_ps *ps, t_chunk chunk);
void				sort_quick(t_ps *ps);

static int			lower_bound(t_ps *ps, int *tail, int len, int value);
static int 			scan_lis(t_ps *ps, int *tail, int *prev);
int					mark_lis(t_ps *ps, int *keep);
static void			push_non_lis(t_ps *ps, int *keep, int to_push);
static int			max_int(int first, int second);
int					min_index(t_stack *stack);
static int			target_index(t_stack *stack, int min_pos, int value);
static void			compute_plan(t_plan *plan, int a_size, int b_size);
void				find_best_plan(t_ps *ps, t_plan *best);
static void			repeat_op(t_ps *ps, int op, int count);
static void			rotate_both(t_ps *ps, int a_steps, int b_steps, int reverse);
void				execute_plan(t_ps *ps, t_plan *plan);
static void			insert_all(t_ps *ps);
void				sort_lis(t_ps *ps);

static void			put_disorder(t_ps *ps);
static void			put_strategy(t_ps *ps);
static void			put_count(int op, long number, char *separator);
static void			print_counts(long *counts);
void				print_bench(t_ps *ps);
char				*cls_name(int mode);
char				*big_o(int algo);
void				put_str(int fd, const char *str);
void				put_nbr(int fd, long number);
int					str_equal(const char *first, const char *second);
void				fatal_error(t_ps *ps);

#endif
