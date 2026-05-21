#include "cub3d.h"

static char	*get_filename_raw(char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == '/')
		{
			while (s[i] == '/')
				i++;
			if (s[i])
			{
				s += i;
				i = 0;
			}
			else
				return (s);
		}
		i++;
	}
	return (s);
}

int	check_filename(char *s)
{
	// char	*name;
	// int		i;
	int		y;

	// i = 0;
	y = 0;
	if (!s)
		return (parsing_error_hub(2, NULL), 0);
	// name = ".cub";
	s = get_filename_raw(s);
	if (!s)
		return (parsing_error_hub(2, NULL), 0);
	y = ft_strlen(s);
	if (y < 5 || s[y - 4] != '.' || !s[y - 5])
		return (parsing_error_hub(5, NULL), 0);
	return (1);
}
