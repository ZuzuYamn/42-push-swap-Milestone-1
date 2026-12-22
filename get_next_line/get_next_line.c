/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 08:47:06 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/28 08:44:15 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_until_nextline(int fd, char *buf)
{
	char	*res;
	ssize_t	bytes;

	res = malloc((size_t)BUFFER_SIZE + 1);
	if (!res)
		return (free(buf), NULL);
	bytes = 1;
	while (bytes > 0)
	{
		bytes = read(fd, res, BUFFER_SIZE);
		if (bytes < 0)
			return (free(buf), free(res), NULL);
		if (bytes == 0)
			break ;
		res[bytes] = '\0';
		buf = ft_strjoin(buf, res);
		if (!buf)
			return (free(res), NULL);
		if (ft_strchr(res, '\n'))
			break ;
	}
	free(res);
	return (buf);
}

static size_t	get_line_len(const char *buf)
{
	size_t	len;

	len = 0;
	while (buf[len] && buf[len] != '\n')
		len++;
	if (buf[len] == '\n')
		len++;
	return (len);
}

static char	*check_line(char *buf)
{
	char	*line;
	size_t	i;
	size_t	len;

	if (!buf || !buf[0])
		return (NULL);
	len = get_line_len(buf);
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = buf[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*buf;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buf = read_until_nextline(fd, buf);
	if (!buf)
	{
		buf = NULL;
		return (NULL);
	}
	line = check_line(buf);
	if (!line)
	{
		free(buf);
		buf = NULL;
		return (NULL);
	}
	buf = trim_buf(buf);
	return (line);
}

// #include <fcntl.h>
// #include <stdio.h>
// #include <stdlib.h>
// #include <unistd.h>
// #include "get_next_line.h"

// static void	read_all_lines(int fd)
// {
// 	char	*line;
// 	int		line_num;

// 	line_num = 1;
// 	while (1)
// 	{
// 		line = get_next_line(fd);
// 		if (!line)
// 			break ;
// 		printf("Line %d: %s", line_num, line);
// 		free(line);
// 		line_num++;
// 	}
// }

// int	main(int argc, char **argv)
// {
// 	int	fd;

// 	if (argc == 1)
// 	{
// 		read_all_lines(0);
// 		return (0);
// 	}
// 	fd = open(argv[1], O_RDONLY);
// 	if (fd < 0)
// 	{
// 		perror("open");
// 		return (1);
// 	}
// 	read_all_lines(fd);
// 	close(fd);
// 	return (0);
// }