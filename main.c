/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztaskula                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:54:02 by ztaskula          #+#    #+#             */
/*   Updated: 2026/12/04 12:54:02 by ztaskula         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse/parse.h"

int	main(int argc, char **argv)
{
	t_vars	var;

	if (argc != 2)
		return (parse_error("Usage: ./cub3D <scene.cub>"));
	ft_bzero(&var, sizeof(var));
	if (parse_scene(argv[1], &var.map))
		return (1);
	init_player_angles(&var.player, &var.map);
	if (window_settings(&var, SIZE_X, SIZE_Y))
	{
		free_window(&var);
		parse_free_scene(&var.map);
		return (parse_error("Cannot initialize the MiniLibX window or image"));
	}
	render_background(&var);
	mlx_loop(var.mlx);
	free_window(&var);
	parse_free_scene(&var.map);
	return (0);
}
