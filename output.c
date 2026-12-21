/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 15:26:00 by pakiki            #+#    #+#             */
/*   Updated: 2026/12/13 15:59:54 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static  void	write_all(const char *buf, size_t len)
{
	size_t	written;
	ssize_t	byte_read;
	
	written = 0;
	while (written < len)
	{
		byte_read = write(1, buf + written, len - written);
		if (byte_read <= 0)
			return ;
		written += (size_t)byte_read;
	}
}

static size_t	append_op(char *buf, size_t pos, int op)
{
	char	*name;
	size_t	i;

	name = op_name(op);
	i = 0;
	while (name[i])
	{
		buf[pos + i] = name[i];
		i++;
	}
	buf[pos + i] = '\n';
	return (pos + i + 1);
}

void	print_ops(t_ps *ps)
{
    char	*buf;
	size_t	i;
	size_t	pos;

	i = 0;
	pos = 0;
	if (!ps || ps->len == 0)
		return ;
	buf = malloc(ps->len * sizeof(int));
	if (!buf)
		fatal_error(ps);
	while (i < ps->len)
	{
		pos = append_op(buf, pos, ps->history[i]);
		i++;
	}
	write_all(buf, pos);
	free(buf);
}