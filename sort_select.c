/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_select.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:28:25 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 13:28:26 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_select(t_ps *ps)
{
	while (!is_sorted(&ps->a))
	{
		rotate_to_top(ps, 1, find_pos(&ps->a, ps->b.size));
		exec_op(ps, PB);
	}
	while (ps->b.size > 0)
		exec_op(ps, PA);
}
