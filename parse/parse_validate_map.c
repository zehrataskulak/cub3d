/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_validate_map.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kevseragdas                                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 00:00:00 by kevseragdas       #+#    #+#             */
/*   Updated: 2026/12/03 00:00:00 by kevseragdas      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

static int	is_open_cell(char cell)
{
	return (cell == '0' || ft_strchr("NSEW", cell) != NULL);
}

static int	validate_cells(t_mapdata *data, int y)
{
	int		x;
	char	*row;

	row = data->map[y];
	x = 0;
	while (row[x])
	{
		if (!ft_strchr("01 NSEW", row[x]))
			return (parse_error("Invalid character in map"));
		if (ft_strchr("NSEW", row[x]))
		{
			if (data->p_dir)
				return (parse_error("Map has more than one player"));
			data->p_dir = row[x];
			data->p_x = x + 0.5;
			data->p_y = y + 0.5;
		}
		x++;
	}
	return (0);
}

static int	check_row(t_mapdata *data, int y)
{
	char	*row;
	int		above_len;
	int		below_len;
	int		x;

	row = data->map[y];
	above_len = 0;
	below_len = 0;
	if (y > 0)
		above_len = ft_strlen(data->map[y - 1]);
	if (y + 1 < data->map_height)
		below_len = ft_strlen(data->map[y + 1]);
	x = 0;
	while (row[x])
	{
		if (is_open_cell(row[x]) && (x == 0 || !row[x + 1]
				|| row[x - 1] == ' ' || row[x + 1] == ' '
				|| x >= above_len || x >= below_len
				|| data->map[y - 1][x] == ' ' || data->map[y + 1][x] == ' '))
			return (parse_error("Map is open at a walkable cell"));
		x++;
	}
	return (0);
}

int	parse_validate_map(t_mapdata *data)
{
	int	y;

	y = 0;
	while (y < data->map_height)
	{
		if (validate_cells(data, y))
			return (1);
		y++;
	}
	if (!data->p_dir)
		return (parse_error("Map has no player"));
	y = 0;
	while (y < data->map_height)
	{
		if (check_row(data, y))
			return (1);
		y++;
	}
	return (0);
}
