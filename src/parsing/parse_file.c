/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 22:59:52 by csimonne          #+#    #+#             */
/*   Updated: 2026/06/05 13:43:16 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	parse_file(t_cub *cub, char *filepath)
{
	char	**lines;

	lines = read_file(filepath);
	if (!lines)
		return (0);
	if (!parse_textures(cub, lines)
		|| !parse_colors(cub, lines)
		|| !parse_map(cub, lines)
		|| !verify_map(cub->map))
		return (ft_arrfree(lines), 0);
	return (ft_arrfree(lines), 1);
}
