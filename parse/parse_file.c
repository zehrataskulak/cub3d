/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kevseragdas                                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 00:00:00 by kevseragdas       #+#    #+#             */
/*   Updated: 2026/12/03 00:00:00 by kevseragdas      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

static int	append_chunk(char **content, char *buffer, int bytes)
{
	char	*joined;

	if (ft_memchr(buffer, '\0', bytes))
		return (parse_error("Scene contains a NUL byte"));
	if (ft_strlen(*content) >= (size_t)(INT_MAX - bytes))
		return (parse_error("Scene is too large"));
	buffer[bytes] = '\0';
	joined = ft_strjoin(*content, buffer);
	if (!joined)
		return (parse_error("Cannot allocate scene content"));
	free(*content);
	*content = joined;
	return (0);
}

static int	read_content(int fd, char **content)
{
	char	buffer[PARSE_READ_SIZE + 1];
	int		bytes;

	*content = ft_strdup("");
	if (!*content)
		return (parse_error("Cannot allocate scene content"));
	bytes = read(fd, buffer, PARSE_READ_SIZE);
	while (bytes > 0)
	{
		if (append_chunk(content, buffer, bytes))
			return (1);
		bytes = read(fd, buffer, PARSE_READ_SIZE);
	}
	if (bytes < 0)
		return (parse_error("Cannot read scene file"));
	return (0);
}

int	parse_load_file(const char *path, char **content)
{
	size_t	length;
	int		fd;
	int		status;

	length = ft_strlen(path);
	if (length < 4 || ft_strncmp(path + length - 4, ".cub", 5))
		return (parse_error("Scene file must have a .cub extension"));
	fd = open(path, O_RDONLY | O_NONBLOCK);
	if (fd < 0)
		return (parse_error("Cannot open scene file"));
	status = read_content(fd, content);
	close(fd);
	return (status);
}
