/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bubble_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raaalali <raaalali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 23:55:44 by raaalali          #+#    #+#             */
/*   Updated: 2026/01/25 23:55:46 by raaalali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	reset_stack(t_stack*a)
{
	int	i;

	i = 0;
	while (i < a->size - 1)
	{
		rra(a);
		i++;
	}
}

void	bubble_sort(t_stack*a, t_stack*b)
{
	int	i;
	int	swapped;

	(void)b;
	if (!a || a->size < 2)
		return ;
	while (1)
	{
		i = 0;
		swapped = 0;
		while (i < a->size - 1)
		{
			if (a->top->value > a->top->next->value)
			{
				sa(a);
				swapped = 1;
			}
			ra(a);
			i++;
		}
		reset_stack(a);
		if (!swapped)
			break ;
	}
}
