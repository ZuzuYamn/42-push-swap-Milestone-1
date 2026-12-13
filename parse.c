/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 14:57:54 by jyammine          #+#    #+#             */
/*   Updated: 2026/12/13 10:17:54 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_flag(const char *arg)
{
	if (arg[0] == '-' && arg[1] == '-')
		return (1);
	return (0);
}

static int	set_strategy(t_input *input, int strategy)
{
	if (input->strategy != 0)
		return (0);
	input->strategy = strategy;
	return (1);
}

static int	set_flag(t_input *input, const char *str)
{
	if (ft_strcmp(str, "--simple") == 0)
		return (set_strategy(input, M_SIMPLE));
	if (ft_strcmp(str, "--medium") == 0)
		return (set_strategy(input, M_MEDIUM));
	if (ft_strcmp(str, "--complex") == 0)
		return (set_strategy(input, M_COMPLEX));
	if (ft_strcmp(str, "--adaptive") == 0)
		return (set_strategy(input, M_ADAPTIVE));
	if (ft_strcmp(str, "--bench") == 0)
	{
		input->bench = 1;
		return (1);
	}
	return (0);
}

static int	error_exit(t_input *input)
{
	if (input && input->values)
	{
		free(input->values);
		input->values = NULL;
	}
	write(2, "Error\n", 6);
	return (1);
}
