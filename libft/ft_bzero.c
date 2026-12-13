/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:57:15 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/11 14:11:58 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	unsigned char	*p;

	p = (unsigned char *)s;
	while (n--)
		*p++ = 0;
}
// #include <stdio.h>
// int main(void)
// {
//     char str[] = "Hello";
//     ft_bzero(str, 0);
//     printf("Result after n=0: %s\n", str);
//     ft_bzero(str, 2);
//     printf("Result after n=2 (Hex of first byte): %s\n", str);
//     return (0);
// }
