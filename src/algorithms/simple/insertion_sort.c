/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   insertion_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raaalali <raaalali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 21:15:00 by raaalali          #+#    #+#             */
/*   Updated: 2026/12/18 21:15:00 by raaalali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Keep B descending. Rotate past larger values, insert, restore the top. */
void	insertion_sort(t_stack *a, t_stack *b)
{
	int	rotations;
	int	remaining;

	while (a->size)
	{
		rotations = 0;
		remaining = b->size;
		while (remaining-- > 0 && b->top->index > a->top->index)
		{
			rb(b);
			rotations++;
		}
		pb(a, b);
		while (rotations-- > 0)
			rrb(b);
	}
	while (b->size)
		pa(a, b);
}
