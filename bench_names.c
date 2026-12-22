/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_names.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 16:33:28 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 16:37:09 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

char	*cls_name(int mode)
{
	if (mode == M_ADAPTIVE)
		return ("Adaptive");
	if (mode == M_SIMPLE)
		return ("Simple");
	if (mode == M_MEDIUM)
		return ("Medium");
	return ("Complex");
}
