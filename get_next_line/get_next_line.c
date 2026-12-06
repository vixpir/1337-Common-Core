/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lilyass <lilyass@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 10:59:57 by lilyass           #+#    #+#             */
/*   Updated: 2026/12/06 19:34:02 by lilyass          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_to_stash(int fd, char *stash, size_t buf_size)
{
	char	*buf;
	ssize_t	bytes;

	buf = malloc(buf_size + 1);
	if (!buf)
		return (free(stash), NULL);
	while (!ft_strchr(stash, '\n'))
	{
		bytes = read(fd, buf, buf_size);
		if (bytes == -1)
			return (free(buf), free(stash), NULL);
		if (bytes == 0)
			break ;
		buf[bytes] = '\0';
		stash = ft_strjoin_free(stash, buf);
		if (!stash)
			break ;
	}
	return (free(buf), stash);
}

static char	*extract_line(char *stash)
{
	char	*line;
	size_t	i;
	size_t	j;

	i = 0;
	while (stash[i] != '\0' && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	line[i] = '\0';
	j = 0;
	while (j < i)
	{
		line[j] = stash[j];
		j++;
	}
	return (line);
}

static char	*trim_stash(char *stash)
{
	char	*str;
	size_t	i;
	size_t	j;

	if (!stash)
		return (NULL);
	i = 0;
	while (stash[i] != '\0' && stash[i] != '\n')
		i++;
	if (!stash[i] || !stash[i + 1])
		return (free(stash), NULL);
	i++;
	str = malloc(ft_strlen(stash + i) + 1);
	if (!str)
		return (free(stash), NULL);
	j = 0;
	while (stash[i])
		str[j++] = stash[i++];
	str[j] = '\0';
	return (free(stash), str);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (read(fd, 0, 0) < 0)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = read_to_stash(fd, stash, BUFFER_SIZE);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	if (!line)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = trim_stash(stash);
	return (line);
}
