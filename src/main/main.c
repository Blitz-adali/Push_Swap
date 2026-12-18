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
		error_exit(a);
	if (!av[start][0] || !validate_args_from(av, start))
		error_exit(a);
	init_stack_a_from(a, av, start);
	if (!a->top)
		error_exit(a);
	return (1);
}

static void	run_forced(t_stack *a, t_stack *b)
{
	a->bench->used = a->bench->forced;
	a->bench->class_name = "operation count; see README for CPU costs";
	if (is_sorted(a))
		return ;
	if (a->bench->forced == STRAT_SIMPLE)
		bubble_sort(a, b);
	else if (a->bench->forced == STRAT_MEDIUM)
		push_swap_chunks(a, b);
	else if (a->bench->forced == STRAT_COMPLEX)
		radix_sort(a, b);
	else if (a->bench->forced == STRAT_INSERTION)
		insertion_sort(a, b);
	else if (a->bench->forced == STRAT_SELECTION)
		selection_sort(a, b);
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
	if (argc == 2 && argv[1][0] == '-' && argv[1][1] == '-'
		&& argv[1][2] == 'h' && argv[1][3] == 'e' && argv[1][4] == 'l'
		&& argv[1][5] == 'p' && argv[1][6] == 0)
		return (print_help(), 0);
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
