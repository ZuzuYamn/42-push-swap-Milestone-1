/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_num.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jyammine <jyammine@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 14:57:51 by jyammine          #+#    #+#             */
/*   Updated: 2026/12/13 13:44:40 by jyammine         ###   ########.fr       */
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

int	read_number(const char **cursor, int *out)
{
	long		res;
	int			sign;
	int			digits;

	sign = read_sign(cursor);
	res = 0;
	digits = 0;
	while (**cursor >= '0' && **cursor <= '9')
	{
		res = res * 10 + (*(*cursor)++ - '0');
		if (res > 2147483648)
			return (0);
		digits++;
	}
	res *= sign;
	*out = (int)res;
	if (res < INT_MIN || res > INT_MAX)
		return (0);
	return (digits > 0 && (**cursor == '\0' || is_space(**cursor)));
}

int	parse_string(const char *str, t_input *input)
{
	int			value;
	int			found;

	found = 0;
	while (*str)
	{
		while (is_space(*str))
			str++;
		if (!*str)
			break ;
		if (!read_number(&str, &value))
			return (0);
		input->values[input->count++] = value;
		found = 1;
	}
	return (found);
}
