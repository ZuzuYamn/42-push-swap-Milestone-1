/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 11:42:28 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/17 22:20:57 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*new_str;
	int		j;
	int		i;
	int		len1;
	int		len2;

	if (!s1 || !s2)
		return (NULL);
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	i = -1;
	j = -1;
	new_str = malloc(sizeof(char) * (len1 + len2 + 1));
	if (!new_str)
		return (NULL);
	while (++i < len1)
		new_str[i] = s1[i];
	while (++j < len2)
		new_str[i + j] = s2[j];
	new_str[i + j] = '\0';
	return (new_str);
}

// #include <stdio.h>
// int main(void)
// {
// 	char *str1 = "Hello";
// 	char *str2 = " 42!";
// 	char *result = ft_strjoin(str1, str2);
// 	if (result)
// 	{
// 		printf("%s", result);
// 		free(result);
// 	}
// 	return (0);
// }