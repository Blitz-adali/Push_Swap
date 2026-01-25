/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raaalali <raaalali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 23:58:37 by raaalali          #+#    #+#             */
/*   Updated: 2026/01/25 23:58:39 by raaalali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	init_stack(t_stack *s, t_bench *bench)
{
	s->top = NULL;
	s->size = 0;
	s->bench = bench;
}

static int	parse_and_build(t_stack *a, t_bench *bench, int ac, char **av)
{
	int	start;

	if (!parse_flags(bench, ac, av, &start))
		error_exit(a);
	if (start >= ac)
		return (0);
	if (!av[start][0] || !validate_args_from(av, start))
		error_exit(a);
	init_stack_a_from(a, av, start);
	if (!a->top)
		error_exit(a);
	return (1);
}

static void	run_forced(t_stack *a, t_stack *b)
{
	/*
	 * Bench metadata must reflect the actually used strategy.
	 * In adaptive mode, the dispatcher will update these later.
	 */
	if (a->bench && a->bench->enabled)
	{
		if (a->bench->forced == STRAT_SIMPLE)
		{
			a->bench->used = STRAT_SIMPLE;
			a->bench->class_name = "O(n^2)";
		}
		else if (a->bench->forced == STRAT_MEDIUM)
		{
			a->bench->used = STRAT_MEDIUM;
			a->bench->class_name = "O(n*sqrt(n))";
		}
		else if (a->bench->forced == STRAT_COMPLEX)
		{
			a->bench->used = STRAT_COMPLEX;
			a->bench->class_name = "O(n*log(n))";
		}
		else
		{
			/* Default for adaptive; may stay if already sorted. */
			a->bench->used = STRAT_ADAPTIVE;
			if (!a->bench->class_name)
				a->bench->class_name = "O(n)";
		}
	}

	if (a->bench->forced == STRAT_SIMPLE)
		bubble_sort(a, b);
	else if (a->bench->forced == STRAT_MEDIUM)
		push_swap_chunks(a, b);
	else if (a->bench->forced == STRAT_COMPLEX)
		radix_sort(a, b);
	else
		sort_dispatcher(a, b);
}

int	main(int argc, char **argv)
{
	t_stack	a;
	t_stack	b;
	t_bench	bench;

	init_stack(&a, &bench);
	init_stack(&b, &bench);
	if (argc < 2)
		return (0);
	if (!parse_and_build(&a, &bench, argc, argv))
		return (0);
	make_indexing(&a);
	if (bench.enabled)
		bench.disorder = compute_disorder(&a);
	run_forced(&a, &b);
	bench_print(&bench);
	free_stack(&b);
	free_stack(&a);
	return (0);
}
