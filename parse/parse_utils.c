/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kevseragdas                                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 00:00:00 by kevseragdas       #+#    #+#             */
/*   Updated: 2026/12/03 00:00:00 by kevseragdas      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

int	parse_error(const char *message)
{
	ft_putstr_fd("Error\n", 2);
	ft_putendl_fd((char *)message, 2);
	return (1);
}

int	parse_is_space(char c)
{
	return (c == ' ' || c == '\t');
}

char	*parse_skip_space(char *str)
{
	while (parse_is_space(*str))
		str++;
	return (str);
}
