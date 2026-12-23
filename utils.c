/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 16:00:33 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 21:26:25 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	fatal_error(t_ps *ps)
{
	ft_putstr_fd("Error\n", 2);
	ps_free(ps);
	exit(1);
}

int	str_equal(const char *first, const char *second)
{
	size_t	i;

	i = 0;
	while (first[i] && first[i] == second[i])
		i++;
	return (first[i] == second[i]);
}

void	print_bench(t_ps *ps)
{
	long	counts[OP_COUNT];
	size_t	i;
	int		k;

	k = 0;
	while (k < OP_COUNT)
	{
		counts[k] = 0;
		k++;
	}
	i = 0;
	while (i < ps->len)
	{
		counts[ps->history[i]]++;
		i++;
	}
	put_disorder(ps);
	put_strategy(ps);
	put_str(2, "[bench] total_ops: ");
	put_nbr(2, (long)ps->len);
	put_str(2, "\n");
	print_counts(counts);
}
