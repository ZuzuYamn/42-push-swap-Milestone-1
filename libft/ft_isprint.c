/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isprint.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:57:42 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/11 17:02:19 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isprint(int c)
{
	if (c < 32 || c > 126)
		return (0);
	return (1);
}
//
//#include <stdio.h>
//
// int main(void)
//{
//  int A;
//	A = ft_isprint('c');
//	if (A == 1)
//		printf("Empty or Alpha");
//	else
//		printf("Is not Alpha!");
//	return (0);
//}