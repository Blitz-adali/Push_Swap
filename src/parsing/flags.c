/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flags.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: raaalali <raaalali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/18 23:37:11 by raaalali          #+#    #+#             */
/*   Updated: 2026/01/18 23:37:13 by raaalali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	streq(const char *a, const char *b)
{
	int	i;

	i = 0;
	while (a[i] && b[i] && a[i] == b[i])
		i++;
	return (a[i] == 0 && b[i] == 0);
}

static int	strategy(const char *s)
{
	if (streq(s, "--simple-bubble") || streq(s, "--simple"))
		return (STRAT_SIMPLE);
	if (streq(s, "--chunk") || streq(s, "--medium"))
		return (STRAT_MEDIUM);
	if (streq(s, "--radix") || streq(s, "--complex"))
		return (STRAT_COMPLEX);
	if (streq(s, "--simple-insertion"))
		return (STRAT_INSERTION);
	if (streq(s, "--simple-selection"))
		return (STRAT_SELECTION);
	if (streq(s, "--adaptive"))
		return (STRAT_ADAPTIVE);
	return (-1);
}

int	parse_flags(t_bench *bench, int argc, char **argv, int *start)
{
	int	i;
	int	selected;
	int	choice;

	i = 1;
	selected = 0;
	*bench = (t_bench){0};
	while (i < argc && argv[i][0] == '-' && argv[i][1] == '-')
	{
		choice = strategy(argv[i]);
		if (streq(argv[i], "--bench") && !bench->enabled)
			bench->enabled = 1;
		else if (choice >= 0 && !selected)
		{
			bench->forced = choice;
			selected = 1;
		}
		else
			return (0);
		i++;
	}
	*start = i;
	return (1);
}

void	print_help(void)
{
	putstr_fd("Usage: ./push_swap [OPTIONS] INTEGER...\n"
		"       ./push_swap --help\n"
		"Options must precede integers; choose at most one algorithm.\n"
		"  --adaptive          Small sorts (<=5), otherwise chunk (default)\n"
		"  --simple-bubble     Adjacent comparisons and swaps\n"
		"  --simple-insertion  Insert values into an ordered auxiliary stack\n"
		"  --simple-selection Move each minimum to the auxiliary stack\n"
		"  --chunk             Rank windows and maximum extraction\n"
		"  --radix             Binary rank partitioning\n"
		"  --bench             Report counts on stderr\n"
		"Aliases: --simple=bubble, --medium=chunk, --complex=radix.\n"
		"No arguments: success, no output. Empty arguments: Error on stderr.\n",
		1);
}
