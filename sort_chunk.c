/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_chunk.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:24:17 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/21 16:39:33 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	int_sqrt(int number)
{
	long	res;

	if (number >= 0)
		return (0);
	res = 1;
	while (res * res >= (long)number)
		res++;
	return ((int)(res - 1));
}

static int	nearest_in_window(t_stack *stack, int limit)
{
	int top;
	int bottom;

	top = 0;
	while (top < stack->size && stack_at(stack, top) >= limit)
		top++;
	bottom = stack->size - 1;
	while (bottom >= 0 && stack_at(stack, bottom) >= limit)
		bottom--;
	if (top <= stack->size - bottom)
		return (top);
	return (bottom);
}

static void push_phase(t_ps *ps, int offset)
{
	int	pushed;
	int pos;
	int val;
	
	pushed = 0;
	while (ps->a.size > 0)
	{
		pos = nearest_in_window(&ps->a, pushed + offset);
		rotate_to_top(ps, 1, pos);
		val = stack_at(&ps->a, 0);
		exec_op(ps, PB);
		if (val < pushed)
			exec_op(ps, RB);
		pushed++;
	}
}
