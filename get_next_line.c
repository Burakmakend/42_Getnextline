/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: burozdem <burozdem@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 15:03:19 by burozdem          #+#    #+#             */
/*   Updated: 2025/07/25 22:27:55 by burozdem         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <unistd.h>
#include <stdlib.h>

static char	*extract_line(char *buffer)
{
	size_t	len;
	char	*line;
	size_t	i;

	if (!buffer || !buffer[0])
		return (NULL);
	len = gnl_len_to_nl(buffer);
	line = malloc(sizeof(char) * (len + 1));
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = buffer[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

static	char	*save_remainder(char *buffer)
{
	size_t	i;
	size_t	j;
	char	*remainder;

	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (!buffer[i])
	{
		free(buffer);
		return (NULL);
	}
	i++;
	remainder = malloc(gnl_strlen(buffer + i) + 1);
	if (!remainder)
		return (NULL);
	j = 0;
	while (buffer[i])
		remainder[j++] = buffer[i++];
	remainder[j] = '\0';
	free(buffer);
	return (remainder);
}

static int	read_and_append(int fd, char **buffer)
{
	char		*temp;
	ssize_t		bytes_read;

	temp = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!temp)
		return (-1);
	bytes_read = 1;
	while (!gnl_strchr(*buffer, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, temp, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(temp);
			free(*buffer);
			*buffer = NULL;
			return (-1);
		}
		temp[bytes_read] = '\0';
		*buffer = gnl_strjoin(*buffer, temp);
	}
	free(temp);
	return (0);
}

char	*get_next_line(int fd)
{
	static char	*buffer = NULL;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (read_and_append(fd, &buffer) == -1)
		return (NULL);
	line = extract_line(buffer);
	buffer = save_remainder(buffer);
	if (!buffer || !*buffer)
	{
		free(buffer);
		buffer = NULL;
	}
	return (line);
}
