/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalpha.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:57:33 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/11 15:37:15 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_isalpha(int c)
{
	if (c < 'A' || (c > 'Z' && c < 'a') || c > 'z')
		return (0);
	return (1);
}

// #include <stdio.h>
// #include <ctype.h>

// int main(void)
// {
// 	int A;
// 	A = ft_isalpha('5');
// 	if (A == 1)
// 		printf("Empty or Alpha");
// 	else
// 		printf("Is not Alpha!");
// 	return (0);
// }