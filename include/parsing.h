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

/* ***************************** */
/*     FUNCTION DECLARATIONS     */
/* ***************************** */

int		parse_colors(t_cub *cub, char **lines);
int		parse_map(t_cub *cub, char **lines);
int		parse_textures(t_cub *cub, char **lines);
char	**read_file(char *path);
int		verify_map(t_cub *cub);

#endif
