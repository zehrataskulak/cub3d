/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztaskula                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:54:02 by ztaskula          #+#    #+#             */
/*   Updated: 2026/12/04 12:54:02 by ztaskula         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <fcntl.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

# include "libft/libft.h"
# include "gnl/get_next_line.h"
# include "minilibx-linux/mlx.h"

# define SIZE_X 800
# define SIZE_Y 600
# define PI 3.14159265359
# define ANGLE 60

typedef struct s_mapdata
{
	char	**map;
	int		map_width;
	int		map_height;
	double	p_x;
	double	p_y;
	char	p_dir;
	char	*tex_no;
	char	*tex_so;
	char	*tex_we;
	char	*tex_ea;
	int		floor_color;
	int		ceiling_color;
}	t_mapdata;

typedef struct s_player
{
	double	x_pstion;
	double	y_pstion;
	double	view_dir;
	double	angle_rdn;
}	t_player;

typedef struct s_vars
{
	void		*mlx;
	void		*win;
	void		*img;
	char		*addr;
	int			bpp;
	int			line_len;
	int			endian;
	t_player	player;
	t_mapdata	map;
}	t_vars;

int		close_window_cross(t_vars *var);
int		close_window_esc(int key, t_vars *var);
int		window_settings(t_vars *var, int x_len, int y_len);
void	free_window(t_vars *var);
void	my_mlx_pixel_put(t_vars *var, int x, int y, int color);
void	render_background(t_vars *var);
void	init_fake_data(t_mapdata *data);
void	init_player_angles(t_player *p, t_mapdata *data);

#endif
