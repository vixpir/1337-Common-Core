/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lilyass <lilyass@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 20:06:38 by lilyass           #+#    #+#             */
/*   Updated: 2026/12/10 17:46:52 by lilyass          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static void	push_digit(t_ps *ps, int n)
{
	int	i;
	int	j;
	int	size;

	i = 0;
	while (i < n)
	{
		j = 0;
		size = ps->a.size;
		while (j < size)
		{
			if ((ps->a.top->index >> i & 1) == 0)
				pb(ps);
			else
				ra(ps);
			j++;
		}
		while (ps->b.size)
			pa(ps);
		i++;
	}
}

void	sort_complex(t_ps *ps)
{
	int	i;
	int	n;

	i = 0;
	n = ps->a.size - 1;
	while (n)
	{
		n = n >> 1;
		i++;
	}
	push_digit(ps, i);
}
