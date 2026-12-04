/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_fake_data.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztaskula                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:54:02 by ztaskula          #+#    #+#             */
/*   Updated: 2026/12/04 12:54:02 by ztaskula         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* Standalone fixture for the original 5-by-5 rendering prototype. */
void	init_fake_data(t_mapdata *data)
{
	data->tex_no = "./textures/north.xpm";
	data->tex_so = "./textures/south.xpm";
	data->tex_we = "./textures/west.xpm";
	data->tex_ea = "./textures/east.xpm";
	data->floor_color = 0x5C4033;
	data->ceiling_color = 0x87CEEB;
	data->map_width = 5;
	data->map_height = 5;
	data->map = malloc(sizeof(char *) * data->map_height);
	if (!data->map)
		return ;
	data->map[0] = "11111";
	data->map[1] = "10001";
	data->map[2] = "10N01";
	data->map[3] = "10001";
	data->map[4] = "11111";
	data->p_x = 2.5;
	data->p_y = 2.5;
	data->p_dir = 'N';
}
