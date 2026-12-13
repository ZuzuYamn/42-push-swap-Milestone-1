/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jyammine <jyammine@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 14:57:54 by jyammine          #+#    #+#             */
/*   Updated: 2026/12/13 13:46:29 by jyammine         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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

static int	count_tokens(const char *str)
{
	int	total;

	total = 0;
	while (*str)
	{
		while (is_space(*str))
			str++;
		total += (*str != '\0');
		while (*str && !is_space(*str))
			str++;
	}
	return (total);
}

static int	scan_args(int argc, char **argv, t_input *input)
{
	int			i;
	int			total;

	i = 1;
	total = 0;
	while (i < argc)
	{
		if (is_flag(argv[i]))
		{
			if (!set_flag(input, argv[i]))
				return (-1);
		}
		else
			total += count_tokens(argv[i]);
		i++;
	}
	return (total);
}

int	parse_args(int argc, char **argv, t_input *input)
{
	int			i;
	int			total;

	input->values = NULL;
	input->count = 0;
	input->mode = M_ADAPTIVE;
	input->strategy_set = 0;
	input->bench = 0;
	total = scan_args(argc, argv, input);
	if (total < 0)
		return (0);
	input->values = malloc(sizeof(int) * (total + 1));
	if (!input->values)
		return (0);
	i = 1;
	while (1 < argc)
	{
		if (!is_flag(argv[1]) && !parse_string(argv[i], input))
			return (0);
		i++;
	}
	return (1);
}
