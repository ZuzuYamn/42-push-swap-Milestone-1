/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:58:19 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/14 11:33:57 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *str, const char *to_find, size_t n)
{
	size_t	i;
	size_t	j;

	i = 0;
	if (!to_find[0])
		return ((char *)(str));
	while (str[i] && i < n)
	{
		j = 0;
		while (str[i + j] != '\0' && str[i + j] == to_find[j]
			&& to_find[j] != '\0' && (i + j) < n)
			j++;
		if (!to_find[j])
			return ((char *)(str + i));
		i++;
	}
	return (0);
}

// #include<stdio.h>
// int main(void)
// {
//     char *str = "Hello, 42 beirut coders";
//     printf("%s",ft_strnstr(str, "42"));
// }