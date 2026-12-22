# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/10 15:25:39 by pakiki            #+#    #+#              #
#    Updated: 2026/12/22 21:41:48 by pakiki           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap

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

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	rm -f $(OBJS)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re: fclean all
