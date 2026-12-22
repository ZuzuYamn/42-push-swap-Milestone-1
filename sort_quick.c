/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_quick.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:48:01 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 15:14:59 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	quick_recursive(t_ps *ps, t_chunk chunk)
{
	t_chunk	parts[3];

	if (chunk.size <= 0)
		return ;
	if (chunk.size <= 3)
	{
		quick_small_chunk(ps, &chunk);
		return ;
	}
	split_chunk(ps, &chunk, parts);
	quick_recursive(ps, parts[2]);
	quick_recursive(ps, parts[1]);
	quick_recursive(ps, parts[0]);
}

void	sort_quick(t_ps *ps)
{
	t_chunk	all;

	set_chunk(&all, TOP_A, 0, ps->a.size);
	quick_recursive(ps, all);
}
