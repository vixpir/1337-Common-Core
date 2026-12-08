/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lilyass <lilyass@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 18:45:17 by lilyass           #+#    #+#             */
/*   Updated: 2026/12/08 18:47:10 by lilyass          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_strchr(const char *s, int c)
{
	size_t	i;

	if (!s)
		return (NULL);
	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i++;
	}
	return (NULL);
}

char	*ft_strjoin_free(char *stash, char *buf)
{
	size_t	i;
	size_t	j;
	char	*p;

	p = malloc(ft_strlen(stash) + ft_strlen(buf) + 1);
	if (!p)
		return (free(stash), NULL);
	i = 0;
	j = 0;
	while (stash && stash[i])
		p[j++] = stash[i++];
	i = 0;
	while (buf && buf[i])
		p[j++] = buf[i++];
	p[j] = '\0';
	return (free(stash), p);
}
