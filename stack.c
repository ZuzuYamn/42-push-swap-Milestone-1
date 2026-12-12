/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jyammine <jyammine@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:28:46 by jyammine          #+#    #+#             */
/*   Updated: 2026/12/12 15:34:07 by jyammine         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_at(t_stack *stack, int i)
{
	return (stack->data[(stack->head + i) % stack->capacity]);
}

int	stack_pop_front(t_stack *stack)
{
	int	value;

	value = stack->data[stack->head];
	stack->head = (stack->head + 1) % stack->capacity;
	stack->size--;
	return (value);
}

int	stack_pop_back(t_stack *stack)
{
	stack->size--;
	return (stack->data[(stack->head + stack->size) % stack->capacity]);
}

void	stack_rotate(t_stack *stack)
{
	if (stack->size > 1)
		stack_push_back(stack, stack_pop_front(stack));
}

void	stack_reverse_rotate(t_stack *stack)
{
	if (stack->size > 1)
		stack_push_front(stack, stack_pop_back(stack));
}
