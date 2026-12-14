#include "cub3d.h"
#include "mlx.h"

#ifdef __APPLE__
#define KEY_ESC 53
#define KEY_W 13
#define KEY_A 0
#define KEY_S 1
#define KEY_D 2
#define KEY_M 46
#define KEY_LEFT 123
#define KEY_RIGHT 124
#elif __linux__
#define KEY_ESC 65307
#define KEY_W 119
#define KEY_A 97
#define KEY_S 115
#define KEY_D 100
#define KEY_M 109
#define KEY_LEFT 65361
#define KEY_RIGHT 65363
#else
#error "Unsupported OS"
#endif

#define MOUSE_SENSIBILITY 0.0015

#ifdef __APPLE__
#define MOUSE_MOVE(cub, x, y) mlx_mouse_move((cub)->win, (x), (y))
#elif __linux__
#define MOUSE_MOVE(cub, x, y) mlx_mouse_move((cub)->mlx, (cub)->win, (x), (y))
#else
#error "Unsupported OS"
#endif

int on_keydown(int keycode, cub_t* cub) {
    if (keycode == KEY_ESC) {
        game_close(cub, 0);
    } else if (keycode == KEY_W) {
        cub->keys.w = 1;
    } else if (keycode == KEY_S) {
        cub->keys.s = 1;
    } else if (keycode == KEY_A) {
        cub->keys.a = 1;
    } else if (keycode == KEY_D) {
        cub->keys.d = 1;
    } else if (keycode == KEY_LEFT) {
        cub->keys.left = 1;
    } else if (keycode == KEY_RIGHT) {
        cub->keys.right = 1;
    }
    return 0;
}

int on_keyup(int keycode, cub_t* cub) {
    if (keycode == KEY_W) {
        cub->keys.w = 0;
    } else if (keycode == KEY_S) {
        cub->keys.s = 0;
    } else if (keycode == KEY_A) {
        cub->keys.a = 0;
    } else if (keycode == KEY_D) {
        cub->keys.d = 0;
    } else if (keycode == KEY_LEFT) {
        cub->keys.left = 0;
    } else if (keycode == KEY_RIGHT) {
        cub->keys.right = 0;
    } else if (keycode == KEY_M) {
        cub->mouse_on = !cub->mouse_on;
    }
    return 0;
}

// Rotates by horizontal offset from window center, then recenters the cursor.
int on_mouse(int x, int y, cub_t* cub) {
    int mouse_offset;

    (void)y;
    if (!cub->mouse_on) {
        return 0;
    }
    mouse_offset = x - WIDTH / 2;
    if (mouse_offset != 0) {
        rotate(&cub->player, mouse_offset * MOUSE_SENSIBILITY);
        cub->need_redraw = 1;
        MOUSE_MOVE(cub, WIDTH / 2, HEIGHT / 2);
    }
    return 0;
}
