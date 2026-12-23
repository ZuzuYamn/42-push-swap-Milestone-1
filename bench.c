/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 16:17:53 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 21:32:14 by pakiki           ###   ########.fr       */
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
	ft_putnbr_fd(scaled / 100, 2);
	ft_putstr_fd(".", 2);
	if (scaled % 100 < 10)
		ft_putstr_fd("0", 2);
	ft_putnbr_fd(scaled % 100, 2);
	ft_putstr_fd("%", 2);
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
	put_str(2, "[bench] strategy: ");
	put_str(2, cls_name(ps->mode));
	put_str(2, " / ");
	put_str(2, big_o(ps->algo));
	put_str(2, "\n");
}

static void	print_counts(long *counts)
{
	int		k;
	char	*separator;

	k = 0;
	put_str(2, "[bench] ");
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