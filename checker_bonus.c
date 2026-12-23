/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 15:52:17 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/23 16:11:14 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	match_op(const char *line)
{
	int		op;
	char	*name;
	size_t	len;

	op = 0;
	while (op < OP_COUNT)
	{
		name = op_name(op);
		len = ft_strlen(name);
		if (ft_strncmp(line, name, len) == 0 && line[len] == '\n'
			&& line[len + 1] == '\0')
			return (op);
		op++;
	}
	return (-1);
}

static int	read_and_exec(t_ps *ps)
{
	char	*line;
	int		op;

	line = get_next_line(0);
	while (line)
	{
		op = match_op(line);
		free(line);
		if (op < 0)
		{
			get_next_line(-1);
			return (0);
		}
		exec_op(ps, op);
		line = get_next_line(0);
	}
	return (1);
}

static int	checker_error(t_input *input, t_ps *ps)
{
	ft_putstr_fd("Error\n", 2);
	if (input)
		free(input->values);
	if (ps)
		ps_free(ps);
	return (1);
}

int	main(int argc, char **argv)
{
	t_input	input;
	t_ps	ps;

	if (argc < 2)
		return (0);
	ft_bzero(&input, sizeof(t_input));
	if (!parse_args(argc, argv, &input))
		return (checker_error(&input, NULL));
	if (input.count == 0)
	{
		free(input.values);
		return (0);
	}
	if (!ps_init(&ps, &input))
		return (checker_error(&input, NULL));
	free(input.values);
	if (!read_and_exec(&ps))
		return (checker_error(NULL, &ps));
	if (is_sorted(&ps.a) && ps.b.size == 0)
		ft_putstr_fd("OK\n", 1);
	else
		ft_putstr_fd("KO\n", 1);
	ps_free(&ps);
	return (0);
}
