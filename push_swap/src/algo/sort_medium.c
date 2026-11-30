/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lilyass <lilyass@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 13:32:25 by lilyass           #+#    #+#             */
/*   Updated: 2026/11/30 22:50:19 by lilyass          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int	ft_sqrt(int n)
{
	long	m;
	long	r;

	m = n;
	if (n <= 0)
		return (0);
	r = 1;
	while (r * r <= m)
		r++;
	return ((int)(r - 1));
}

static int	find_idx_pos(t_stack *b, int target)
{
	t_node	*node;
	int		pos;

	node = b->top;
	pos = 0;
	while (node)
	{
		if (node->index == target)
			return (pos);
		pos++;
		node = node->next;
	}
	return (pos);
}

static void	push_chunks_to_b(t_ps *ps, int range)
{
	int	i;

	i = 0;
	while (ps->a.size > 0)
	{
		if (ps->a.top->index <= i)
		{
			pb(ps);
			rb(ps);
			i++;
		}
		else if (ps->a.top->index <= i + range)
		{
			pb(ps);
			i++;
		}
		else
			ra(ps);
	}
}

static void	pull_max_to_a(t_ps *ps)
{
	int	pos;
	int	steps;

	while (ps->b.size > 0)
	{
		pos = find_idx_pos(&ps->b, ps->b.size - 1);
		if (pos <= ps->b.size / 2)
		{
			while (pos-- > 0)
				rb(ps);
		}
		else
		{
			steps = ps->b.size - pos;
			while (steps-- > 0)
				rrb(ps);
		}
		pa(ps);
	}
}

void	sort_medium(t_ps *ps)
{
	int	range;

	if (is_sorted(&ps->a))
		return ;
	range = (ft_sqrt(ps->a.size) * 14) / 10;
	if (range < 1)
		range = 1;
	push_chunks_to_b(ps, range);
	pull_max_to_a(ps);
}
