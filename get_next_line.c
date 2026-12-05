/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amalaini <amalaini@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:14:40 by amalaini          #+#    #+#             */
/*   Updated: 2026/12/05 22:15:42 by amalaini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	rread(char **s, int fd, size_t len)
{
	char	*new;
	int		rd;

	rd = 1;
	new = ft_calloc(sizeof(char), BUFFER_SIZE + 1);
	while (rd > 0 && !(ft_strchr(new, '\n')))
	{
		*s = ft_strjoin(*s, new, len);
		new = ft_calloc(sizeof(char), BUFFER_SIZE + 1);
		if (new)
			rd = read(fd, new, BUFFER_SIZE);
		while (*s && (*s)[len++])
			;
	}
	*s = ft_strjoin(*s, new, len);
	return (rd);
}
char	*upstr(char *s)
{
	char	*str;

	str = ft_substr(s, ft_strchr(s, '\n') + 1 - s, BUFFER_SIZE);
	return (free(s), str);
}
char	*get_next_line(int fd)
{
	static char	*stored;
	size_t		len;
	char		*line;

	len = 0;
	if (fd < 0)
		return (NULL);
	while (stored && stored[len++])
		;
	if (rread(&stored, fd, len) < 0)
		return (NULL);
	line = ft_substr(stored, 0, ft_strchr(stored, '\n') - stored);
	stored = upstr(stored);
	return (line);
}
