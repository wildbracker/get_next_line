/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amalaini <amalaini@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:14:40 by amalaini          #+#    #+#             */
/*   Updated: 2026/12/05 20:47:25 by amalaini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	rread(char **s, int fd, size_t *len)
{
	char	*new;
	int		rd;

	rd = 1;
	new = ft_calloc(sizeof(char), BUFFER_SIZE + 1);
	while (rd > 0 && !(ft_strchr(new, '\n')))
	{
		*s = ft_strjoin(*s, new, *len);
		new = ft_calloc(sizeof(char), BUFFER_SIZE + 1);
		rd = read(fd, new, BUFFER_SIZE);
		while (*s && *s[(*len)++])
			;
	}
	*s = ft_strjoin(*s, new, *len);
	free(new);
	return (rd ? (int)*len : rd);
}
void	upstr(char **s)
{
	*s = ft_substr(*s, ft_strchr(*s, '\n') + 1 - *s, BUFFER_SIZE);
}
char	*retline(char *s)
{
	return (ft_substr(s, 0, ft_strchr(s, '\n') - s));
}
char	*get_next_line(int fd)
{
	static char	*stored;
	size_t		len;
	char		*line;

	len = 0;
	while (stored && stored[len++])
		;
	if (rread(&stored, fd, &len) <= 0)
		return (NULL);
	line = retline(stored);
	upstr(&stored);
	return (line);
}
