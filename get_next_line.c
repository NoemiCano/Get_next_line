/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncano-co <ncano-co@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 11:56:21 by ncano-co          #+#    #+#             */
/*   Updated: 2026/12/07 16:16:26 by ncano-co         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

// Read up to buffer_size and store what is read in remaining
static int	read_chunk(int fd, char **remaining, char *buf)
{
	ssize_t	nbytes;
	char	*temp;

	nbytes = read(fd, buf, BUFFER_SIZE);
	if (nbytes == 0)
		return (0);
	if (nbytes < 0)
		return (-1);
	buf[nbytes] = '\0';
	temp = ft_strjoin(*remaining, buf);
	if (!temp)
		return (-1);
	free(*remaining);
	*remaining = temp;
	return (1);
}

// Call read_chunk until a line break or returns 0
static int	read_file(int fd, char **remaining)
{
	char	*buf;
	int		result;

	buf = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buf)
		return (0);
	while (!ft_strchr(*remaining, '\n'))
	{
		result = read_chunk(fd, remaining, buf);
		if (result <= 0)
		{
			free(buf);
			return (result == 0);
		}
	}
	free(buf);
	return (1);
}

//Extract from the beginning of 'remaining' up to the first line break
static char	*extract_line(char *remaining)
{
	size_t	i;
	char	*line;

	i = 0;
	while (remaining[i] && remaining[i] != '\n')
		i++;
	if (remaining[i] == '\n')
		i++;
	line = malloc(sizeof(char) * (i + 1));
	if (!line)
		return (NULL);
	i = 0;
	while (remaining[i] && remaining[i] != '\n')
	{
		line[i] = remaining[i];
		i++;
	}
	if (remaining[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

// Locate the end of the line and preserve what has not yet been returned
static char	*update_remaining(char *remaining)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (remaining[i] && remaining[i] != '\n')
		i++;
	if (remaining[i] == '\n')
		i++;
	j = 0;
	while (remaining[i])
	{
		remaining[j] = remaining[i];
		j++;
		i++;
	}
	remaining[j] = '\0';
	return (remaining);
}

char	*get_next_line(int fd)
{
	static char	*remaining;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!remaining)
		remaining = ft_strdup("");
	if (!remaining || !read_file(fd, &remaining))
	{
		free(remaining);
		remaining = NULL;
		return (NULL);
	}
	if (remaining[0] == '\0')
	{
		free(remaining);
		remaining = NULL;
		return (NULL);
	}
	line = extract_line(remaining);
	if (!line)
		return (NULL);
	update_remaining(remaining);
	return (line);
}
