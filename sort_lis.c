/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_lis.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: login1 <login1@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 12:00:00 by login1            #+#    #+#             */
/*   Updated: 2026/12/11 12:00:00 by login1           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_non_lis(t_ps *ps, int *keep, int to_push)
{
	while (to_push > 0)
	{
		if (keep[stack_at(&ps->a, 0)])
			exec_op(ps, RA);
		else
		{
			exec_op(ps, PB);
			to_push--;
		}
	}
}

static void	insert_all(t_ps *ps)
{
	t_plan	best;

	while (ps->b.size > 0)
	{
		find_best_plan(ps, &best);
		execute_plan(ps, &best);
	}
}

void	sort_lis(t_ps *ps)
{
	int	*keep;
	int	len;

	keep = malloc(sizeof(int) * ps->count);
	if (!keep)
		fatal_error(ps);
	len = mark_lis(ps, keep);
	if (len < 0)
	{
		free(keep);
		fatal_error(ps);
	}
	push_non_lis(ps, keep, ps->count - len);
	free(keep);
	insert_all(ps);
	rotate_to_top(ps, 1, find_pos(&ps->a, 0));
}
