/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   solve.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 14:06:03 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/21 14:45:15 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	pick_algo(t_ps *ps)
{
	double	disorder;

	if (ps->mode == M_SIMPLE)
		return (A_SELECT);
	else if (ps->mode == M_MEDIUM)
		return (A_CHUNK);
	else if (ps->mode == M_COMPLEX)
		return (A_QUICK);
	else if (ps->pairs == 0)
		return (A_LIS);
	disorder = (double)ps->inversions / (double)ps->pairs;
	if (disorder < 0.2)
		return (A_LIS);
	if (disorder < 0.5)
		return (A_CHUNK);
	return (A_QUICK);
}

void	solve(t_ps *ps)
{
	ps->algo = pick_algo(ps);
	if (is_sorted(&ps->a))
		return ;
	if (ps->mode == M_ADAPTIVE && ps->a.size <= 5)
	{
		sort_small(ps);
		return ;
	}
	if (ps->algo == A_SELECT)
		sort_select(ps);
	else if (ps-> algo == A_CHUNK)
		sort_chunk(ps);
	else if (ps-> algo == A_LIS)
		sort_lis(ps);
	else
		sort_quick(ps);
}
