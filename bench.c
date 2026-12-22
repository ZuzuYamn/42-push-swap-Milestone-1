/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 16:17:53 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/22 16:24:59 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void put_disorder(t_ps *ps)
{
    long    scaled;

    if (ps->pairs == 0)
        scaled = 0;
    else
        scaled = (ps->inversions * 10000 + ps->pairs / 2) / ps->pairs;
    put_nbr(2, scaled / 100);
    put_str(2, '.');
    if (scaled % 100 < 10)
        put_str(2, '0');
    put_nbr(2, scaled % 100);
    put_str(2, '%'); 
}

