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

static int	final_check_for_errors(t_cub *cub, t_parse_colors *p)
{
	if (p->counterf == 0 || p->counterc == 0)
		return (err_hub(7, NULL), 0);
	if (cub->floor_color[R] == -1
		|| cub->floor_color[G] == -1
		|| cub->floor_color[B] == -1
		|| cub->ceiling_color[R] == -1
		|| cub->ceiling_color[G] == -1
		|| cub->ceiling_color[B] == -1)
		return (err_hub(7, NULL), 0);
	return (1);
}

static int	parse_string_to_ints(const char *temp, int *result)
{
	int	i;
	int	y;

	i = 0;
	y = 0;
	while (temp[i] && y < 3)
	{
		while (temp[i] && (temp[i] < '0' || temp[i] > '9'))
		{
			if (temp[i] == '-')
				return (err_hub(16, "in " __FILE__ " "), 0);
			i++;
		}
		if (!temp[i])
			break ;
		result[y] = 0;
		while (temp[i] >= '0' && temp[i] <= '9')
		{
			result[y] = result[y] * 10 + temp[i] - '0';
			i++;
		}
		y++;
	}
	return (1);
}

static int	convert_str_to_int(char *temp, int *x_color)
{
	int		i;
	char	*error_msg;

	error_msg = "in " __FILE__ " "
		"<convert_str_to_int>: invalid color value, "
		"not an int or out of range (0-255).";
	i = 0;
	if (!parse_string_to_ints(temp, x_color))
		return (0);
	while (i < 3)
	{
		if (x_color[i] < 0 || x_color[i] > 255)
			return (err_hub(0, error_msg), 0);
		i++;
	}
	return (1);
}

static int	floor_or_ceiling(t_parse_colors *p, t_cub *cub)
{
	if (ft_strncmp(p->temp, "F ", 2) == 0 && p->counterf == 0)
	{
		if (!convert_str_to_int(p->temp, cub->floor_color))
			return (0);
		p->counterf = 1;
	}
	else if (ft_strncmp(p->temp, "C ", 2) == 0 && p->counterc == 0)
	{
		if (!convert_str_to_int(p->temp, cub->ceiling_color))
			return (0);
		p->counterc = 1;
	}
	return (1);
}

int	parse_colors(t_cub *cub, char **lines)
{
	t_parse_colors	p;
	int				i;

	ft_bzero(&p, sizeof(t_parse_colors));
	i = 0;
	while (lines[i])
	{
		p.temp = lines[i];
		if (!floor_or_ceiling(&p, cub))
			return (0);
		i++;
	}
	return (final_check_for_errors(cub, &p));
}
