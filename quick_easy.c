/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quick_easy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:52:04 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 15:06:23 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_top_three(t_ps *ps)
{
	if (stack_at(&ps->a, 0) > stack_at(&ps->a, 1))
		exec_op(ps, SA);
	if (stack_at(&ps->a, 1) > stack_at(&ps->a, 2))
	{
		exec_op(ps, PB);
		exec_op(ps, SA);
		exec_op(ps, PA);
		if (stack_at(&ps->a, 0) > stack_at(&ps->a, 1))
			exec_op(ps, SA);
	}
}

void	quick_small_chunk(t_ps *ps, t_chunk *chunk)
{
	int i;

    if (chunk->loc != TOP_A)
    {
        i = 0;
        while (i < chunk->size)
        {
            move_to(ps, chunk->loc, TOP_A);
            i++;
        }
        if (chunk->size == 2 && stack_at(&ps->a, 0) > stack_at(&ps->a, 1))
            exec_op(ps, SA);
        else if (chunk->size == 3)
            sort_top_three(ps);
    }
}
