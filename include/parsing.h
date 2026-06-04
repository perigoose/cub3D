#ifndef PARSING_H
# define PARSING_H

# include "cub3d.h"

typedef struct s_parse_colors
{
	char	*temp;
	int		counterf;
	int		counterc;
}	t_parse_colors;

/* ***************************** */
/*     FUNCTION DECLARATIONS     */
/* ***************************** */

int	file_name_and_validity_check(int ac, char **av);
int	parse_file(t_cub *map_data, char *av);
int	parse_colors(t_cub *map_d, char *av, int fd);
int	parse_map(t_cub *map_d, char *filename, int n_lines);
int	parse_textures(t_cub *map_d, char *av, int fd, char *temp);
int	verify_map(char **map);


#endif
