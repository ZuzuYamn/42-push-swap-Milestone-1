/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:57:58 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/13 22:10:18 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memset(void *s, int c, size_t n)
{
	unsigned char	*p;

	p = (unsigned char *)s;
	while (n--)
		*p++ = (unsigned char)c;
	return (s);
}
// #include <stdio.h>
// int main()
// {
//     int str[3] ={1,2,3};

//     int i = 0;
//     while(i < 3)
//     {
//         printf("%d\n", str[i]);
//         i++;
//     }
//     i = 0;
//     memset(str, 2, 4); //ft_memset(str, 2, 4)
//     unsigned char *ptr = (unsigned char *)str;
//     for (unsigned int i = 0; i < sizeof(str); i++)
//         printf("%02X ", ptr[i]);
//     return (0);
// }
