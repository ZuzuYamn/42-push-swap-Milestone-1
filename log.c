/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 14:57:56 by jyammine          #+#    #+#             */
/*   Updated: 2026/12/13 09:57:46 by pakiki           ###   ########.fr       */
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
