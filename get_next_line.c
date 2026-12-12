/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kwiktori <kwiktori@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:05:46 by kwiktori          #+#    #+#             */
/*   Updated: 2026/12/12 15:06:54 by kwiktori         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_loop(int fd, char *stash, char *buffer)
{
	size_t	len;
	size_t	cap;
	ssize_t	bytes;

	len = gnl_strlen(stash);
	cap = len + 1;
	bytes = 1;
	while (bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (gnl_clear(&stash));
		if (bytes > 0)
		{
			buffer[bytes] = '\0';
			stash = gnl_join(stash, buffer, &len, &cap);
			if (!stash || gnl_strchr(buffer, '\n'))
				return (stash);
		}
	}
	return (stash);
}

static char	*read_until_newline(int fd, char *stash)
{
	char	*buffer;

	if (gnl_strchr(stash, '\n'))
		return (stash);
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (gnl_clear(&stash));
	stash = read_loop(fd, stash, buffer);
	free(buffer);
	return (stash);
}

static char	*extract_line(const char *stash)
{
	char	*line;
	size_t	i;
	size_t	len;

	len = 0;
	while (stash[len] && stash[len] != '\n')
		len++;
	if (stash[len] == '\n')
		len++;
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = stash[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

static char	*keep_remainder(char *stash)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i] || !stash[i + 1])
		return (gnl_clear(&stash));
	i++;
	j = 0;
	while (stash[i])
	{
		stash[j] = stash[i];
		j++;
		i++;
	}
	stash[j] = '\0';
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (gnl_clear(&stash));
	stash = read_until_newline(fd, stash);
	if (!stash || !*stash)
		return (gnl_clear(&stash));
	line = extract_line(stash);
	if (!line)
		return (gnl_clear(&stash));
	stash = keep_remainder(stash);
	return (line);
}
