/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:58:09 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/12 10:51:13 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcpy(char *dest, const char *src, size_t size)
{
	unsigned int	i;
	unsigned int	src_len;

	i = 0;
	src_len = ft_strlen(src);
	if (size == 0)
		return (src_len);
	while (src[i] != '\0' && i < (size - 1))
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (src_len);
}
//
//#include <stdio.h>
//
// int main(void)
//{
//    char dest[10];
//    char src[] = "Hello 42 coders!";
//    unsigned int result;
//    result = ft_strlcpy(dest, src, 10);
//    printf("Source: %s\n", src);
//    printf("Destination: %s\n", dest);
//    printf("Return value (src_len): %i\n", result);
//    return (0);
//}