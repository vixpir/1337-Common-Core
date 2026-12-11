/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gnl_utils_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lilyass <lilyass@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 15:20:13 by lilyass           #+#    #+#             */
/*   Updated: 2026/12/11 20:35:47 by lilyass          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/checker_bonus.h"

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

char	*gnl_strchr(const char *s, int c)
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

char	*gnl_strjoin_free(char *stash, char *buf)
{
	char	*joined;
	size_t	len;
	size_t	stash_len;

	stash_len = 0;
	if (stash)
		stash_len = ft_strlen(stash);
	joined = malloc(stash_len + ft_strlen(buf) + 1);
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
