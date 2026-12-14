#ifndef CUB3D_H
#define CUB3D_H

#include <stddef.h>

// Window size
#define HEIGHT 700
#define WIDTH 1000

/******************/
/*   STRUCTURES   */
/******************/

// Texture indices (used by tex[] and tex_path[])
typedef enum dir {
    NO,
    SO,
    WE,
    EA,
} dir_t;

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
typedef struct img {
    void* ptr;
    char* pixbuf;
    int bpp;
    int line_len;
    int endian;
    int width;  // needed to sample textures during raycasting
    int height;
} img_t;

typedef struct ray {
    double dir_x;  // ray direction (per column)
    double dir_y;
    int map_x;  // current grid cell (during DDA)
    int map_y;
    double delta_x;  // dist to cross one full cell on x/y
    double delta_y;
    double side_x;  // running dist to next x/y side
    double side_y;
    int step_x;  // -1 or +1: grid walk direction
    int step_y;
    int side;          // 0 = hit on x side (WE/EA), 1 = y side (NO/SO)
    double perp_dist;  // perpendicular wall distance (anti-fisheye)
    double wall_x;     // fractional hit pos along the wall face [0,1)
    int line_h;        // projected wall height
    int start;         // top pixel (clamped)
    int end;           // bottom pixel (clamped)
} ray_t;

typedef struct player {
    double x;  // position on the map grid
    double y;
    double dir_x;  // facing direction vector
    double dir_y;
    double plane_x;  // camera plane (perpendicular to dir, controls FOV)
    double plane_y;
} player_t;

typedef struct keys {
    int w;
    int s;
    int a;
    int d;
    int left;
    int right;
} keys_t;

typedef struct cub {
    void* mlx;          // mlx context (from mlx_init)
    void* win;          // mlx window (from mlx_new_window)
    img_t frame;        // Render target (where scene is drawn)
    img_t tex[4];       // Wall textures (when loaded)
    char* tex_path[4];  // Texture files paths
    char** map;
    int ceiling_color[3];  // R,G,B
    int floor_color[3];
    player_t player;  // Filled by parsing, read by raycasting
    keys_t keys;
    int mouse_on;
    int minimap_x;
    int minimap_y;
    int need_redraw;
} cub_t;

/*****************************/
/*   FUNCTION DECLARATIONS   */
/*****************************/

/****************/
/*   Controls   */
/****************/

// controls.c
int on_keydown(int keycode, cub_t* cub);
int on_keyup(int keycode, cub_t* cub);
int on_mouse(int x, int y, cub_t* cub);

// move.c
void rotate(player_t* p, double a);
void update_player(cub_t* cub);

/**************/
/*   Engine   */
/**************/

// dda.c
void run_dda(ray_t* ray, char** map);
void init_ray(ray_t* ray, player_t* p, int x);

// minimap.c
void draw_minimap(cub_t* cub);

// raycast.c
void cast_ray(cub_t* cub, int x);

// render.c
void put_pixel(img_t* img, int x, int y, int color);
int render_frame(cub_t* cub);

// texturing.c
void set_wall_x(ray_t* ray, player_t* p);
void draw_column(cub_t* cub, int x, ray_t* ray);

/***************/
/*   Parsing   */
/***************/

// check_lines.c
int check_lines(char** lines);

// check_map.c
int check_map(cub_t* cub);

// parse_colors.c
int parse_colors(cub_t* cub, char** lines);

// parse_file.c
int parse_file(cub_t* cub, char* path);

// parse_map.c
int is_blank_line(const char* line);
int is_map_row(const char* line);
int parse_map(cub_t* cub, char** lines);

// parse_textures.c
int parse_textures(cub_t* cub, char** lines);

// read_file.c
char** read_file(char* path);

/*************/
/*   Setup   */
/*************/

// game_close.c
int game_close(cub_t* cub, int status);
int on_destroy(cub_t* cub);

// game_init.c
void game_run(cub_t* cub);

// load_textures.c
int load_textures(cub_t* cub);

// player_init.c
void set_player(player_t* p, int x, int y, char c);

/*************/
/*   Utils   */
/*************/

// errors.c
int error(char* message);
int error_sys(char* ctx);

// free.c
void free_cub(cub_t* cub);

// is_id.c
int is_id(const char* line, const char* id, size_t len);

#endif
