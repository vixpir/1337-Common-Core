/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_rev_rotate.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lilyass <lilyass@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 22:50:25 by lilyass           #+#    #+#             */
/*   Updated: 2026/11/30 19:59:09 by lilyass          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void	do_reverse_rotate(t_stack *stack)
{
	if (stack->size < 2)
		return ;
	stack->top->prev = stack->bottom;
	stack->bottom->prev->next = NULL;
	stack->bottom = stack->bottom->prev;
	stack->top->prev->next = stack->top;
	stack->top = stack->top->prev;
	stack->top->prev = NULL;
}

void	rra(t_ps *ps)
{
	if (ps->a.size < 2)
		return ;
	do_reverse_rotate(&ps->a);
	ps->bench.rra++;
	ps->bench.total++;
	ft_putstr_fd("rra\n", 1);
}

void	rrb(t_ps *ps)
{
	if (ps->b.size < 2)
		return ;
	do_reverse_rotate(&ps->b);
	ps->bench.rrb++;
	ps->bench.total++;
	ft_putstr_fd("rrb\n", 1);
}

void	rrr(t_ps *ps)
{
	if (ps->a.size < 2 && ps->b.size < 2)
		return ;
	do_reverse_rotate(&ps->a);
	do_reverse_rotate(&ps->b);
	ps->bench.rrr++;
	ps->bench.total++;
	ft_putstr_fd("rrr\n", 1);
}
