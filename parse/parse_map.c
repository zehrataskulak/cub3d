/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kevseragdas                                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 00:00:00 by kevseragdas       #+#    #+#             */
/*   Updated: 2026/12/03 00:00:00 by kevseragdas      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

static int	append_row(char *line, t_mapdata *data)
{
	char	**rows;
	int		i;

	rows = malloc(sizeof(char *) * ((size_t)data->map_height + 2));
	if (!rows)
		return (parse_error("Cannot allocate map rows"));
	i = -1;
	while (++i < data->map_height)
		rows[i] = data->map[i];
	rows[i] = ft_strdup(line);
	rows[i + 1] = NULL;
	if (!rows[i])
	{
		free(rows);
		return (parse_error("Cannot allocate map row"));
	}
	free(data->map);
	data->map = rows;
	data->map_height++;
	return (0);
}

int	parse_map_line(char *line, t_parse *state, t_mapdata *data)
{
	size_t	length;

	if (!*line)
	{
		state->map_ended = 1;
		return (0);
	}
	if (state->map_ended)
		return (parse_error("Nonempty content after a map separator"));
	if (parse_identifier(parse_skip_space(line)) >= 0)
		return (parse_error("Scene identifiers must appear before the map"));
	length = ft_strlen(line);
	if (length > INT_MAX || data->map_height == INT_MAX)
		return (parse_error("Map dimensions are too large"));
	if (append_row(line, data))
		return (1);
	if ((int)length > data->map_width)
		data->map_width = length;
	return (0);
}
