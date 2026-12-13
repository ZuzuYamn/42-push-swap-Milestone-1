/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 14:58:01 by jyammine          #+#    #+#             */
/*   Updated: 2026/12/13 12:18:16 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	do_swap(t_ps *ps, int op)
{
	if (op == SA || op == SS)
		stack_swap(&ps->a);
	if (op == SB || op == SS)
		stack_swap(&ps->b);
}

static void	do_push(t_ps *ps, int op)
{
	int	value;

	if (op == PA && (ps->b.size > 0))
	{
		value = stack_pop_front(&ps->b);
		stack_push_front(&ps->a, value);
	}
	if (op == PB && (ps->a.size > 0))
	{
		value = stack_pop_front(&ps->a);
		stack_push_front(&ps->b, value);
	}
}

static void do_rot(t_ps *ps, int op)
{
	if (op == RA || op == RR)
		stack_rotate(&ps->a);
	if (op == RB || op == RR)
		stack_rotate(&ps->b);
	if (op == RRA || op == RRR)
		stack_reverse_rotate(&ps->a);
	if (op == RRB || op == RRR)
		stack_reverse_rotate(&ps->b);
}

void	exec_op(t_ps *ps, int op)
{
	if (op <= SS)
		do_swap(ps, op);
	else if (op <= PB)
		do_push(ps, op);
	else
		do_rot(ps, op);
	log_op(ps, op);
}/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jyammine <jyammine@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 14:58:01 by jyammine          #+#    #+#             */
/*   Updated: 2026/12/13 11:55:34 by jyammine         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	do_swap(t_ps *ps, int op)
{
	if (op == SA || op == SS)
		stack_swap(&ps->a);
	if (op == SB || op == SS)
		stack_swap(&ps->b);
}

static void	do_push(t_ps *ps, int op)
{
	int	value;

	if (op == PA && (ps->b.size > 0))
	{
		value = stack_pop_front(&ps->b);
		stack_push_front(&ps->a, value);
	}
	if (op == PB && (ps->a.size > 0))
	{
		value = stack_pop_front(&ps->a);
		stack_push_front(&ps->b, value);
	}
}

static void do_rot(t_ps *ps, int op)
{
	if (op == RA || op == RR)
		stack_rotate(&ps->a);
	if (op == RB || op == RR)
		stack_rotate(&ps->b);
	if (op == RRA || op == RRR)
		stack_reverse_rotate(&ps->a);
	if (op == RRB || op == RRR)
		stack_reverse_rotate(&ps->b);
}

void	exec_op(t_ps *ps, int op)
{
	if (op <= SS)
		do_swap(ps, op);
	else if (op <= PB)
		do_push(ps, op);
	else
		do_rot(ps, op);
	log_op(ps, op);
}
