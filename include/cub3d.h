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
# include <math.h>
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>

/* ************** */
/*     MACROS     */
/* ************** */

// Window size
# define HEIGHT 700
# define WIDTH 1000

// Camera plane half-length (~66 deg FOV)
# define PLANE_LEN 0.66

// Speed
# define MOVE_SPEED 0.05
# define ROT_SPEED 0.03
# define MOUSE_SENS 0.0015

// Minimap
# define MINIMAP_TILE 10
# define MINIMAP_MARGIN 10

// Event codes
# define EV_KEYDOWN 2
# define EV_KEYUP 3
# define EV_DESTROY 17
# define EV_MOUSEMOVE 6
# ifdef __APPLE__
#  define MASK_KEYDOWN 0
#  define MASK_KEYUP 0
#  define MASK_MOUSEMOVE 0
# elif __linux__
#  define MASK_KEYDOWN 1
#  define MASK_KEYUP 2
#  define MASK_MOUSEMOVE 64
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
#  define KEY_M 46
#  define KEY_LEFT 123
#  define KEY_RIGHT 124
# elif __linux__
#  define KEY_ESC 65307
#  define KEY_W 119
#  define KEY_A 97
#  define KEY_S 115
#  define KEY_D 100
#  define KEY_M 109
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

typedef struct s_ray
{
	double	dir_x;		// ray direction (per column)
	double	dir_y;
	int		map_x;		// current grid cell during DDA
	int		map_y;
	double	delta_x;	// dist to cross one full cell on x
	double	delta_y;	// dist to cross one full cell on y
	double	side_x;		// running dist to next x-side
	double	side_y;		// running dist to next y-side
	int		step_x;		// -1 or +1: grid walk direction
	int		step_y;
	int		side;		// 0 = hit on x-side (WE/EA), 1 = y-side (NO/SO)
	double	perp_dist;	// perpendicular wall distance (anti-fisheye)
	double	wall_x;		// fractional hit pos along the wall face [0,1)
	int		line_h;		// projected wall height
	int		start;		// top pixel (clamped)
	int		end;		// bottom pixel (clamped)
}	t_ray;

typedef struct s_player
{
	double	x;			// position on the map grid
	double	y;
	double	dir_x;		// facing direction vector
	double	dir_y;
	double	plane_x;	// camera plane (perpendicular to dir, controls FOV)
	double	plane_y;
}	t_player;

typedef struct s_keys
{
	int	w;
	int	s;
	int	a;
	int	d;
	int	left;
	int	right;
}	t_keys;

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
	t_player	player;				// Filled by parsing, read by raycasting
	t_keys		keys;
	int			mouse_on;
	int			minimap_x;
	int			minimap_y;
	int			need_redraw;
}	t_cub;

/* ***************************** */
/*     FUNCTION DECLARATIONS     */
/* ***************************** */

/* **************** */
/*     controls     */
/* **************** */

// controls.c
int		on_keydown(int keycode, t_cub *cub);
int		on_keyup(int keycode, t_cub *cub);
int		on_mouse(int x, int y, t_cub *cub);

// move.c
void	rotate(t_player *p, double a);
void	update_player(t_cub *cub);

/* ************** */
/*     engine     */
/* ************** */

// dda.c
void	run_dda(t_ray *ray, char **map);
void	init_ray(t_ray *ray, t_player *p, int x);

// minimap.c
void	draw_minimap(t_cub *cub);

// raycast.c
void	cast_ray(t_cub *cub, int x);

// render.c
void	put_pixel(t_img *img, int x, int y, int color);
int		render_frame(t_cub *cub);

// texturing
void	set_wall_x(t_ray *ray, t_player *p);
void	draw_column(t_cub *cub, int x, t_ray *ray);

/* *************** */
/*     parsing     */
/* *************** */

// check_lines.c
int		check_lines(char **lines);

// check_map.c
int		check_map(t_cub *cub);

// parse_colors.c
int		parse_colors(t_cub *cub, char **lines);

// parse_file.c
int		parse_file(t_cub *cub, char *path);

// parse_map.c
int		is_blank_line(const char *line);
int		is_map_row(const char *line);
int		parse_map(t_cub *cub, char **lines);

// parse_textures.c
int		parse_textures(t_cub *cub, char **lines);

// read_file.c
char	**read_file(char *path);

/* ************* */
/*     setup     */
/* ************* */

// game_close.c
int		game_close(t_cub *cub, int status);
int		on_destroy(t_cub *cub);

// game_init.c
void	game_run(t_cub *cub);

// load_textures.c
int		load_textures(t_cub *cub);

// player_init.c
void	set_player(t_player *p, int x, int y, char c);

/* ************* */
/*     utils     */
/* ************* */

// error.c
int		error(char *message);
int		error_sys(char *ctx);

// free.c
void	free_cub(t_cub *cub);

// is_id.c
int		is_id(const char *line, const char *id, size_t len);

#endif
