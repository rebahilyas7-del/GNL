/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irebah <irebah@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:48:05 by irebah            #+#    #+#             */
/*   Updated: 2026/11/27 11:50:31 by irebah           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <stdlib.h>
# include <stdint.h>
# include <unistd.h>

size_t	ft_strlen(const char *s);
char	*get_first(char *s);
char	*get_next(char *s);
char	*ft_strjoin(char const *s1, char const *s2);
char	*get_next_line(int fd);
char	*free_func(char **store, char *buffer);
char	*ret_line(char **store, char *buffer);
char	*check_read(char **store, char *buffer, ssize_t bytes_num);
char	*read_line(char **store, char *buffer, int fd);

#endif