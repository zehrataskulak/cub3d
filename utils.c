#include "cub3d.h"

void my_mlx_pixel_put(t_vars *var, int x, int y, int color)
{
    char *dst;

    if (x < 0 || x >= SIZE_X || y < 0 || y >= SIZE_Y)
        return ;
    dst = var->addr + (y * var->line_len + x * (var->bpp / 8));
    *(unsigned int *)dst = color;
}

void	render_background(t_vars *var)
{
	int	x;
	int	y;
	int	color;

	y = 0;
	while (y < SIZE_Y)
	{
		color = var->map.ceiling_color;
		if (y >= SIZE_Y / 2)
			color = var->map.floor_color;
		x = 0;
		while (x < SIZE_X)
		{
			my_mlx_pixel_put(var, x, y, color);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(var->mlx, var->win, var->img, 0, 0);
}
