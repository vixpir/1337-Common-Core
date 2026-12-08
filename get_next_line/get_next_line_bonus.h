/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lilyass <lilyass@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:35:11 by lilyass           #+#    #+#             */
/*   Updated: 2026/12/08 21:24:33 by lilyass          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# ifndef FD_MAX
#  define FD_MAX 1048576
# endif

# include <stdlib.h>
# include <unistd.h>

// Function prototypes
char	*get_next_line(int fd);

// Utility function prototypes
char	*ft_strchr(const char *s, int c);
char	*ft_strjoin_free(char *stash, char *buf);
size_t	ft_strlen(const char *s);

#endif
