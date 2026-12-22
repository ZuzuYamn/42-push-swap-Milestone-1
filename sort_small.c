/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 15:56:28 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 21:43:01 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_three(t_ps *ps)
{
	int	a;
	int	b;
	int	c;

	a = stack_at(&ps->a, 0);
	b = stack_at(&ps->a, 1);
	c = stack_at(&ps->a, 2);
	if (a > b && b < c && a < c)
		exec_op(ps, SA);
	else if (a > b && b > c)
	{
		exec_op(ps, SA);
		exec_op(ps, RRA);
	}
	else if (a > b && b < c && a > c)
		exec_op(ps, RA);
	else if (a < b && b > c && a < c)
	{
		exec_op(ps, SA);
		exec_op(ps, RA);
	}
	else if (a < b && b > c && a > c)
		exec_op(ps, RRA);
}

void	sort_small(t_ps *ps)
{
	if (ps->a.size <= 1)
		return ;
	if (ps->a.size == 2)
	{
		if (stack_at(&ps->a, 0) > stack_at(&ps->a, 1))
			exec_op(ps, SA);
		return ;
	}
	while (ps->a.size > 3)
	{
		rotate_to_top(ps, 1, min_index(&ps->a));
		exec_op(ps, PB);
	}
	sort_three(ps);
	while (ps->b.size > 0)
		exec_op(ps, PA);
}
