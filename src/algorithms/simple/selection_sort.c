/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   selection_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raaalali <raaalali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 21:15:00 by raaalali          #+#    #+#             */
/*   Updated: 2026/12/18 21:15:00 by raaalali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	minimum(t_stack *a)
{
	t_node	*node;
	int		min;

	node = a->top;
	min = node->index;
	while (node)
	{
		if (node->index < min)
			min = node->index;
		node = node->next;
	}
	return (min);
}

void	selection_sort(t_stack *a, t_stack *b)
{
	int	target;
	int	position;

	while (a->size > 1)
	{
		target = minimum(a);
		position = get_position(a->top, target);
		while (a->top->index != target)
		{
			if (position <= a->size / 2)
				ra(a);
			else
				rra(a);
		}
		pb(a, b);
	}
	while (b->size)
		pa(a, b);
}
