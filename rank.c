/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 13:41:28 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/21 14:18:53 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	has_duplicate(int *sorted, int count)
{
	int	i;

	i = 0;
	if (sorted == NULL || count < 2)
		return (0);
	while (i < count - 1)
	{
		if (sorted[i] == sorted[i + 1])
			return (1);
		i++;
	}
	return (0);
}

int	rank_of(int *sorted, int count, int value)
{
	int	low;
	int	high;
	int	mid;

	low = 0;
	high = count;
	if (sorted == NULL || count < 2)
		return (0);
	while (low < high)
	{
		mid = low + (high - low) / 2;
		if (sorted[mid] < value)
			low = mid + 1;
		else
			high = mid;
	}
	return (low);
}

static int	hoare_partition(int *array, int low, int high)
{
	int	pivot;
	int	i;
	int	j;
	int	tmp;

	pivot = array[low + (high - low) / 2];
	i = low - 1;
	j = high + 1;
	while (1)
	{
		while (array[++i] < pivot)
			;
		while (array[--j] > pivot)
			;
		if (i >= j)
			return (j);
		tmp = array[i];
		array[i] = array[j];
		array[j] = tmp;
	}
}

void	quick_sort_int(int *array, int low, int high)
{
	int	pivot;

	while (low < high)
	{
		pivot = hoare_partition(array, low, high);
		if (pivot - low < high - pivot)
		{
			quick_sort_int(array, low, pivot);
			low = pivot + 1;
		}
		else
		{
			quick_sort_int(array, pivot + 1, high);
			high = pivot;
		}
	}
}
