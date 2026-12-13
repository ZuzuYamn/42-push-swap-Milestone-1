/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:57:09 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/18 12:42:38 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_atoi(const char *str)
{
	int	sign;
	int	sum;

	sign = 1;
	sum = 0;
	while ((*str) == ' ' || (*str) == '\t' || (*str) == '\f'
		|| (*str) == '\v' || (*str) == '\n' || (*str) == '\r')
		str++;
	if ((*str) == '-' || (*str) == '+')
	{
		if ((*str) == '-')
			sign *= (-1);
		str++;
	}
	while ((*str) >= '0' && (*str) <= '9')
	{
		sum = (sum * 10) + ((*str) - '0');
		str++;
	}
	return (sum * sign);
}


// #include <stdio.h>
// #include <stdlib.h>
// int main () {
// 	char test1[] = "-00234";
// 	char test2[] = "+6543";
// 	char test3[] = "-1234";
// 	char test4[] = "9B123";
// 	char test5[] = "----+++-----+--2147483648";
// 	char test6[] = "- 2147483647";

// 	int a = ft_atoi(test1);
// 	int b = ft_atoi(test2);
// 	int c = ft_atoi(test3);
// 	int d = ft_atoi(test4);
// 	int e = ft_atoi(test5);
// 	int f = ft_atoi(test6);

// 	printf("%d\n", a);
// 	printf("%d\n", b);
// 	printf("%d\n", c);
// 	printf("%d\n", d);
// 	printf("%d\n", e);
// 	printf("%d\n", f);
// 	printf("atoi: \n");
// 	printf("%d\n", atoi(test1));
// 	printf("%d\n", atoi(test2));
// 	printf("%d\n", atoi(test3));
// 	printf("%d\n", atoi(test4));
// 	printf("%d\n", atoi(test5));
// 	printf("%d\n", atoi(test6));
// 	return (0);
// }