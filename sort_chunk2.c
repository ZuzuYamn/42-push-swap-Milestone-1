/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_chunk2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:40:18 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 21:16:39 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	second_is_closer(t_ps *ps, int want)
{
	if (want <= 0)
		return (0);
	return (rotation_cost(&ps->b, want - 1) < rotation_cost(&ps->b, want));
}

static void	pull_phase(t_ps *ps)
{
	int	want;

	want = ps->b.size - 1;
	while (want >= 0)
	{
		if (second_is_closer(ps, want))
		{
			rotate_to_top(ps, 0, find_pos(&ps->b, want - 1));
			exec_op(ps, PA);
			rotate_to_top(ps, 0, find_pos(&ps->b, want));
			exec_op(ps, PA);
			exec_op(ps, SA);
			want -= 2;
		}
		else
		{
			rotate_to_top(ps, 0, find_pos(&ps->b, want));
			exec_op(ps, PA);
			want--;
		}
	}
}

void	sort_chunk(t_ps *ps)
{
	int	offset;

	offset = (int_sqrt(ps->a.size * 2)) / 3;
	if (offset < 1)
		offset = 1;
	push_phase(ps, offset);
	pull_phase(ps);
}
