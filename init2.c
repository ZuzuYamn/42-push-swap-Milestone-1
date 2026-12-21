/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 14:07:06 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/21 14:08:29 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	fill_stack(t_ps *ps, t_input *input, int *sorted)
{
	int	i;
	int	rank;

	i = 0;
	while (i < input->count)
	{
		rank = rank_of(sorted, input->count, input->values[i]);
		stack_push_back(&ps->a, rank);
		i++;
	}
}

static void	init_fields(t_ps *ps, t_input *input)
{
	ps->a.data = NULL;
	ps->b.data = NULL;
	ps->history = NULL;
	ps->len = 0;
	ps->capacity = 0;
	ps->count = input->count;
	ps->mode = input->mode;
	ps->bench = input->bench;
	ps->algo = A_LIS;
	ps->pairs = (long)input->count * (input->count - 1) / 2;
}

static int	init_stacks(t_ps *ps, t_input *input, int *sorted)
{
	if (!stack_init(&ps->a, input->count))
		return (0);
	if (!stack_init(&ps->b, input->count))
		return (0);
	fill_stack(ps, input, sorted);
	return (1);
}

static int	*copy_and_sort(t_input *input)
{
	int	*sorted;
	int	i;

	sorted = malloc(sizeof(int) * input->count);
	if (!sorted)
		return (NULL);
	i = 0;
	while (i < input->count)
	{
		sorted[i] = input->values[i];
		i++;
	}
	quick_sort_int(sorted, 0, input->count - 1);
	if (has_duplicate(sorted, input->count))
	{
		free(sorted);
		return (NULL);
	}
	return (sorted);
}

int	ps_init(t_ps *ps, t_input *input)
{
	int	*sorted;

	init_fields(ps, input);
	sorted = copy_and_sort(input);
	if (!sorted)
		return (0);
	if (!init_stacks(ps, input, sorted))
	{
		free(sorted);
		ps_free(ps);
		return (0);
	}
	free(sorted);
	ps->inversions = count_inversions(&ps->a);
	if (ps->inversions < 0)
	{
		ps_free(ps);
		return (0);
	}
	return (1);
}
