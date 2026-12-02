/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lilyass <lilyass@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 20:06:38 by lilyass           #+#    #+#             */
/*   Updated: 2026/12/02 18:40:46 by lilyass          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int	get_biggest(t_ps *ps, long div)
{
	t_node	*node;
	int		big_num;

	node = ps->a.top;
	big_num = 0;
	while (node)
	{
		if ((node->index / div) % 10 > big_num)
			big_num = (node->index / div) % 10;
		node = node->next;
	}
	return (big_num);
}

static void	push_digit(t_ps *ps, long div, int digit)
{
	int	size;

	size = ps->a.size;
	while (size-- > 0)
	{
		if (((ps->a.top->index / div) % 10) == digit)
			pb(ps);
		else
			ra(ps);
	}
}

void	sort_complex(t_ps *ps)
{
	long	div;
	int		digit;
	int		max_num;

	div = 1;
	while (div <= ps->a.size - 1)
	{
		digit = 0;
		max_num = get_biggest(ps, div);
		while (digit < max_num)
		{
			push_digit(ps, div, digit);
			digit++;
		}
		while (ps->b.size > 0)
			pa(ps);
		div *= 10;
	}
}
