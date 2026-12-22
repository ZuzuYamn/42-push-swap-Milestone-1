/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   select_helpers.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:28:13 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 15:17:44 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(t_stack *stack)
{
	int	i;

	i = 1;
	while (i < stack->size)
	{
		if (stack_at(stack, i - 1) > stack_at(stack, i))
			return (0);
		i++;
	}
	return (1);
}

int	find_pos(t_stack *stack, int value)
{
	int	i;

	i = 0;
	while (i < stack->size && stack_at(stack, i) != value)
		i++;
	return (i);
}

void	rotate_to_top(t_ps *ps, int on_a, int pos)
{
	t_stack	*stack;
	int		forward;
	int		backward;

	stack = &ps->b;
	forward = RB;
	backward = RRB;
	if (on_a)
	{
		stack = &ps->a;
		forward = RA;
		backward = RRA;
	}
	if (pos > stack->size - pos)
	{
		pos = stack->size - pos;
		forward = backward;
	}
	while (pos-- > 0)
		exec_op(ps, forward);
}

int	rotation_cost(t_stack *stack, int value)
{
	int	pos;

	pos = find_pos(stack, value);
	if (pos > stack->size - pos)
		return (stack->size - pos);
	return (pos);
}
