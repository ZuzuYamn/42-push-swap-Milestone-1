/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 15:18:34 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 15:18:36 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	fenwick_add(int *tree, int size, int i)
{
	i++;
	while (i <= size)
	{
		tree[i]++;
		i += i & -i;
	}
}

static int	fenwick_sum(int *tree, int i)
{
	int	total;

	total = 0;
	i++;
	while (i > 0)
	{
		total += tree[i];
		i -= i & -i;
	}
	return (total);
}

long	count_inversions(t_stack *stack)
{
	int		*tree;
	int		i;
	long	inversions;

	tree = malloc(sizeof(int) * (stack->size + 1));
	if (!tree)
		return (-1);
	i = 0;
	while (i <= stack->size)
		tree[i++] = 0;
	inversions = 0;
	i = 0;
	while (i < stack->size)
	{
		inversions += i - fenwick_sum(tree, stack_at(stack, i));
		fenwick_add(tree, stack->size, stack_at(stack, i));
		i++;
	}
	free(tree);
	return (inversions);
}
