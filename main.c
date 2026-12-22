/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 14:57:43 by jyammine          #+#    #+#             */
/*   Updated: 2026/12/22 21:44:08 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	error_exit(t_input *input)
{
	ft_putstr_fd("Error\n", 2);
	free(input->values);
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
		return (error_exit(&input));
	if (input.count == 0)
	{
		free(input.values);
		return (0);
	}
	if (!ps_init(&ps, &input))
		return (error_exit(&input));
	free(input.values);
	sort_small(&ps);
	print_ops(&ps);
	if (ps.bench)
		print_bench(&ps);
	ps_free(&ps);
	return (0);
}
