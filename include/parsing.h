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

int		file_name_and_validity_check(int ac, char **av);
int		check_filename(char *s);
int		parse_file(t_cub *map, char *av);
int		parse_textures(t_cub *map_d, char *av, int fd, char *temp);
int		parse_colors(t_cub *map, char *av, int fd);
int		parse_map(t_cub *map_d, char *filename, int n_lines);
int		count_lines(char *s);
int		verify_map(char **map);
int		scan_surroundings(char **map, int i, int y);
char	**fill_back_with_zeros(char **map, int *pos, char player_direction);

#endif
