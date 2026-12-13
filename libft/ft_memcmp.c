/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:57:48 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/14 11:32:41 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	const unsigned char	*ptr1;
	const unsigned char	*ptr2;
	size_t				i;

	ptr1 = (const unsigned char *)s1;
	ptr2 = (const unsigned char *)s2;
	i = 0;
	while (i < n)
	{
		if (ptr1[i] != ptr2[i])
			return (ptr1[i] - ptr2[i]);
		i++;
	}
	return (0);
}

// #include <stdio.h>
// int main(void)
// {
//     const char *s1 = "Hello, World!";
//     const char *s2 = "Hello, 42 Beirut!";
//     size_t n = 5;

//     int result = ft_memcmp(s1, s2, n);
//     if (result < 0)
//         printf("s1 is less than s2\n");
//     else if (result > 0)
//         printf("s1 is greater than s2\n");
//     else
//         printf("s1 is equal to s2\n");

//     printf("Using standard library:\n");
//     int std_result = memcmp(s1, s2, n);
//     if (std_result < 0)
//         printf("s1 is less than s2\n");
//     else if (std_result > 0)
//         printf("s1 is greater than s2\n");
//     else
//         printf("s1 is equal to s2\n");
//     return (0);
// }
