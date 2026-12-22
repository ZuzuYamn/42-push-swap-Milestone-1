/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_name.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 14:57:58 by jyammine          #+#    #+#             */
/*   Updated: 2026/12/22 21:35:33 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static char	*name_low(int op)
{
	if (op == SA)
		return ("sa");
	else if (op == SB)
		return ("sb");
	else if (op == SS)
		return ("ss");
	else if (op == PA)
		return ("pa");
	else if (op == PB)
		return ("pb");
	return ("");
}

char	*op_name(int op)
{
	if (op == RA)
		return ("ra");
	else if (op == RB)
		return ("rb");
	else if (op == RR)
		return ("rr");
	else if (op == RRA)
		return ("rra");
	else if (op == RRB)
		return ("rrb");
	else if (op == RRR)
		return ("rrr");
	return (name_low(op));	
}
