/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: felix <felix@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/26 20:58:56 by imelkonj          #+#    #+#             */
/*   Updated: 2026/12/07 19:50:48 by felix            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
//#include <stdio.h>

static int	ft_fill_stash(int fd, char *buf, char **stash)
{
	char	*tmp;
	ssize_t	n;

	while (!ft_strchr_gnl(*stash, '\n'))
	{
		n = read(fd, buf, BUFFER_SIZE);
		if (n < 0)
			return (0);
		if (n == 0)
			break ;
		buf[n] = '\0';
		tmp = ft_strjoin_gnl(*stash, buf);
		if (!tmp)
			return (0);
		free(*stash);
		*stash = tmp;
	}
	return (1);
}

static char	*ft_line_handler(char **stash)
{
	char	*newline;
	char	*line;
	char	*rest;

	if (!stash || !*stash)
		return (free(*stash), *stash = NULL, NULL);
	newline = ft_strchr_gnl(*stash, '\n');
	if (!newline)
	{
		line = ft_substr_gnl(*stash, 0, ft_strlen_gnl(*stash));
		return (free(*stash), *stash = NULL, line);
	}
	line = ft_substr_gnl(*stash, 0, newline - *stash + 1);
	if (*(newline + 1))
		rest = ft_substr_gnl(*stash, newline - *stash + 1,
				ft_strlen_gnl(newline + 1));
	else
		rest = NULL;
	free(*stash);
	*stash = rest;
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*buf;

	if (fd == -1)
		return (free(stash), stash = NULL, NULL);
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	if (!ft_fill_stash(fd, buf, &stash))
		return (free(buf), free(stash), stash = NULL, NULL);
	free(buf);
	return (ft_line_handler(&stash));
}
