/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/15 19:28:57 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/15 19:28:58 by csimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

/* ***************** */
/*     LIBRARIES     */
/* ***************** */

# include "libft.h"
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

/* ************** */
/*     MACROS     */
/* ************** */

# ifdef __APPLE__
#  define KEY_ESC	53
#  define KEY_W		13
#  define KEY_A		0
#  define KEY_S		1
#  define KEY_D		2
# elif __linux__
#  define KEY_ESC	65307
#  define KEY_W	119
#  define KEY_A	97
#  define KEY_S	115
#  define KEY_D	100
# else
#  error "Unsupported OS"
# endif

/* ************************* */
/*     STRUCTS (PARSING)     */
/* ************************* */

typedef struct s_parse_colors
{
	char	*temp;
	int		counterf;
	int		counterc;
}	t_parse_colours;

typedef struct s_cub
{
	char	*no_texture;
	char	*so_texture;
	char	*we_texture;
	char	*ea_texture;
	char	**map;
	int		ceiling_color[3];	//R,G,B
	int		floor_color[3];
}	t_cub;

/* *************************** */
/*     STRUCTS (RAYTRACER)     */
/* *************************** */

/* ****************** */
/*     RAYCASTING     */
/* ****************** */

// Hardcoded for raycasting dev — to be replaced by parser output
static int g_map[10][10] = {
    {1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,1},
    {1,0,0,1,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,1,1,1,1,1},
    {1,0,0,0,0,1,0,0,0,1},
    {1,0,0,0,1,1,0,0,0,1},
    {1,0,0,0,1,1,1,0,0,1},
    {1,0,0,0,0,0,0,0,1,1},
    {1,1,1,1,1,1,1,1,1,1},
};

/* ***************************** */
/*     FUNCTION DECLARATIONS     */
/* ***************************** */

/* *************** */
/*     parsing     */
/* *************** */

// check_file_validity.c
int		check_file_validity(char *s);

// check_filename.c
int		check_filename(char *s);

// hub_file_name_and_validity.c
int		file_name_and_validity_check(int ac, char **av);

// hub_parsing_file.c
int		parsing_file(t_cub *map, char *av);

// parse_colors.c
int		parse_colors(t_cub *map, char *av, int fd);

// parse_directions.c
int		parse_direction_textures(t_cub *map, char *av, int fd);

/* ************* */
/*     utils     */
/* ************* */

// errors.c
int		parsing_error_hub(int idx, char *message);

// free_cub_struct.c
void	free_cub_struct(t_cub *map);

#endif
