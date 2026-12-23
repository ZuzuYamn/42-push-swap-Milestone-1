/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lis_run.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 15:24:48 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 15:24:49 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Executes `op` `count` times.
*/
static void	repeat_op(t_ps *ps, int op, int count)
{
	while (count-- > 0)
		exec_op(ps, op);
}

/*
** Rotates both stacks together (rr or rrr), then finishes the longer one.
*/
static void	rotate_both(t_ps *ps, int a_steps, int b_steps, int reverse)
{
	int	both;

	both = RR + 3 * reverse;
	while (a_steps > 0 && b_steps > 0)
	{
		exec_op(ps, both);
		a_steps--;
		b_steps--;
	}
	repeat_op(ps, RA + 3 * reverse, a_steps);
	repeat_op(ps, RB + 3 * reverse, b_steps);
}

/*
** Aligns a and b as planned, then pushes the element of b onto a.
*/
void	execute_plan(t_ps *ps, t_plan *plan)
{
	int	a_back;
	int	b_back;

	a_back = (ps->a.size - plan->a_index) % ps->a.size;
	b_back = (ps->b.size - plan->b_index) % ps->b.size;
	if (plan->mode == 0)
		rotate_both(ps, plan->a_index, plan->b_index, 0);
	else if (plan->mode == 1)
		rotate_both(ps, a_back, b_back, 1);
	else if (plan->mode == 2)
	{
		repeat_op(ps, RA, plan->a_index);
		repeat_op(ps, RRB, b_back);
	}
	else
	{
		repeat_op(ps, RRA, a_back);
		repeat_op(ps, RB, plan->b_index);
	}
	exec_op(ps, PA);
}
