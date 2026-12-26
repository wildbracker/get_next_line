/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amalaini <amalaini@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:14:40 by amalaini          #+#    #+#             */
/*   Updated: 2026/12/26 01:12:02 by amalaini         ###   ########.fr       */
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
char	*upstr(char *s, int rd)
{
	char	*str;
	int		i;

	while (s && s[i++])
		;
	if (rd == 0 && !ft_strchr(s, '\n'))
	{
		str = ft_strjoin(s, str, i);
		return (free(s), str);
	}
	str = ft_substr(s, ft_strchr(s, '\n') + 1 - s, BUFFER_SIZE);
	return (free(s), str);
}
char	*get_next_line(int fd)
{
	static char	*stored;
	size_t		len;
	char		*line;
	int			rd;

	len = 0;
	line = NULL;
	if (fd < 0)
		return (NULL);
	while (stored && stored[len++])
		;
	if ((rd = rread(&stored, fd, len)) < 0)
		return (NULL);
	if (*stored)
	{
		if (ft_strchr(stored, '\n'))
			line = ft_substr(stored, 0, ft_strchr(stored, '\n') + 1 - stored);
		else
			line = stored;
	}
	stored = upstr(stored, rd);
	return (line);
}
