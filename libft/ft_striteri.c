/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_striteri.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 14:47:54 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/14 11:33:33 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_striteri(char *s, void (*f)(unsigned int, char *))
{
	unsigned int	i;

	i = 0;
	if (!s || !f)
		return ;
	while (s[i])
	{
		f(i, &s[i]);
		i++;
	}
}

// #include <stdio.h>

// void ft_alternate_case(unsigned int i, char *c)
// {
// 	if (i%2 == 0)
// 		*c = ft_toupper(*c);
//	else
// 		*c = ft_tolower(*c);
// }

// int	main(void)
// {
// 	char s1[] = "Hello 42!";
// 	ft_striteri(s1, &ft_alternate_case);
// 	printf("Result: %s\n", s1);
// 	return(0);
// }