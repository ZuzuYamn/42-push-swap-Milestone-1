/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 13:52:01 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/13 15:14:22 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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

static int	init_stacks(t_ps *ps, t_input *input, int *sorted)
{
	if (!stack_init(&ps->a, input->count))
		return (0);
	if (!stack_init(&ps->b, input->count))
		return (0);
	fill_stack(ps, input, sorted);
	return (1);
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

void	ps_free(t_ps *ps)
{
	if (!ps)
		return ;
	free(ps->a.data);
	free(ps->b.data);
	free(ps->history);
	ps->a.data = NULL;
	ps->b.data = NULL;
	ps->history = NULL;
}
