/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_flags.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 13:45:32 by jyammine          #+#    #+#             */
/*   Updated: 2026/12/22 21:29:53 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_flag(const char *arg)
{
	if (arg[0] == '-' && arg[1] == '-')
		return (1);
	return (0);
}

static int	set_strategy(t_input *input, int strategy)
{
	if (input->strategy_set != 0)
		return (0);
	input->mode = strategy;
	input->strategy_set = 1;
	return (1);
}

int	set_flag(t_input *input, const char *str)
{
	if (str_equal(str, "--simple") == 0)
		return (set_strategy(input, M_SIMPLE));
	if (str_equal(str, "--medium") == 0)
		return (set_strategy(input, M_MEDIUM));
	if (str_equal(str, "--complex") == 0)
		return (set_strategy(input, M_COMPLEX));
	if (str_equal(str, "--adaptive") == 0)
		return (set_strategy(input, M_ADAPTIVE));
	if (str_equal(str, "--bench") == 0)
	{
		input->bench = 1;
		return (1);
	}
	return (0);
}
