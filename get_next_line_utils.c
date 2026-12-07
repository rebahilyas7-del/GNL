/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irebah <irebah@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:03:27 by irebah            #+#    #+#             */
/*   Updated: 2026/11/26 12:01:52 by irebah           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*free_func(char **store, char *buffer)
{
	free(*store);
	*store = NULL;
	free(buffer);
	return (NULL);
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*get_first(char *s)
{
	size_t	i;
	size_t	j;
	char	*store;

	if (!*s)
		return (NULL);
	i = 0;
	while (s[i] && s[i] != '\n')
		i++;
	if (s[i] == '\n')
		i++;
	store = malloc(i + 1);
	if (!store)
		return (NULL);
	j = 0;
	while (j < i)
	{
		store[j] = s[j];
		j++;
	}
	store[j] = '\0';
	return (store);
}

char	*get_next(char *s)
{
	size_t	i;
	size_t	j;
	char	*store;

	if (!s)
		return (NULL);
	j = 0;
	i = ft_strlen(s);
	while (s[j] && s[j] != '\n')
		j++;
	store = malloc(i - j);
	if (!store)
		return (NULL);
	j++;
	i = 0;
	while (s[j] != '\0')
	{
		store[i++] = s[j++];
	}
	store[i] = '\0';
	return (store);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*p;
	size_t	i;
	size_t	j;
	size_t	lens1;
	size_t	lens2;

	lens1 = ft_strlen(s1);
	lens2 = ft_strlen(s2);
	if (!s1 || !s2)
		return (NULL);
	if (lens2 == SIZE_MAX || lens1 > SIZE_MAX - lens2 - 1)
		return (NULL);
	p = malloc(lens2 + lens1 + 1);
	if (!p)
		return (0);
	i = 0;
	j = 0;
	while (s1[j])
		p[i++] = s1[j++];
	j = 0;
	while (s2[j])
		p[i++] = s2[j++];
	p[i] = '\0';
	return (p);
}
