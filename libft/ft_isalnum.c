/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalnum.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:57:30 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/11 15:47:10 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isalnum(int c)
{
	if (c < '0' || (c > '9' && c < 'A') || (c > 'Z' && c < 'a') || c > 'z')
		return (0);
	return (1);
}

// #include <stdio.h>
// #include <ctype.h>

// int main(void)
// {
//      int A;
//      A = ft_isalnum('h');
//      if (A == 1)
//         printf("Empty or numeric!");
//      else
//         printf("Is not numeric!");
// 		printf("%d", isalnum('h'));
//      return (0);
// }