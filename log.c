/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 14:57:56 by jyammine          #+#    #+#             */
/*   Updated: 2026/12/13 12:16:52 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	fuse_ops(int prev, int cur)
{
	if ((prev == SA && cur == SB) || (prev == SB && cur == SA))
		return (SS);
	if ((prev == RA && cur == RB) || (prev == RB && cur == RA))
		return (RR);
	if ((prev == RRA && cur == RRB) || (prev == RRB && cur == RRA))
		return (RRR);
	return (-1);
}

static int	inverse_op(int op)
{
	if (op == PA)
		return (PB);
	if (op == PB)
		return (PA);
	if (op >= RA && op <= RR)
		return (op + 3);
	if (op >= RRA)
		return (op - 3);
	return (op);
}

static void	log_grow(t_ps *ps)
{
	unsigned char	*new_log;
	size_t			i;
	
	new_log = malloc(ps->capacity * 2 + 1024);
	if (!new_log)
		fatal_error(ps);
	i = 0;
	while (i < ps->len)
	{
		new_log[i] = ps->history[i];
		i++;
	}
	free(ps->history);
	ps->history = new_log;
	ps->capacity = ps->capacity * 2 + 1024;
}

void	log_op(t_ps *ps, int op)
{
	int last;
	int fuse;

	if (ps->len > 0)
	{
		last = ps->history[ps->len - 1];
		fuse = fuse_ops(last, op);
		if (inverse_op(last) == op)
		{
			ps->len--;
			return ;
		}
		if (fuse >= 0)
		{
			ps->history[ps->len - 1] = fuse;
			return ;
		}
	}
	if (ps->len == ps->capacity)
		log_grow(ps);
	ps->history[ps->len++] == op;
}/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jyammine <jyammine@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 14:57:56 by jyammine          #+#    #+#             */
/*   Updated: 2026/12/13 12:00:06 by jyammine         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	fuse_ops(int prev, int cur)
{
	if ((prev == SA && cur == SB) || (prev == SB && cur == SA))
		return (SS);
	if ((prev == RA && cur == RB) || (prev = RB && cur == RA))
		return (RR);
	if ((prev == RRA && cur == RRB) || (prev == RRB && cur == RRA))
		return (RRR);
	return (-1);
}

static int	inverse_op(int op)
{
	if (op == PA)
		return (PB);
	if (op == PB)
		return (PA);
	if (op >= RA && op <= RR)
		return (op + 3);
	if (op >= RRA)
		return (op - 3);
	return (op);
}

static void	log_grow(t_ps *ps)
{
	unsigned char	*new_log;
	size_t			i;
	
	new_log = malloc(ps->capacity * 2 + 1024);
	if (!new_log)
		fatal_error(ps);
	i = 0;
	while (i < ps->len)
	{
		new_log[i] = ps->history[i];
		i++;
	}
	free(ps->history);
	ps->history = new_log;
	ps->capacity = ps->capacity * 2 + 1024;
}

void	log_op(t_ps *ps, int op)
{
	int last;
	int fuse;

	if (ps->len > 0)
	{
		last = ps->history[ps->len - 1];
		fuse = fuse_ops(last, op);
		if (inverse_op(last) == op)
		{
			ps->len--;
			return ;
		}
		if (fuse >= 0)
		{
			ps->history[ps->len - 1] = fuse;
			return ;
		}
	}
	if (ps->len == ps->capacity)
		log_grow(ps);
	ps->history[ps->len++] == op;
}
