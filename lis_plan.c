/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lis_plan.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 15:24:45 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 15:24:46 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	max_int(int first, int second)
{
	if (first > second)
		return (first);
	return (second);
}

/*
** Index of the smallest element of a stack.
*/
int	min_index(t_stack *stack)
{
	int	i;
	int	min_pos;

	min_pos = 0;
	i = 1;
	while (i < stack->size)
	{
		if (stack_at(stack, i) < stack_at(stack, min_pos))
			min_pos = i;
		i++;
	}
	return (min_pos);
}

/*
** Index in a (cyclically sorted) of the smallest value above `value`.
*/
static int	target_index(t_stack *stack, int min_pos, int value)
{
	int	low;
	int	high;
	int	mid;

	low = 0;
	high = stack->size;
	while (low < high)
	{
		mid = (low + high) / 2;
		if (stack_at(stack, (min_pos + mid) % stack->size) > value)
			high = mid;
		else
			low = mid + 1;
	}
	return ((min_pos + low) % stack->size);
}

/*
** Picks the cheapest of rr, rrr, ra+rrb, rra+rb to align a and b.
*/
static void	compute_plan(t_plan *plan, int a_size, int b_size)
{
	int	costs[4];
	int	i;

	costs[0] = max_int(plan->a_index, plan->b_index);
	costs[1] = max_int((a_size - plan->a_index) % a_size,
			(b_size - plan->b_index) % b_size);
	costs[2] = plan->a_index + (b_size - plan->b_index) % b_size;
	costs[3] = (a_size - plan->a_index) % a_size + plan->b_index;
	plan->mode = 0;
	plan->cost = costs[0];
	i = 1;
	while (i < 4)
	{
		if (costs[i] < plan->cost)
		{
			plan->cost = costs[i];
			plan->mode = i;
		}
		i++;
	}
}

/*
** Evaluates every element of b and keeps the cheapest insertion.
*/
void	find_best_plan(t_ps *ps, t_plan *best)
{
	t_plan	current;
	int		min_pos;
	int		j;

	min_pos = min_index(&ps->a);
	best->cost = INT_MAX;
	j = 0;
	while (j < ps->b.size)
	{
		current.b_index = j;
		current.a_index = target_index(&ps->a, min_pos,
				stack_at(&ps->b, j));
		compute_plan(&current, ps->a.size, ps->b.size);
		if (current.cost < best->cost)
			*best = current;
		j++;
	}
}
