/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_check.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kevseragdas                                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 00:00:00 by kevseragdas       #+#    #+#             */
/*   Updated: 2026/12/03 00:00:00 by kevseragdas      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parse/parse.h"

int	main(int argc, char **argv)
{
	t_mapdata	data;
	int			i;

	if (argc != 2)
		return (parse_error("Usage: ./parse_check <scene.cub>"));
	if (parse_scene(argv[1], &data))
		return (1);
	printf("Scene validated.\n");
	printf("NO=%s\nSO=%s\n", data.tex_no, data.tex_so);
	printf("WE=%s\nEA=%s\n", data.tex_we, data.tex_ea);
	printf("F=%06X\nC=%06X\n", data.floor_color, data.ceiling_color);
	printf("PLAYER=%c %.1f %.1f\n", data.p_dir, data.p_x, data.p_y);
	printf("RAW_MAP=%dx%d\n", data.map_width, data.map_height);
	i = 0;
	while (i < data.map_height)
	{
		printf("[%s]\n", data.map[i]);
		i++;
	}
	parse_free_scene(&data);
	return (0);
}
