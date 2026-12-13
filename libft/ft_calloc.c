/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:57:24 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/13 22:38:03 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	char	*m;

	if (nmemb != 0 && size > SIZE_MAX / nmemb)
		return (NULL);
	m = malloc(nmemb * size);
	if (!m)
		return (NULL);
	ft_bzero(m, (nmemb * size));
	return (m);
}

// #include <stdio.h>

// int	main(void)
// {
// 	char	*str;

// 	str = calloc(10, 25);
// 	printf("%s\n", str);
// 	return (0);
// }
