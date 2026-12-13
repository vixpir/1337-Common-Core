/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lilyass <lilyass@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 18:45:17 by lilyass           #+#    #+#             */
/*   Updated: 2026/12/13 20:59:07 by lilyass          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static size_t	copy_str(char *dst, const char *src, size_t start)
{
	size_t	i;

	i = 0;
	while (src && src[i])
	{
		dst[start] = src[i];
		start++;
		i++;
	}
	return (start);
}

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

char	*ft_strdup(const char *s)
{
	char	*copy;
	size_t	i;

	copy = malloc(ft_strlen(s) + 1);
	if (!copy)
		return (NULL);
	i = 0;
	while (s[i])
	{
		copy[i] = s[i];
		i++;
	}
	copy[i] = '\0';
	return (copy);
}

char	*ft_strjoin_free(char *stash, char *buf)
{
	char	*joined;
	size_t	len;

	joined = malloc(ft_strlen(stash) + ft_strlen(buf) + 1);
	if (!joined)
	{
		free(stash);
		return (NULL);
	}
	len = copy_str(joined, stash, 0);
	len = copy_str(joined, buf, len);
	joined[len] = '\0';
	free(stash);
	return (joined);
}
