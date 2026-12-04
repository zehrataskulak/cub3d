/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_scene.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kevseragdas                                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 00:00:00 by kevseragdas       #+#    #+#             */
/*   Updated: 2026/12/03 00:00:00 by kevseragdas      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

static char	*next_line(char **cursor)
{
	char	*line;
	char	*newline;
	size_t	length;

	line = *cursor;
	newline = ft_strchr(line, '\n');
	*cursor = NULL;
	if (newline)
	{
		*newline = '\0';
		*cursor = newline + 1;
	}
	length = ft_strlen(line);
	if (length && line[length - 1] == '\r')
		line[length - 1] = '\0';
	return (line);
}

static int	parse_line(char *line, t_parse *state, t_mapdata *data)
{
	char	*trimmed;

	if (state->map_started)
		return (parse_map_line(line, state, data));
	trimmed = parse_skip_space(line);
	if (!*trimmed)
		return (0);
	if (parse_identifier(trimmed) >= 0)
		return (parse_header(trimmed, state, data));
	if (state->seen != PARSE_ALL_FIELDS)
		return (parse_error("Unknown identifier or missing scene fields"));
	if (!ft_strchr("01NSEW", *trimmed))
		return (parse_error("Unknown identifier or invalid map start"));
	state->map_started = 1;
	return (parse_map_line(line, state, data));
}

static int	parse_lines(char *content, t_mapdata *data)
{
	t_parse	state;
	char	*line;

	ft_bzero(&state, sizeof(state));
	while (content && *content)
	{
		line = next_line(&content);
		if (parse_line(line, &state, data))
			return (1);
	}
	if (state.seen != PARSE_ALL_FIELDS)
		return (parse_error("Missing scene fields (NO, SO, WE, EA, F, C)"));
	if (!data->map_height)
		return (parse_error("Missing map"));
	return (parse_validate_map(data));
}

int	parse_scene(const char *path, t_mapdata *data)
{
	char	*content;
	int		status;

	ft_bzero(data, sizeof(*data));
	content = NULL;
	status = parse_load_file(path, &content);
	if (!status)
		status = parse_lines(content, data);
	free(content);
	if (status)
		parse_free_scene(data);
	return (status);
}
