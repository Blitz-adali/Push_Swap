/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   make_indexing.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raaalali <raaalali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 12:18:02 by raaalali          #+#    #+#             */
/*   Updated: 2026/01/21 12:18:27 by raaalali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	make_indexing(t_stack *a)
{
	t_node	*current;
	t_node	*other;

	current = a->top;
	while (current)
	{
		current->index = 0;
		other = a->top;
		while (other)
		{
			if (other != current && other->value == current->value)
				error_exit(a);
			if (other->value < current->value)
				current->index++;
			other = other->next;
		}
		current = current->next;
	}
}
