/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lilyass <lilyass@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 22:09:13 by lilyass           #+#    #+#             */
/*   Updated: 2026/12/02 18:24:18 by lilyass          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/push_swap.h"

static void	run_sort(t_ps *ps)
{
	if (ps->a.size <= 1 || is_sorted(&ps->a))
		return ;
	if (ps->a.size <= 5 || ps->cfg.strategy == STRAT_SIMPLE)
		sort_simple(ps);
	else if (ps->cfg.strategy == STRAT_MEDIUM)
		sort_medium(ps);
	else if (ps->cfg.strategy == STRAT_COMPLEX)
		sort_complex(ps);
	else if (ps->cfg.strategy == STRAT_ADAPTIVE && ps->bench.disorder < 0.2)
		sort_simple(ps);
	else if (ps->cfg.strategy == STRAT_ADAPTIVE && ps->bench.disorder < 0.5 && ps->bench.disorder >= 0.2)
		sort_medium(ps);
	else if (ps->cfg.strategy == STRAT_ADAPTIVE && ps->bench.disorder > 0.5)
		sort_complex(ps);
}

int	main(int argc, char **argv)
{
	t_ps	ps;

	if (argc < 2)
		return (0);
	ft_bzero(&ps, sizeof(t_ps));
	if (!parse_args(argc, argv, &ps.a, &ps.cfg))
	{
		free_stack(&ps.a);
		ft_putstr_fd("Error\n", 2);
		return (1);
	}
	assign_indices(&ps.a);
	ps.bench.disorder = compute_disorder(&ps.a);
	run_sort(&ps);
	print_bench(&ps);
	free_stack(&ps.a);
	free_stack(&ps.b);
	return (0);
}
