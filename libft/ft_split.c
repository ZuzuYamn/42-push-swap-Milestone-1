/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 12:09:14 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/14 11:33:10 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	**ft_free(char **s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		free(s[i]);
		i++;
	}
	free(s);
	return (NULL);
}

static int	ft_count(char const *s, char c)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (s[i])
	{
		if (s[i] != c && (s[i + 1] == c || s[i + 1] == '\0'))
			count++;
		i++;
	}
	return (count);
}

char	**ft_split(char const *s, char c)
{
	char	**splited;
	char	*start;
	int		i;

	splited = (char **)malloc(sizeof(char *) * (ft_count(s, c) + 1));
	if (!splited)
		return (NULL);
	i = 0;
	while (*s)
	{
		if (*s != c)
		{
			start = (char *)s;
			while (*s != c && *s)
				s++;
			splited[i] = ft_substr(start, 0, s - start);
			if (!splited[i])
				return (ft_free(splited));
			i++;
		}
		else
			s++;
	}
	splited[i] = NULL;
	return (splited);
}

// #include <stdio.h>
// int main()
// {
// 	char **res;
// 	int i = 0;
// 	res = ft_split("Hello World", 'l');
// 	while(res[i])
// 	{
// 		printf("%s\n", res[i]);
// 		i++;
// 	}
// 	return (0);
// }
