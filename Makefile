# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/10 15:25:39 by pakiki            #+#    #+#              #
#    Updated: 2026/12/22 22:19:32 by pakiki           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap
BONUS_NAME	= checker

CC			= cc
CFLAGS		= -Wall -Wextra -Werror

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

SRCS		= disorder.c \
			  init.c \
			  init2.c \
			  lis_plan.c \
			  lis_run.c \
			  lis.c \
			  log.c \
			  main.c \
			  op_name.c \
			  ops.c \
			  output.c \
			  parse_flags.c \
			  parse_num.c \
			  parse.c \
			  quick_easy.c \
			  quick_move.c \
			  quick_split.c \
			  rank.c \
			  select_helpers.c \
			  solve.c \
			  sort_chunk.c \
			  sort_chunk2.c \
			  sort_lis.c \
			  sort_quick.c \
			  sort_select.c \
			  sort_small.c \
			  stack.c \
			  stack2.c \
			  utils.c \
			  bench_names.c \
			  bench.c

BONUS_SRCS	= checker_bonus.c \
			  disorder.c \
			  init.c \
			  init2.c \
			  log.c \
			  op_name.c \
			  ops.c \
			  parse_flags.c \
			  parse_num.c \
			  parse.c \
			  rank.c \
			  select_helpers.c \
			  stack.c \
			  stack2.c \
			  utils.c \
			  get_next_line_utils.c \
			  get_next_line.c
OBJS		= $(SRCS:.c=.o)
BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(LIBFT) -o $(BONUS_NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	rm -f $(OBJS) $(BONUS_OBJS)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all
