/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:58:16 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/11 17:22:53 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	int	j;

	j = 0;
	while (n > 0 && (s1[j] != '\0') && (s2[j] == s1[j]))
	{
		j++;
		n--;
	}
	if (n == 0)
		return (0);
	return ((unsigned char)s1[j] - (unsigned char)s2[j]);
}

// #include <stdio.h>

// int main(void)
// {
// 	char s1[] = "42";
// 	char s2[] = "42 Beirut";
// 	int result = ft_strncmp(s1, s2, 3);
// 	if (result == 0)
// 	{
// 		printf("S1 and S2 are equal");
// 	}
// 	else if (result > 0)
// 	{
// 		printf("S1 is greater than S2");
// 	}
// 	else
// 		printf("S1 is less than S2");
// 	return (0);
// }