/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_names.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 16:33:28 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 16:41:04 by pakiki           ###   ########.fr       */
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

char	*big_o(int algo)
{
	if (algo == A_SELECT)
		return ("O(n^2)");
	if (algo == A_LIS)
		return ("O(n)");
	if (algo == A_CHUNK)
		return ("O(n*sqrt(n))");
	return ("O(n log n)");
}
