#include "cub3d.h"

int	main(void)
{
	t_vars	var;

	init_fake_data(&var.map);
	init_player_angles(&var.player, &var.map);
	window_settings(&var, SIZE_X, SIZE_Y);
	render_background(&var);
	mlx_loop(var.mlx);
	return (0);
}
