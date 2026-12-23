/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 16:00:33 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/23 15:27:58 by pakiki           ###   ########.fr       */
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
