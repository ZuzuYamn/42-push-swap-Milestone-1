/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:57:45 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/14 11:31:29 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	const unsigned char	*ptr;
	size_t				i;

	ptr = (const unsigned char *)s;
	i = 0;
	while (i < n)
	{
		if (ptr[i] == (unsigned char)c)
			return ((void *)&ptr[i]);
		i++;
	}
	return (NULL);
}

// #include <stdio.h>
// #include <string.h>
// int main()
// {
//     char str[3] = {1, 2, 3};
//     char *result = (char *)ft_memchr(str, 2, 3);
//     if (result != NULL)
//         printf("Found: %d\n", *result);
//     else
//         printf("Not found\n");
//     printf("Using standard library:\n");
//     char *std_result = (char *)memchr(str, 2, 3);
//     if (std_result != NULL)
//         printf("Found: %d\n", *std_result);
//     return (0);
// }