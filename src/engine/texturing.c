#include <math.h>

#include "cub3d.h"

// Fractional x where the ray hit the wall face, in [0,1).
void set_wall_x(ray_t* ray, player_t* p) {
    if (ray->side == 0) {
        ray->wall_x = p->y + ray->perp_dist * ray->dir_y;
    } else {
        ray->wall_x = p->x + ray->perp_dist * ray->dir_x;
    }
    ray->wall_x -= floor(ray->wall_x);
}

// Picks the wall texture from hit side + ray direction.
static int pick_texture(ray_t* ray) {
    if (ray->side == 0) {
        if (ray->dir_x > 0) {
            return EA;
        }
        return WE;
    }
    if (ray->dir_y > 0) {
        return SO;
    }
    return NO;
}

// Texture column index, mirrored on some faces so it isn't flipped.
static int tex_column(ray_t* ray, img_t* tex) {
    int tex_x;

    tex_x = (int)(ray->wall_x * tex->width);
    if (ray->side == 0 && ray->dir_x < 0) {
        tex_x = tex->width - tex_x - 1;
    }
    if (ray->side == 1 && ray->dir_y > 0) {
        tex_x = tex->width - tex_x - 1;
    }
    return tex_x;
}

// Reads one texel color from a texture buffer (byte addressing).
static int get_texel(img_t* tex, int tx, int ty) {
    char* px;

    px = tex->pixbuf + (ty * tex->line_len + tx * (tex->bpp / 8));
    return *(int*)px;
}

void draw_column(cub_t* cub, int x, ray_t* ray) {
    img_t* tex;
    int tex_x;
    int y;
    double step;
    double tex_pos;

    tex = &cub->tex[pick_texture(ray)];
    tex_x = tex_column(ray, tex);
    step = (double)tex->height / ray->line_h;
    tex_pos = (ray->start - HEIGHT / 2 + ray->line_h / 2) * step;
    y = ray->start - 1;
    while (++y <= ray->end) {
        put_pixel(&cub->frame, x, y, get_texel(tex, tex_x, (int)tex_pos % tex->height));
        tex_pos += step;
    }
}
