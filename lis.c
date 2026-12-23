/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lis.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 15:24:52 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 15:24:53 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	lower_bound(t_ps *ps, int *tail, int len, int value)
{
	int	low;
	int	high;
	int	mid;

	low = 0;
	high = len;
	while (low < high)
	{
		mid = (low + high) / 2;
		if (stack_at(&ps->a, tail[mid]) < value)
			low = mid + 1;
		else
			high = mid;
	}
	return (low);
}

static int	scan_lis(t_ps *ps, int *tail, int *prev)
{
	int	len;
	int	i;
	int	pos;

	len = 0;
	i = 0;
	while (i < ps->count)
	{
		pos = lower_bound(ps, tail, len, stack_at(&ps->a, i));
		prev[i] = -1;
		if (pos > 0)
			prev[i] = tail[pos - 1];
		tail[pos] = i;
		if (pos == len)
			len++;
		i++;
	}
	return (len);
}

int	mark_lis(t_ps *ps, int *keep)
{
	int	*work;
	int	len;
	int	index;

	work = malloc(sizeof(int) * ps->count * 2);
	if (!work)
		return (-1);
	len = scan_lis(ps, work, work + ps->count);
	index = 0;
	while (index < ps->count)
		keep[index++] = 0;
	index = work[len - 1];
	while (index >= 0)
	{
		keep[stack_at(&ps->a, index)] = 1;
		index = work[ps->count + index];
	}
	free(work);
	return (len);
}
