/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_colors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 23:46:18 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/28 11:56:19 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static int	parse_channel(const char **str)
{
	int	n;

	while (**str == ' ' || **str == '\t')
		(*str)++;
	if (**str < '0' || **str > '9')
		return (-1);
	n = 0;
	while (**str >= '0' && **str <= '9')
	{
		n = n * 10 + **str - '0';
		if (n > 255)
			return (-1);
		(*str)++;
	}
	return (n);
}

static int	parse_rgb(const char *str, int rgb[3])
{
	int	i;

	i = 0;
	while (i < 3)
	{
		rgb[i] = parse_channel(&str);
		if (rgb[i] < 0)
			return (err_hub(0, "color must be in range 0-255"));
		while (*str == ' ' || *str == '\t')
			str++;
		i++;
		if (i < 3 && *str++ != ',')
			return (err_hub(0, "color: missing comma"));
	}
	if (*str && *str != '\n')
		return (err_hub(0, "color: extra characters"));
	return (1);
}

static int	store_color(t_cub *cub, int seen[2], const char *line)
{
	if (!ft_strncmp(line, "F ", 2))
	{
		if (seen[0]++)
			return (err_hub(0, "duplicate floor color"));
		return (parse_rgb(line + 2, cub->floor_color));
	}
	if (!ft_strncmp(line, "C ", 2))
	{
		if (seen[1]++)
			return (err_hub(0, "duplicate ceiling color"));
		return (parse_rgb(line + 2, cub->ceiling_color));
	}
	return (1);
}

int	parse_colors(t_cub *cub, char **lines)
{
	int	seen[2];
	int	i;

	seen[0] = 0;
	seen[1] = 0;
	i = -1;
	while (lines[++i])
		if (!store_color(cub, seen, lines[i]))
			return (0);
	if (!seen[0] || !seen[1])
		return (err_hub(0, "missing floor or ceiling color"));
	return (1);
}
