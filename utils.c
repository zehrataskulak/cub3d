/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztaskula                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:54:02 by ztaskula          #+#    #+#             */
/*   Updated: 2026/12/04 12:54:02 by ztaskula         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	my_mlx_pixel_put(t_vars *var, int x, int y, int color)
{
	unsigned char	*pixel;
	int				bytes;
	int				byte;
	int				offset;

	if (x < 0 || x >= SIZE_X || y < 0 || y >= SIZE_Y)
		return ;
	bytes = var->bpp / 8;
	pixel = (unsigned char *)var->addr + y * var->line_len + x * bytes;
	byte = 0;
	while (byte < bytes)
	{
		offset = byte;
		if (var->endian)
			offset = bytes - byte - 1;
		pixel[offset] = (unsigned int)color >> (byte * 8);
		byte++;
	}
}

void	render_background(t_vars *var)
{
	int	x;
	int	y;
	int	floor;
	int	ceiling;

	floor = mlx_get_color_value(var->mlx, var->map.floor_color);
	ceiling = mlx_get_color_value(var->mlx, var->map.ceiling_color);
	y = 0;
	while (y < SIZE_Y)
	{
		x = 0;
		while (x < SIZE_X)
		{
			if (y < SIZE_Y / 2)
				my_mlx_pixel_put(var, x, y, ceiling);
			else
				my_mlx_pixel_put(var, x, y, floor);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(var->mlx, var->win, var->img, 0, 0);
}
