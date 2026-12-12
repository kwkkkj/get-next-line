/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kwiktori <kwiktori@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:06:22 by kwiktori          #+#    #+#             */
/*   Updated: 2026/12/12 15:06:25 by kwiktori         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	gnl_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s && s[i])
		i++;
	return (i);
}

char	*gnl_strchr(const char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if ((char)c == '\0')
		return ((char *)s);
	return (NULL);
}

char	*gnl_clear(char **stash)
{
	free(*stash);
	*stash = NULL;
	return (NULL);
}

static char	*grow(char *stash, size_t len, size_t *cap, size_t need)
{
	char	*new;
	size_t	i;

	if (*cap <= (size_t)-1 / 2)
		*cap *= 2;
	if (*cap < need)
		*cap = need;
	new = malloc(*cap);
	if (!new)
		return (gnl_clear(&stash));
	i = 0;
	while (i < len)
	{
		new[i] = stash[i];
		i++;
	}
	free(stash);
	return (new);
}

char	*gnl_join(char *stash, const char *buffer, size_t *len, size_t *cap)
{
	size_t	n;
	size_t	i;

	n = gnl_strlen(buffer);
	if (n > (size_t)-1 - *len - 1)
		return (gnl_clear(&stash));
	if (!stash || *len + n + 1 > *cap)
		stash = grow(stash, *len, cap, *len + n + 1);
	if (!stash)
		return (NULL);
	i = 0;
	while (i < n)
	{
		stash[*len + i] = buffer[i];
		i++;
	}
	*len += n;
	stash[*len] = '\0';
	return (stash);
}
