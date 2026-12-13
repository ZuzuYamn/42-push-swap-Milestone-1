/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 13:41:28 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/13 15:17:03 by pakiki           ###   ########.fr       */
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
