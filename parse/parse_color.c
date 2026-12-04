/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kevseragdas                                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 00:00:00 by kevseragdas       #+#    #+#             */
/*   Updated: 2026/12/03 00:00:00 by kevseragdas      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

static int	read_component(char **str, int *value)
{
	*str = parse_skip_space(*str);
	if (!ft_isdigit(**str))
		return (1);
	*value = 0;
	while (ft_isdigit(**str))
	{
		*value = *value * 10 + **str - '0';
		if (*value > 255)
			return (1);
		(*str)++;
	}
	*str = parse_skip_space(*str);
	return (0);
}

int	parse_color(char *value, int *color)
{
	int	i;
	int	component;

	*color = 0;
	i = 0;
	while (i < 3)
	{
		if (read_component(&value, &component))
			return (parse_error("RGB requires three integers in [0,255]"));
		*color = (*color << 8) | component;
		if (i < 2)
		{
			if (*value != ',')
				return (parse_error("RGB components must use commas"));
			value++;
		}
		i++;
	}
	if (*value)
		return (parse_error("Unexpected data after RGB color"));
	return (0);
}
