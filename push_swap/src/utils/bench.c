/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lilyass <lilyass@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 20:57:11 by lilyass           #+#    #+#             */
/*   Updated: 2026/11/28 22:37:24 by lilyass          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static void	print_op(char *label, int count)
{
	ft_putstr_fd(label, 2);
	ft_putnbr_fd(count, 2);
}

static void	print_disorder(double disorder)
{
	int	pct;

	// Example:
	// if disorder = 0.66666...
	pct = (disorder * 10000.0 + 0.5); // pct = 6667
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(pct / 100, 2); // pct / 100 = 66
	ft_putchar_fd('.', 2);
	if (pct % 100 < 10)
		ft_putchar_fd('0', 2); // is less than 10, print '0' first
	ft_putnbr_fd(pct % 100, 2); // pct % 100 = 67
	ft_putstr_fd("%\n", 2); // so we print 66.67%
}

static void	print_strategy(t_ps *ps)
{
	if (ps->cfg.strategy == STRAT_SIMPLE)
		ft_putstr_fd("[bench] strategy: Simple / O(n^2)\n", 2);
	else if (ps->cfg.strategy == STRAT_MEDIUM)
		ft_putstr_fd("[bench] strategy: Medium / O(n√n)\n", 2);
	else if (ps->cfg.strategy == STRAT_COMPLEX)
		ft_putstr_fd("[bench] strategy: Complex / O(n log n)\n", 2);
	else
	{
		if (ps->bench.disorder < 0.2)
			ft_putstr_fd("[bench] strategy: Adaptive / O(n^2)\n", 2);
		else if (ps->bench.disorder >= 0.5)
			ft_putstr_fd("[bench] strategy: Adaptive / O(n log n)\n", 2);
		else
			ft_putstr_fd("[bench] strategy: Adaptive / O(n√n)\n", 2);
	}
}

void	print_bench(t_ps *ps)
{
	if (!ps->cfg.bench)
		return ;
	print_disorder(ps->bench.disorder);
	print_strategy(ps);
	print_op("[bench] total_ops: ", ps->bench.total);
	ft_putchar_fd('\n', 2);
	ft_putstr_fd("[bench] ", 2);
	print_op("sa:  ", ps->bench.sa);
	print_op("  sb:  ", ps->bench.sb);
	print_op("  ss:  ", ps->bench.ss);
	print_op("  pa:  ", ps->bench.pa);
	print_op("  pb:  ", ps->bench.pb);
	ft_putchar_fd('\n', 2);
	ft_putstr_fd("[bench] ", 2);
	print_op("ra:  ", ps->bench.ra);
	print_op("  rb:  ", ps->bench.rb);
	print_op("  rr:  ", ps->bench.rr);
	print_op("  rra:  ", ps->bench.rra);
	print_op("  rrb:  ", ps->bench.rrb);
	print_op("  rrr:  ", ps->bench.rrr);
	ft_putchar_fd('\n', 2);
}
