#include "parsing.h"

int	count_lines(char *filename)
{
	char	*line;
	int		fd;
	int		cnt;

	fd = open(filename, O_RDONLY);
	cnt = 0;
	if (fd < 0)
		return (err_hub(11, "in "__FILE__), 0);
	line = get_next_line(fd);
	while (line)
	{
		cnt++;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (cnt);
}
