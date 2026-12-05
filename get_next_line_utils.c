/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amalaini <amalaini@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:15:09 by amalaini          #+#    #+#             */
/*   Updated: 2026/12/05 10:30:28 by amalaini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	*ft_bzero(void *s, size_t n)
{
	size_t			i;
	unsigned char	*str;

	str = (unsigned char *)s;
	i = 0;
	while (i < n)
		str[i++] = 0;
	return (s);
}

void	*ft_calloc(size_t nmemb, size_t size)
{
	size_t	c;
	void	*p;

	c = nmemb * size;
	if (nmemb && size)
	{
		if (c / nmemb != size)
			return (NULL);
	}
	else
		return (malloc(1));
	p = malloc(c);
	if (p)
		ft_bzero(p, c);
	return (p);
}

char	*ft_strchr(const char *s, int c)
{
	int		i;
	char	c0;

	c0 = (char)c;
	i = 0;
	while (1)
	{
		if (s[i] == c0)
			return ((char *)s + i);
		if (s[i] == 0)
			break ;
		i++;
	}
	return (NULL);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*str;
	size_t	slen;
	size_t	min;
	int		i;

	if (!s)
		return (free(s), "");
	slen = 0;
	while (s[slen++])
		;
	if (start > slen)
		return (free(s), "");
	if (len > slen - start)
		min = slen - start;
	else
		min = len;
	str = ft_calloc(sizeof(char), min + 1);
	i = 0;
	while (str && i < min)
		str[i] = s[i];
	return (free(s), str);
}
char	*ft_strjoin(char const *s1, char const *s2, int len)
{
	char	*res;
	size_t	i;
	size_t	j;

	res = NULL;
	if (s1 && s2)
		res = ft_calloc(sizeof(char), len + BUFFER_SIZE + 1);
	else if (s1)
		return (s1);
	else if (s2)
		return (s2);
	i = 0;
	while (res && s1[i])
		res[i] = s1[i++];
	j = 0;
	while (res && s2[j])
		res[i++] = s2[j++];
	free(s1);
	free(s2);
	return (res);
}
