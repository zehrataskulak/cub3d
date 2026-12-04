/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kevseragdas                                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 00:00:00 by kevseragdas       #+#    #+#             */
/*   Updated: 2026/12/03 00:00:00 by kevseragdas      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSE_H
# define PARSE_H

# include "../cub3d.h"
# include <limits.h>

# define PARSE_ALL_FIELDS 63
# define PARSE_READ_SIZE 4096

typedef struct s_parse
{
	unsigned int	seen;
	int				map_started;
	int				map_ended;
}	t_parse;

int		parse_scene(const char *path, t_mapdata *data);
void	parse_free_scene(t_mapdata *data);
int		parse_error(const char *message);
int		parse_is_space(char c);
char	*parse_skip_space(char *str);
int		parse_load_file(const char *path, char **content);
int		parse_identifier(char *line);
int		parse_header(char *line, t_parse *state, t_mapdata *data);
int		parse_texture(char *value, char **texture);
int		parse_color(char *value, int *color);
int		parse_validate_map(t_mapdata *data);
int		parse_map_line(char *line, t_parse *state, t_mapdata *data);

#endif
