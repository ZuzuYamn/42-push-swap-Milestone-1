/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quick_split.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:50:55 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/23 16:04:19 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	set_chunk(t_chunk *chunk, int loc, int low, int size)
{
	chunk->loc = loc;
	chunk->low = low;
	chunk->size = size;
}

static int	destination_of(int loc, int kind)
{
	if (loc == TOP_A)
	{
		if (kind == 0)
			return (BOT_B);
		if (kind == 1)
			return (TOP_B);
		return (BOT_A);
	}
	if (loc == BOT_A)
	{
		if (kind == 0)
			return (BOT_B);
		if (kind == 1)
			return (TOP_B);
		return (TOP_A);
	}
	if (kind == 2)
		return (TOP_A);
	if (kind == 1)
		return (BOT_A);
	if (loc == TOP_B)
		return (BOT_B);
	return (TOP_B);
}

static void	init_parts(t_chunk *chunk, t_chunk *parts)
{
	int	s0;
	int	s1;
	int	s2;

	s0 = chunk->size / 3;
	s1 = (chunk->size - s0) / 2;
	s2 = chunk->size - s0 - s1;
	set_chunk(&parts[0], destination_of(chunk->loc, 0), chunk->low, s0);
	set_chunk(&parts[1], destination_of(chunk->loc, 1), chunk->low + s0, s1);
	set_chunk(&parts[2], destination_of(chunk->loc, 2), chunk->low + s0 + s1,
		s2);
}

void	split_chunk(t_ps *ps, t_chunk *chunk, t_chunk *parts)
{
	int	i;
	int	v;

	i = 0;
	init_parts(chunk, parts);
	while (i < chunk->size)
	{
		v = peek(ps, chunk->loc);
		if (v < parts[1].low)
			move_to(ps, chunk->loc, parts[0].loc);
		else if (v < parts[2].low)
			move_to(ps, chunk->loc, parts[1].loc);
		else
			move_to(ps, chunk->loc, parts[2].loc);
		i++;
	}
}
