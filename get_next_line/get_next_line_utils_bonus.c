/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 10:55:38 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/25 10:56:27 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *str)
{
	int	count;

	if (!str)
		return (0);
	count = 0;
	while (*(str + count))
		count++;
	return (count);
}

char	*ft_strchr(const char *s, int c)
{
	unsigned char	target;

	if (!s)
		return (NULL);
	target = (unsigned char)c;
	while (*s)
	{
		if ((unsigned char)*s == target)
			return ((char *)s);
		s++;
	}
	if (target == '\0')
		return ((char *)s);
	return (NULL);
}

char	*ft_strjoin(char *s1, char const *s2)
{
	char	*new_str;
	int		j;
	int		i;
	int		len1;
	int		len2;

	if (!s2)
		return (free(s1), NULL);
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	i = -1;
	j = -1;
	new_str = malloc(sizeof(char) * (len1 + len2 + 1));
	if (!new_str)
		return (free(s1), NULL);
	while (++i < len1)
		new_str[i] = s1[i];
	while (++j < len2)
		new_str[i + j] = s2[j];
	new_str[len1 + len2] = '\0';
	free(s1);
	return (new_str);
}

char	*dup_from_index(char *buf, size_t start)
{
	char	*rest;
	size_t	i;
	size_t	len;

	len = ft_strlen(buf + start);
	if (len == 0)
		return (free(buf), NULL);
	rest = (char *)malloc(sizeof(char) * (len + 1));
	if (!rest)
	{
		free(buf);
		return (NULL);
	}
	i = 0;
	while (i < len)
	{
		rest[i] = buf[start + i];
		i++;
	}
	rest[i] = '\0';
	free(buf);
	return (rest);
}

char	*trim_buf(char *buf)
{
	size_t	i;

	if (!buf)
		return (NULL);
	i = 0;
	while (buf[i] && buf[i] != '\n')
		i++;
	if (!buf[i])
	{
		free(buf);
		return (NULL);
	}
	return (dup_from_index(buf, i + 1));
}
