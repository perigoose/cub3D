/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hub_parsing_file.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 22:59:52 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/18 22:59:53 by csimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	parsing_file(t_cub *map, char *av)
{
	char	*error_message;
	char	*error_message2;
	// char	*error_message3;

	error_message = "from <hub_parsing_file> : "
		"problem in <parse_direction_textures> \n";
	error_message2 = "from <hub_parsing_file> : "
		"problem in <parse_colors>\n";
	// error_message3 = "from <hub_parsing_file> : "
	// 	"problem in <parse_map>\n";
	if (!parse_direction_textures(map, av, -1))
		return (parsing_error_hub(0, error_message), 0);
	if (!parse_colors(map, av, -1, &(t_parse_colours){0}))
		return (parsing_error_hub(0, error_message2), 0);
	//if (!parse_map(map))
	//return (parsing_error_hub(0, error_message3), 0);
	return (1);
}
