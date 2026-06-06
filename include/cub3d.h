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
# include "mlx.h"
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

/* ************** */
/*     MACROS     */
/* ************** */

// Window size
# define WIN_HEIGHT 700
# define WIN_WIDTH 700

// Event codes
# define EV_KEYDOWN 2
# define EV_DESTROY 17
# ifdef __APPLE__
#  define MASK_KEYDOWN 0
# elif __linux__
#  define MASK_KEYDOWN 1
# else
#  error "Unsupported OS"
# endif

// Keycodes
# ifdef __APPLE__
#  define KEY_ESC 53
#  define KEY_W 13
#  define KEY_A 0
#  define KEY_S 1
#  define KEY_D 2
#  define KEY_LEFT 123
#  define KEY_RIGHT 124
# elif __linux__
#  define KEY_ESC 65307
#  define KEY_W 119
#  define KEY_A 97
#  define KEY_S 115
#  define KEY_D 100
#  define KEY_LEFT 65361
#  define KEY_RIGHT 65363
# else
#  error "Unsupported OS"
# endif

/* *************** */
/*     STRUCTS     */
/* *************** */

// Texture indices (used by tex[] and tex_path[])
typedef enum e_dir
{
	NO,
	SO,
	WE,
	EA
}	t_dir;

typedef enum e_rgb
{
	R,
	G,
	B
}	t_rgb;

// ptr:
// 	- Opaque handle to the mlx image object
// 	- Linux: points to mlx's internal image struct (XImage, data, bpp, ...)
// 	- MacOS: points to a Cocoa/Metal-backed image object
// pixbuf:
// 	- Address of the 1st byte of the pixel buffer
//  - char * so OFFSET arithmetic is in bytes (handles any bpp / padding);
//		each write casts to (int *) to store one full pixel at once
// bpp:
//	- Bits per pixel; pixel size = bpp/8 bytes
//	- Theoretically 16/24/32; in practice always 32 (4 channels * 8 bits)
// line_len:
//   - # bytes per row; usually width * bpp/8, may be larger because
//   	the graphic server pads lines for memory alignement (for perf)
// endian:
//	- Pixel byte order; 0 = little (modern CPUs), 1 = big (network order)
//  - Out-param required by mlx; unused (we write whole ints)
//
// 	NOTE: bpp, line_len and endian are given by mlx (mlx_get_data_addr)
typedef struct s_img
{
	void	*ptr;
	char	*pixbuf;
	int		bpp;
	int		line_len;
	int		endian;
	int		width;		// needed to sample textures during raycasting
	int		height;
}	t_img;

typedef struct s_player
{
	double	x;			// position on the map grid
	double	y;
	double	dir_x;		// facing direction vector
	double	dir_y;
	double	plane_x;	// camera plane (perpendicular to dir, controls FOV)
	double	plane_y;

}	t_player;

typedef struct s_cub
{
	void		*mlx;				// mlx context (from mlx_init)
	void		*win;				// mlx window (from mlx_new_window)
	t_img		frame;				// Render target (where scene is drawn)
	t_img		tex[4];				// Wall textures (when loaded)
	char		*tex_path[4];		// Texture files paths
	char		**map;
	int			ceiling_color[3];	// R,G,B
	int			floor_color[3];
	int			player_pos[2];		// TODO: needed?
	char		player_nswe;		// TODO: needed?
	t_player	player;				// Filled by parsing, read by raycasting
}	t_cub;

/* ***************************** */
/*     FUNCTION DECLARATIONS     */
/* ***************************** */

/* ************ */
/*     game     */
/* ************ */

// controls.c
int		on_keydown(int keycode, t_cub *cub);

// game_init.c
void	game_run(t_cub *cub);

// game_close.c
int		game_close(t_cub *cub, int status);
int		on_destroy(t_cub *cub);

// load_textures.c
int		load_textures(t_cub *cub);

// render.c
int		render_frame(t_cub *cub);

/* *************** */
/*     parsing     */
/* *************** */

// file_name_and_validity.c
int		file_name_and_validity_check(int argc, char **argv);

// parse_file.c
int		parse_file(t_cub *cub, char *filepath);

/* ************* */
/*     utils     */
/* ************* */

// errors.c
int		err_hub(int idx, char *message);

// free.c
void	free_cub(t_cub *cub);

#endif
