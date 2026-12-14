#include <stdio.h>

#include "cub3d.h"
#include "libft.h"

int error(char* message) {
    ft_putendl_fd("Error", 2);
    ft_putendl_fd(message, 2);
    return 0;
}

int error_sys(char* ctx) {
    ft_putendl_fd("Error", 2);
    perror(ctx);
    return 0;
}
