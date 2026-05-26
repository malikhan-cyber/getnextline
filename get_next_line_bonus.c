/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alkhan <alkhan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/23 14:17:07 by alkhan            #+#    #+#             */
/*   Updated: 2026/05/23 15:42:33 by alkhan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line(int fd)
{
	static char	*buffer[1024];
	char		*line;
	int			read_check;

	if (fd < 0 || BUFFER_SIZE < 0)
		return (NULL);
	if (!buffer[fd])
	{
		buffer[fd] = ft_strdup("");
		if (!buffer[fd])
			return (free(buffer[fd]), NULL);
	}
	read_check = read_until_newline(&buffer[fd], fd);
	if (read_check == -1)
		return (free(buffer[fd]), buffer[fd] = NULL, NULL);
	line = get_newline(&buffer[fd]);
	return (line);
}

int	read_until_newline(char **buffer, int fd)
{
	char	*tempbuffer;
	int		bytes_read;

	bytes_read = 1;
	tempbuffer = malloc(BUFFER_SIZE + 1);
	if (!tempbuffer)
		return (free(tempbuffer), -1);
	while (!ft_strchr(*buffer, SEARCH_CHAR) && bytes_read > 0)
	{
		bytes_read = read(fd, tempbuffer, BUFFER_SIZE);
		if (bytes_read <= 0)
			break ;
		tempbuffer[bytes_read] = '\0';
		if (join_buffer(buffer, tempbuffer) == -1)
			return (free(tempbuffer), tempbuffer = NULL, -1);
	}
	free(tempbuffer);
	if (bytes_read < 0)
		return (-1);
	if (bytes_read < BUFFER_SIZE)
		return (0);
	return (1);
}

char	*get_newline(char **buffer)
{
	char	*line;
	int		len;
	char	*ptr;

	if (!*buffer)
		return (NULL);
	if (!*buffer || **buffer == '\0')
	{
		free(*buffer);
		*buffer = (NULL);
		return (NULL);
	}
	ptr = ft_strchr(*buffer, SEARCH_CHAR);
	if (ptr == NULL)
		return (line = ft_strdup(*buffer), free(*buffer), *buffer = NULL, line);
	len = ptr - *buffer + 1;
	line = malloc(len + 1);
	if (!line)
		return (free(line), free(*buffer), *buffer = NULL, NULL);
	ft_memcpy(line, *buffer, len);
	line[len] = '\0';
	if (update_buffer(buffer, ptr) == -1)
		return (free(line), free(*buffer), *buffer = NULL, line = NULL, NULL);
	return (line);
}

int	join_buffer(char **buffer, char *tempbuffer)
{
	char	*oud;
	char	*joined;

	oud = *buffer;
	joined = ft_strjoin(oud, tempbuffer);
	if (!joined)
		return (free(*buffer), *buffer = NULL, -1);
	free(oud);
	oud = NULL;
	*buffer = joined;
	return (1);
}

int	update_buffer(char **buffer, char *ptr)
{
	char	*rest;

	if (*(ptr + 1) == '\0')
	{
		free(*buffer);
		*buffer = NULL;
		return (1);
	}
	rest = ft_strdup(ptr + 1);
	if (!rest)
		return (free(rest), -1);
	free(*buffer);
	*buffer = rest;
	return (1);
}

// int	main(void)
// {
// 	int fd1;
// 	int fd2;
// 	char *line;
//
// 	fd1 = open("test1.txt", O_RDONLY);
// 	fd2 = open("test2.txt", O_RDONLY);
// 	while (1)
// 	{
// 		line = get_next_line(fd1);
// 		if (!line)
// 			break ;
// 		printf("fd1: %s", line);
// 		free(line);
// 		line = get_next_line(fd2);
// 		if (!line)
// 			break ;
// 		printf("fd2: %s", line);
// 		free(line);
// 	}
// 	close(fd1);
// 	close(fd2);
// 	return (0);
// }