/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 16:17:53 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 21:19:01 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	put_disorder(t_ps *ps)
{
	long	scaled;

	if (ps->pairs == 0)
		scaled = 0;
	else
		scaled = (ps->inversions * 10000 + ps->pairs / 2) / ps->pairs;
	ft_putnbr_fd(2, scaled / 100);
	ft_putstr_fd(2, ".");
	if (scaled % 100 < 10)
		ft_putstr_fd(2, "0");
	ft_putnbr_fd(2, scaled % 100);
	ft_putstr_fd(2, "%");
}

static void	put_count(int op, long number, char *separator)
{
	ft_putstr_fd(2, op_name(op));
	ft_putstr_fd(2, ": ");
	ft_putnbr_fd(2, number);
	ft_putstr_fd(2, separator);
}
