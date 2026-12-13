/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isdigit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:57:39 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/11 17:04:35 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isdigit(int c)
{
	if (c < '0' || c > '9')
		return (0);
	return (1);
}
//
//#include <stdio.h>
//
// int main(void)
//{
//        char     c[] = "01234hj56789";
//        int A;
//        A = ft_isdigit(c);
//        if (A == 1)
//                printf("Empty or numeric!");
//        else
//                printf("Is not numeric!");
//        return (0);
//}