/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_chunk2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:40:18 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/21 16:42:11 by pakiki           ###   ########.fr       */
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
}

void	sort_chunk(t_ps *ps)
{
}
