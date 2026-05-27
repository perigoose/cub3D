/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_colors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 23:46:18 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/18 23:46:19 by csimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"


static int	final_check_for_errors(t_cub *map_d, t_parse_colours *p)
{
	if (p->counterf == 0 || p->counterc == 0)
		return (err_hub(3, NULL), 6);
	if (!map_d->floor_color[0] || !map_d->floor_color[1] 
		|| !map_d->floor_color[2]
		|| !map_d->ceiling_color[0] || !map_d->ceiling_color[1]
		|| !map_d->ceiling_color[2])
		return (err_hub(7, NULL), 0);
	if (map_d->floor_color[0] == -1 || map_d->floor_color[1] == -1
		|| map_d->floor_color[2] == -1 || map_d->ceiling_color[0] == -1
		|| map_d->ceiling_color[1] == -1 || map_d->ceiling_color[2] == -1)
		return (err_hub(7, NULL), 0);
	return (1);
}

static int	parse_string_to_ints(char *temp, int *result)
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
				return (err_hub(16, "in <parse_colors.c> "), 0);
			i++;
		}
		if (!temp[i])
			break ;
		result[y] = 0;
		while (temp[i] >= '0' && temp[i] <= '9')
		{
			result[y] = result[y] * 10 + (temp[i] - '0');
			i++;
		}
		y++;
	}
	return (1);
}

static int	convert_str_to_int(char *temp, int *x_colour)
{
	int		i;
	char	*error_message1;
	char	*error_message2;

	error_message1 = "in <parse_colors.c> "
		"<convert_str_to_int>: colour data missing\n";
	error_message2 = "in <parse_colors.c> "
		"<convert_str_to_int>: invalid color value, "
		"not an int or out of range (0-255).\n";
	i = 0;
	if (!parse_string_to_ints(temp, x_colour))
		return (0);
	while (i < 3)
	{
		if (x_colour[i] < 0 || x_colour[i] > 255)
			return (err_hub(0, error_message2), 0);
		i++;
	}
	return (1);
}

static int	floor_or_ceiling(t_parse_colours *p, t_cub *map_d)
{
	if (ft_strncmp(p->temp, "F ", 2) == 0 && p->counterf == 0)
	{
		if (!convert_str_to_int(p->temp, map_d->floor_color))
			return (0);
		p->counterf = 1;
	}
	else if (ft_strncmp(p->temp, "C ", 2) == 0 && p->counterc == 0)
	{
		if (!convert_str_to_int(p->temp, map_d->ceiling_color))
			return (0);
		p->counterc = 1;
	}
	return (1);
}

int	parse_colors(t_cub *map_d, char *av, int fd)
{
	t_parse_colours	p;

	ft_bzero(&p, sizeof(t_parse_colours));
	fd = open(av, O_RDONLY);
	if (fd < 0)
		return (err_hub(0, "in <parse_colours.c>,'open' failed.\n"), 0);
	while (1)
	{
		p.temp = get_next_line(fd);
		if (!p.temp)
			break ;
		if (!floor_or_ceiling(&p, map_d))
		{
			free(p.temp);
			flush_gnl(fd);
			close(fd);
			return (0);
		}
		free(p.temp);
	}
	if (p.counterf == 0 || p.counterc == 0)
		return (err_hub(3, NULL), close(fd), 0);
	if (!final_check_for_errors(map_d, &p))
		return (close(fd), 0);
	return (close(fd), 1);
}
