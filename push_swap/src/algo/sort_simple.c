/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lilyass <lilyass@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 16:51:19 by lilyass           #+#    #+#             */
/*   Updated: 2026/11/29 17:13:47 by lilyass          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int	find_min_pos(t_stack *a)
{
	t_node	*node;
	int		pos;
	int		min_pos;
	int		min_idx;

	node = a->top;
	pos = 0;
	min_pos = 0;
	min_idx = a->top->index;
	while (node)
	{
		if (node->index < min_idx)
		{
			min_idx = node->index;
			min_pos = pos;
		}
		node = node->next;
		pos++;
	}
	return (min_pos);
}

static void	bring_min_to_top(t_ps *ps)
{
	int	steps;
	int	pos;

	pos = find_min_pos(&ps->a);
	if (pos <= ps->a.size / 2)
	{
		while (pos-- > 0)
			ra(ps);
	}
	else
	{
		steps = ps->a.size - pos;
		while (steps-- > 0)
			rra(ps);
	}
}

void	sort_3(t_ps *ps)
{
	int	top;
	int	mid;
	int	bot;

	top = ps->a.top->index;
	mid = ps->a.top->next->index;
	bot = ps->a.bottom->index;
	if (top > mid && top > bot)
		ra(ps);
	else if (mid > top && mid > bot)
		rra(ps);
	top = ps->a.top->index;
	mid = ps->a.top->next->index;
	if (top > mid)
		sa(ps);
}

void	sort_simple(t_ps *ps)
{
	if (is_sorted(&ps->a))
		return ;
	if (ps->a.size == 2)
	{
		sa(ps);
		return ;
	}
	while (ps->a.size > 3)
	{
		bring_min_to_top(ps);
		if (is_sorted(&ps->a))
			break ;
		pb(ps);
	}
	if (!is_sorted(&ps->a))
		sort_3(ps);
	while (ps->b.size > 0)
		pa(ps);
}
