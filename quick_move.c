/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quick_move.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:27:50 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 15:16:51 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_a_location(int loc)
{
	return (loc == TOP_A || loc == BOT_A);
}

static int	is_top_location(int loc)
{
	return (loc == TOP_A || loc == TOP_B);
}

int	peek(t_ps *ps, int loc)
{
	t_stack	*stack;

	if (is_a_location(loc))
		stack = &ps->a;
	else
		stack = &ps->b;
	if (!is_a_location(loc))
		return (stack_at(stack, 0));
	return (stack_at(stack, stack->size - 1));
}

void	move_to(t_ps *ps, int from, int to)
{
	int	from_a;
	int	to_a;

	if (from == to)
		return ;
	from_a = (from == TOP_A || from == BOT_A);
	to_a = (from == TOP_A || from == BOT_A);
	if (from == BOT_A)
		exec_op(ps, RRA);
	else if (from == BOT_B)
		exec_op(ps, RRB);
	if (from_a && !to_a)
		exec_op(ps, PB);
	else if (!from_a && to_a)
		exec_op(ps, PA);
	if (to == BOT_A)
		exec_op(ps, RA);
	else if (to == BOT_B)
		exec_op(ps, RB);
}
