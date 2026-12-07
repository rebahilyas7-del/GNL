/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irebah <irebah@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:48:13 by irebah            #+#    #+#             */
/*   Updated: 2026/11/27 15:57:48 by irebah           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ret_line(char **store, char *buffer)
{
	char		*line;
	char		*tmp;

	line = get_first(*store);
	if (!line)
		return (free_func(store, buffer));
	tmp = get_next(*store);
	if (!tmp)
	{
		free(line);
		return (free_func(store, buffer));
	}
	free(*store);
	*store = tmp;
	free(buffer);
	return (line);
}

char	*check_read(char **store, char *buffer, ssize_t bytes_num)
{
	char	*tmp;

	if (bytes_num == -1)
		return (free_func(store, buffer));
	if (bytes_num == 0)
	{
		if (!*store || !(*store)[0])
			return (free_func(store, buffer));
		tmp = *store;
		*store = NULL;
		free(buffer);
		return (tmp);
	}
	return (NULL);
}

char	*read_line(char **store, char *buffer, int fd)
{
	size_t	i;
	ssize_t	bytes_num;
	char	*tmp;

	while (1)
	{
		i = 0;
		while ((*store)[i])
		{
			if ((*store)[i] == '\n')
				return (ret_line(store, buffer));
			i++;
		}
		bytes_num = read(fd, buffer, BUFFER_SIZE);
		if (bytes_num <= 0)
			return (check_read(store, buffer, bytes_num));
		if (bytes_num > 0)
			buffer[bytes_num] = '\0';
		tmp = ft_strjoin(*store, buffer);
		if (!tmp)
			return (free_func(store, buffer));
		free(*store);
		*store = tmp;
	}
}

char	*get_next_line(int fd)
{
	char		*buffer;
	static char	*store[1024];

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!store[fd])
	{
		store[fd] = malloc(1);
		if (!store[fd])
			return (NULL);
		store[fd][0] = '\0';
	}
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (free_func(&store[fd], buffer));
	return (read_line(&store[fd], buffer, fd));
}
