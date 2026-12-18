/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunks_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raaalali <raaalali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 23:55:02 by raaalali          #+#    #+#             */
/*   Updated: 2026/01/25 23:55:07 by raaalali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_position(t_node*top, int target_index)
{
	int	pos;

	pos = 0;
	while (top)
	{
		if (top->index == target_index)
			return (pos);
		top = top->next;
		pos++;
	}
	return (-1);
}

int	calculate_chunk(int size)
{
	if (size <= 100)
		return (15);
	return (30);
}

int	get_max_index(t_stack*s)
{
	t_node	*current;
	int		max;

	if (!s || !s->top)
		return (-1);
	current = s->top;
	max = current->index;
	while (current)
	{
		if (current->index > max)
			max = current->index;
		current = current->next;
	}
	return (max);
}
