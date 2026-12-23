/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 16:17:53 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/23 15:53:26 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	put_disorder(t_ps *ps)
{
	long	scaled;

	if (ps->pairs == 0)
		scaled = 0;
	else
		scaled = (ps->inversions * 10000 + ps->pairs / 2) / ps->pairs;
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(scaled / 100, 2);
	ft_putstr_fd(".", 2);
	if (scaled % 100 < 10)
		ft_putstr_fd("0", 2);
	ft_putnbr_fd(scaled % 100, 2);
	ft_putstr_fd("%\n", 2);
}

void	put_count(int op, long number, char *separator)
{
	ft_putstr_fd(op_name(op), 2);
	ft_putstr_fd(": ", 2);
	ft_putnbr_fd(number, 2);
	ft_putstr_fd(separator, 2);
}

static void	put_strategy(t_ps *ps)
{
	ft_putstr_fd("[bench] strategy: ", 2);
	ft_putstr_fd(cls_name(ps->mode), 2);
	ft_putstr_fd(" / ", 2);
	ft_putstr_fd(big_o(ps->algo), 2);
	ft_putstr_fd("\n", 2);
}

static void	print_counts(long *counts)
{
	int		k;
	char	*separator;

	k = 0;
	ft_putstr_fd("[bench] ", 2);
	while (k < OP_COUNT)
	{
		separator = " ";
		if (k == PB)
			separator = "\n[bench] ";
		if (k == RRR)
			separator = "\n";
		put_count(k, counts[k], separator);
		k++;
	}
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
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd((long)ps->len, 2);
	ft_putstr_fd("\n", 2);
	print_counts(counts);
}
