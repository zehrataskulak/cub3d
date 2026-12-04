/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window_settings.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztaskula                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:54:02 by ztaskula          #+#    #+#             */
/*   Updated: 2026/12/04 12:54:02 by ztaskula         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <X11/X.h>
#include <X11/keysym.h>

void	free_window(t_vars *var)
{
	if (var->img)
		mlx_destroy_image(var->mlx, var->img);
	if (var->win)
		mlx_destroy_window(var->mlx, var->win);
	if (var->mlx)
	{
		mlx_destroy_display(var->mlx);
		free(var->mlx);
	}
}

int	close_window_cross(t_vars *var)
{
	mlx_loop_end(var->mlx);
	return (0);
}

int	close_window_esc(int key, t_vars *var)
{
	if (key == XK_Escape)
		close_window_cross(var);
	return (0);
}

static int	show_image(t_vars *var)
{
	mlx_put_image_to_window(var->mlx, var->win, var->img, 0, 0);
	return (0);
}

int	window_settings(t_vars *var, int x_len, int y_len)
{
	var->mlx = mlx_init();
	if (!var->mlx)
		return (1);
	var->win = mlx_new_window(var->mlx, x_len, y_len, "CUB3D");
	if (!var->win)
		return (1);
	var->img = mlx_new_image(var->mlx, x_len, y_len);
	if (!var->img)
		return (1);
	var->addr = mlx_get_data_addr(var->img, &var->bpp, &var->line_len,
			&var->endian);
	if (!var->addr || var->bpp < 8 || var->bpp > 32 || var->bpp % 8)
		return (1);
	mlx_hook(var->win, DestroyNotify, 0, close_window_cross, var);
	mlx_key_hook(var->win, close_window_esc, var);
	mlx_expose_hook(var->win, show_image, var);
	return (0);
}
