#include "cub3d.h"
#include "libft.h"

int is_id(const char* line, const char* id, size_t len) {
    return !ft_strncmp(line, id, len) && ft_isinset(line[len], " \t");
}
