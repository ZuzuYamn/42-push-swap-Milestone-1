/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 13:52:01 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/13 15:14:22 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ps_free(t_ps *ps)
{
	if (!ps)
		return ;
	free(ps->a.data);
	free(ps->b.data);
	free(ps->history);
	ps->a.data = NULL;
	ps->b.data = NULL;
	ps->history = NULL;
}
