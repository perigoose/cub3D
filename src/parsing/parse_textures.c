#include "parsing.h"

int	parse_textures(t_cub *map_d, char *av, int fd, char *temp)
{
	fd = open(av, O_RDONLY);
	if (fd < 0)
		return (err_hub(0, "in " __FILE__", 'open' failed."), 0);
	while (1)
	{
		temp = get_next_line(fd);
		if (!temp)
			break ;
		if (read(fd, NULL, 0) < 0)
			return (err_hub(12, __FILE__ " (read error)"), close(fd), 0);
		if (ft_strncmp(temp, "NO ", 3) == 0 && !map_d->no_texture)
			map_d->no_texture = temp;
		else if (ft_strncmp(temp, "SO ", 3) == 0 && !map_d->so_texture)
			map_d->so_texture = temp;
		else if (ft_strncmp(temp, "WE ", 3) == 0 && !map_d->we_texture)
			map_d->we_texture = temp;
		else if (ft_strncmp(temp, "EA ", 3) == 0 && !map_d->ea_texture)
			map_d->ea_texture = temp;
		else
			free(temp);
	}
	if (!map_d->no_texture
		|| !map_d->so_texture || !map_d->we_texture || !map_d->ea_texture)
		return (err_hub(6, NULL), free(temp), close(fd), 0);
	return (close(fd), 1);
}
