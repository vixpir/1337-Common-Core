/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lilyass <lilyass@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:48:09 by lilyass           #+#    #+#             */
/*   Updated: 2026/12/11 18:54:44 by lilyass          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/checker_bonus.h"

static void	free_tokens(char **tokens)
{
	size_t	i;

	if (!tokens)
		return ;
	i = 0;
	while (tokens[i])
	{
		free(tokens[i]);
		i++;
	}
	free(tokens);
}

static int	add_tokens(char **tokens, t_stack *a)
{
	size_t	j;
	int		val;

	if (!tokens || !tokens[0])
	{
		free_tokens(tokens);
		return (0);
	}
	j = 0;
	while (tokens[j])
	{
		if (!parse_int(tokens[j], &val) || has_duplicate(a, val)
			|| !append_node(a, val))
		{
			free_tokens(tokens);
			return (0);
		}
		j++;
	}
	free_tokens(tokens);
	return (1);
}

static int	parse_checker_args(int argc, char **argv, t_stack *a)
{
	size_t	i;

	i = 1;
	while (i < (size_t)argc)
	{
		if (!add_tokens(ft_split(argv[i], ' '), a))
			return (0);
		i++;
	}
	return (1);
}

static int	read_and_exec(t_stack *a, t_stack *b)
{
	char	*line;

	line = get_next_line(0);
	while (line)
	{
		if (!exec_op(line, a, b))
		{
			free(line);
			get_next_line(-1);
			return (0);
		}
		free(line);
		line = get_next_line(0);
	}
	return (1);
}

int	main(int argc, char **argv)
{
	t_stack	a;
	t_stack	b;

	if (argc < 2)
		return (0);
	ft_bzero(&a, sizeof(t_stack));
	ft_bzero(&b, sizeof(t_stack));
	if (!parse_checker_args(argc, argv, &a) || !read_and_exec(&a, &b))
	{
		free_stack(&a);
		free_stack(&b);
		ft_putstr_fd("Error\n", 2);
		return (1);
	}
	if (b.size == 0 && (a.size <= 1 || is_sorted(&a)))
		ft_putstr_fd("OK\n", 1);
	else
		ft_putstr_fd("KO\n", 1);
	free_stack(&a);
	free_stack(&b);
	return (0);
}
