/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_texture.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kevseragdas                                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 00:00:00 by kevseragdas       #+#    #+#             */
/*   Updated: 2026/12/03 00:00:00 by kevseragdas      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

int	parse_texture(char *value, char **texture)
{
	char	byte;
	int		fd;
	int		bytes;

	*texture = ft_strtrim(value, " \t");
	if (!*texture)
		return (parse_error("Cannot allocate texture path"));
	if (!**texture)
		return (parse_error("Missing texture path"));
	fd = open(*texture, O_RDONLY | O_NONBLOCK);
	if (fd < 0)
		return (parse_error("Cannot open texture file"));
	bytes = read(fd, &byte, 1);
	close(fd);
	if (bytes != 1)
		return (parse_error("Texture file is empty or unreadable"));
	return (0);
}
