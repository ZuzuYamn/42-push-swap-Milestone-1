/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 10:42:54 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/14 11:33:52 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	size_t	i;
	char	*new_str;

	if (!s || !f)
		return (NULL);
	new_str = malloc(sizeof(char) * (ft_strlen(s) + 1));
	if (!new_str)
		return (NULL);
	i = 0;
	while (s[i])
	{
		new_str[i] = f(i, s[i]);
		i++;
	}
	new_str[ft_strlen(s)] = '\0';
	return (new_str);
}

// #include <stdio.h>

// char ft_alternate_case(unsigned int i, char c)
// {
// 	if (i%2 == 0)
// 		return ((char)ft_toupper((int)c));
// 	return ((char)ft_tolower((int)c));
// }

// int	main(void)
// {
// 	char const *s1 = "Hello 42!";
// 	char	*p1 = ft_strmapi(s1,  &ft_alternate_case);

// 	if (!p1)
// 		return (1);
// 	printf("Result: %s\n", p1);
// 	free(p1);
// 	return(0);
// }