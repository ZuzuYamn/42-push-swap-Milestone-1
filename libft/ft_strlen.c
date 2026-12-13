/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:58:12 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/17 22:21:58 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlen(const char *str)
{
	int	count;

	count = 0;
	while (*(str + count))
		count++;
	return (count);
}
//
//#include <stdio.h>

// int	main(void)
//{
//	int	c;
//
//	c = ft_strlen("Hello 42 coders!");
//	printf("%i", c);
//	return (0);
//}