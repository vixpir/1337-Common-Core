/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_op_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lilyass <lilyass@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:49:11 by lilyass           #+#    #+#             */
/*   Updated: 2026/12/11 19:44:14 by lilyass          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/checker_bonus.h"

static int	exec_swap_push(char *line, t_stack *a, t_stack *b)
{
	if (!ft_strncmp(line, "sa\n", 4))
		do_swap(a);
	else if (!ft_strncmp(line, "sb\n", 4))
		do_swap(b);
	else if (!ft_strncmp(line, "ss\n", 4))
	{
		do_swap(a);
		do_swap(b);
	}
	else if (!ft_strncmp(line, "pa\n", 4))
		do_push(b, a);
	else if (!ft_strncmp(line, "pb\n", 4))
		do_push(a, b);
	else
		return (0);
	return (1);
}

static int	exec_rotate(char *line, t_stack *a, t_stack *b)
{
	if (!ft_strncmp(line, "ra\n", 4))
		do_rotate(a);
	else if (!ft_strncmp(line, "rb\n", 4))
		do_rotate(b);
	else if (!ft_strncmp(line, "rr\n", 4))
	{
		do_rotate(a);
		do_rotate(b);
	}
	else if (!ft_strncmp(line, "rra\n", 5))
		do_reverse_rotate(a);
	else if (!ft_strncmp(line, "rrb\n", 5))
		do_reverse_rotate(b);
	else if (!ft_strncmp(line, "rrr\n", 5))
	{
		do_reverse_rotate(a);
		do_reverse_rotate(b);
	}
	else
		return (0);
	return (1);
}

int	exec_op(char *line, t_stack *a, t_stack *b)
{
	if (exec_swap_push(line, a, b))
		return (1);
	else if (exec_rotate(line, a, b))
		return (1);
	return (0);
}
