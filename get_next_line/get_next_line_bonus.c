/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 10:52:34 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/25 11:06:54 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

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
	static char	*buf[OPEN_MAX];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= OPEN_MAX)
		return (NULL);
	buf[fd] = read_until_nextline(fd, buf[fd]);
	if (!buf[fd])
		return (NULL);
	line = check_line(buf[fd]);
	if (!line)
	{
		free(buf[fd]);
		buf[fd] = NULL;
		return (NULL);
	}
	buf[fd] = trim_buf(buf[fd]);
	return (line);
}

// #include <fcntl.h>
// #include <stdio.h>
// #include <stdlib.h>
// #include <unistd.h>
// #include "get_next_line_bonus.h"

// static void	close_fds(int *fds, int count)
// {
// 	int	i;

// 	i = 0;
// 	while (i < count)
// 	{
// 		if (fds[i] >= 0)
// 			close(fds[i]);
// 		i++;
// 	}
// }

// static int	open_files(int argc, char **argv, int **out_fds)
// {
// 	int	*fds;
// 	int	count;
// 	int	i;

// 	count = argc - 1;
// 	fds = malloc(sizeof(int) * (size_t)count);
// 	if (!fds)
// 		return (-1);
// 	i = 0;
// 	while (i < count)
// 	{
// 		fds[i] = open(argv[i + 1], O_RDONLY);
// 		if (fds[i] < 0)
// 			perror(argv[i + 1]);
// 		i++;
// 	}
// 	*out_fds = fds;
// 	return (count);
// }

// static void	read_interleaved(int *fds, char **labels, int count)
// {
// 	char	*line;
// 	int		active;
// 	int		i;

// 	active = 1;
// 	while (active)
// 	{
// 		active = 0;
// 		i = 0;
// 		while (i < count)
// 		{
// 			if (fds[i] >= 0)
// 			{
// 				line = get_next_line(fds[i]);
// 				if (line)
// 				{
// 					printf("[%s | fd=%d]: %s", labels[i], fds[i], line);
// 					free(line);
// 					active = 1;
// 				}
// 			}
// 			i++;
// 		}
// 	}
// }

// int	main(int argc, char **argv)
// {
// 	int		*fds;
// 	char	*line;
// 	int		count;

// 	if (argc == 1)
// 	{
// 		while (1)
// 		{
// 			line = get_next_line(0);
// 			if (!line)
// 				break ;
// 			printf("[stdin | fd=0]: %s", line);
// 			free(line);
// 		}
// 		return (0);
// 	}
// 	count = open_files(argc, argv, &fds);
// 	if (count < 0)
// 		return (1);
// 	read_interleaved(fds, argv + 1, count);
// 	close_fds(fds, count);
// 	free(fds);
// 	return (0);
// }