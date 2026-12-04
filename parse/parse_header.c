/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_header.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kevseragdas                                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 00:00:00 by kevseragdas       #+#    #+#             */
/*   Updated: 2026/12/03 00:00:00 by kevseragdas      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

int	parse_identifier(char *line)
{
	if (!ft_strncmp(line, "NO", 2) && parse_is_space(line[2]))
		return (0);
	if (!ft_strncmp(line, "SO", 2) && parse_is_space(line[2]))
		return (1);
	if (!ft_strncmp(line, "WE", 2) && parse_is_space(line[2]))
		return (2);
	if (!ft_strncmp(line, "EA", 2) && parse_is_space(line[2]))
		return (3);
	if (line[0] == 'F' && parse_is_space(line[1]))
		return (4);
	if (line[0] == 'C' && parse_is_space(line[1]))
		return (5);
	return (-1);
}

static char	**texture_slot(t_mapdata *data, int id)
{
	if (id == 0)
		return (&data->tex_no);
	if (id == 1)
		return (&data->tex_so);
	if (id == 2)
		return (&data->tex_we);
	return (&data->tex_ea);
}

int	parse_header(char *line, t_parse *state, t_mapdata *data)
{
	int	id;
	int	status;

	id = parse_identifier(line);
	if (id < 0)
		return (parse_error("Unknown scene identifier"));
	if (state->seen & (1U << id))
		return (parse_error("Duplicate scene identifier"));
	while (*line && !parse_is_space(*line))
		line++;
	line = parse_skip_space(line);
	if (id < 4)
		status = parse_texture(line, texture_slot(data, id));
	else if (id == 4)
		status = parse_color(line, &data->floor_color);
	else
		status = parse_color(line, &data->ceiling_color);
	if (status)
		return (1);
	state->seen |= (1U << id);
	return (0);
}
