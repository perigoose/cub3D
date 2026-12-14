#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

#include "cub3d.h"
#include "libft.h"

static char** list_to_array(list_t* lst) {
    char** lines;
    char* newline;
    int i;

    lines = ft_calloc(ft_lstsize(lst) + 1, sizeof(char*));
    if (!lines) {
        return NULL;
    }
    i = 0;
    while (lst) {
        lines[i] = lst->content;
        newline = ft_strchr(lines[i], '\n');
        if (newline) {
            *newline = '\0';
        }
        lst->content = NULL;
        lst = lst->next;
        i++;
    }
    return lines;
}

static int read_lines(int fd, list_t** lst) {
    char* line;
    list_t* node;

    line = get_next_line(fd);
    if (!line) {
        return error("File: file is empty or a directory");
    }
    while (line) {
        node = ft_lstnew(line);
        if (!node) {
            free(line);
            return error("malloc failed");
        }
        ft_lstadd_back(lst, node);
        line = get_next_line(fd);
    }
    return 1;
}

// Single open, single pass: GNL -> linked list -> char ** (NULL-terminated).
char** read_file(char* path) {
    int fd;
    list_t* lst;
    char** lines;

    fd = open(path, O_RDONLY);
    if (fd < 0) {
        error_sys(path);
        return NULL;
    }
    lst = NULL;
    if (!read_lines(fd, &lst)) {
        close(fd);
        ft_lstclear(&lst, free);
        return NULL;
    }
    close(fd);
    lines = list_to_array(lst);
    ft_lstclear(&lst, free);
    if (!lines) {
        error("malloc failed");
        return NULL;
    }
    return lines;
}
