/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:28:53 by jyammine          #+#    #+#             */
/*   Updated: 2026/12/13 09:36:08 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_init(t_stack *stack, int capacity)
{
	if (capacity <= 0)
		return (0);
	stack->data = malloc(capacity * sizeof(int));
	if (!stack->data)
		return (0);
	stack->capacity = capacity;
	stack->head = 0;
	stack->size = 0;
	return (1);
}

void	stack_push_front(t_stack *stack, int value)
{
	if (stack->size >= stack->capacity)
		return ;
	stack->head = (stack->head - 1 + stack->capacity) % stack->capacity;
	stack->data[stack->head] = value;
	stack->size++;
}

void	stack_push_back(t_stack *stack, int value)
{
	if (stack->size >= stack->capacity)
		return ;
	stack->data[(stack->head + stack->size) % stack->capacity] = value;
	stack->size++;
}

void	stack_swap(t_stack *stack)
{
	int	tmp;

	if (stack->size < 2)
		return ;
	tmp = stack->data[stack->head];
	stack->data[stack->head] = stack->data[(stack->head + 1) % stack->capacity];
	stack->data[(stack->head + 1) % stack->capacity] = tmp;
}
