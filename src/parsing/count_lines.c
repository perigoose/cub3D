/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   count_lines.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 22:59:52 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/18 22:59:53 by csimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int count_lines(char *filename, int fd, int count, int i)
{
	char	*str;

    str = NULL;
    fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (err_hub(11, "in <count_lines.c>"), 0);
    while (1)
    {
		str = get_next_line(fd);
        if (!str)
            return (close(fd), (count));
		while (str[i])
		{
			if (str[i] == '\n')
		 	   count++;
			i++;
		}
		if (str[i - 1] != '\n')
			count++;
		i = 0;
		free(str);
	}
}
