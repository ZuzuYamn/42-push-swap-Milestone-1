/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:58:22 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/11 18:45:14 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	char	target;
	char	*result;

	result = NULL;
	target = (char)c;
	while (*s)
	{
		if (*s == target)
			result = (char *)s;
		s++;
	}
	if (c == '\0')
		return ((char *)s);
	return (result);
}

// #include <stdio.h>

// int	main(void)
// {
// 	char *str = "gyuhfgfgw";
// 	char *result = ft_strrchr(str, 'w');
// 	printf("%s", result);
// 	char *result2 = strrchr(str,'w');
// 	printf("\n%s", result2);

// }