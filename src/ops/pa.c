/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pa.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raaalali <raaalali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 23:59:38 by raaalali          #+#    #+#             */
/*   Updated: 2026/01/25 23:59:40 by raaalali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	pa(t_stack*a, t_stack*b)
{
	t_node	*node_to_push;

	if (!b || !b->top)
		return ;
	node_to_push = b->top;
	b->top = node_to_push->next;
	if (b->top)
		b->top->prev = NULL;
	b->size--;
	node_to_push->next = a->top;
	if (a->top)
		a->top->prev = node_to_push;
	a->top = node_to_push;
	node_to_push->prev = NULL;
	a->size++;
	write(1, "pa\n", 3);
	bench_count(a->bench, OP_PA);
}
