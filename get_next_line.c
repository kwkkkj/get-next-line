/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kwiktori <kwiktori@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:10:34 by kwiktori          #+#    #+#             */
/*   Updated: 2026/12/07 15:10:37 by kwiktori         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_buffer(int fd, char *text, char *buffer)
{
	ssize_t	bytes_read;
	char	*temp;

	bytes_read = read(fd, buffer, BUFFER_SIZE);
	if (bytes_read == -1)
		return (free(text), NULL);
	buffer[bytes_read] = '\0';
	temp = ft_join_and_free(text, buffer);
	return (temp);
}

char	*read_first_line(int fd, char *text)
{
	char	*buffer;

	if (!text)
		text = ft_calloc(1, 1);
	if (!text)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free(text), NULL);
	while (!ft_strchr(text, '\n'))
	{
		text = read_buffer(fd, text, buffer);
		if (!text || !text[0])
			break ;
	}
	free(buffer);
	return (text);
}

char	*get_line(char *text)
{
	int		i;
	char	*str;

	if (!text || !text[0])
		return (NULL);
	i = 0;
	while (text[i] && text[i] != '\n')
		i++;
	str = ft_calloc(i + 2, sizeof(char));
	if (!str)
		return (NULL);
	i = 0;
	while (text[i] && text[i] != '\n')
	{
		str[i] = text[i];
		i++;
	}
	if (text[i] == '\n')
		str[i++] = '\n';
	str[i] = '\0';
	return (str);
}

char	*get_next_line(int fd)
{
	char		*output_text;
	static char	*text;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	text = read_first_line(fd, text);
	if (!text)
		return (NULL);
	output_text = get_line(text);
	if (!output_text)
		return (free(text), text = NULL, NULL);
	text = clean_first_line(text);
	return (output_text);
}
