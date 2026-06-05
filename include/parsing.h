/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/15 20:22:45 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/15 20:22:46 by csimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include "cub3d.h"

typedef struct s_parse_colors
{
	char	*temp;
	int		counterf;
	int		counterc;
}	t_parse_colors;

/* ***************************** */
/*     FUNCTION DECLARATIONS     */
/* ***************************** */

int		check_filename(char *s);
char	**read_file(char *path);
int		parse_textures(t_cub *cub, char **lines);
int		parse_colors(t_cub *cub, char **lines);
int		parse_map(t_cub *cub, char **lines);
int		count_lines(char *filename);
int		verify_map(char **map);
int		scan_surroundings(char **map, int i, int y);
char	**fill_back_with_zeros(char **map, const int *pos, char direction);

#endif
