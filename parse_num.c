/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_num.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 14:57:51 by jyammine          #+#    #+#             */
/*   Updated: 2026/12/13 10:04:52 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_space(char chr)
{
	if (chr == ' ' || chr == '\t' || chr == '\n'
		|| chr == '\v' || chr == '\f' || chr == '\r')
		return (1);
	return (0);
}

static int	read_sign(const char **cursor)
{
	int	sign;
	sign = 1;
	if (**cursor == '-' || **cursor == '+')
	{
		if (**cursor == '-')
			sign = -1;
		(*cursor)++;
	}
	return (sign);
}
