#include "cub3d.h"
#include "libft.h"

static int store_path(cub_t* cub, dir_t dir, const char* id, char* line) {
    if (!is_id(line, id, 2)) {
        return 1;
    }
    if (cub->tex_path[dir]) {
        return error("Textures: duplicate texture");
    }
    cub->tex_path[dir] = ft_strtrim(line + 3, " \t");
    if (!cub->tex_path[dir]) {
        return error("malloc failed");
    }
    if (!*cub->tex_path[dir]) {
        return error("Textures: missing path");
    }
    return 1;
}

int parse_textures(cub_t* cub, char** lines) {
    static const char* id[4] = {"NO", "SO", "WE", "EA"};
    int i;
    dir_t dir;

    i = 0;
    while (lines[i]) {
        dir = 0;
        while (dir < 4) {
            if (!store_path(cub, dir, id[dir], lines[i])) {
                return 0;
            }
            dir++;
        }
        i++;
    }
    dir = 0;
    while (dir < 4) {
        if (!cub->tex_path[dir++]) {
            return error("Textures: missing texture");
        }
    }
    return 1;
}
