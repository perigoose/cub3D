/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/05 13:33:08 by lrussier          #+#    #+#             */
/*   Updated: 2026/06/05 13:33:08 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static char	**list_to_array(t_list *lst)
{
	char	**lines;
	int		i;

	lines = ft_calloc(ft_lstsize(lst) + 1, sizeof(char *));
	if (!lines)
		return (NULL);
	i = 0;
	while (lst)
	{
		lines[i] = lst->content;
		lst->content = NULL;
		lst = lst->next;
		i++;
	}
	return (lines);
}

// Single open, single pass: GNL -> linked list -> char ** (NULL-terminated).
char	**read_file(char *path)
{
	int		fd;
	t_list	*lst;
	t_list	*node;
	char	*line;
	char	**lines;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (err_hub(9, "in <read_file>"), NULL);
	lst = NULL;
	line = get_next_line(fd);
	while (line)
	{
		node = ft_lstnew(line);
		if (!node)
			return (free(line), close(fd), ft_lstclear(&lst, free), NULL);
		ft_lstadd_back(&lst, node);
		line = get_next_line(fd);
	}
	close(fd);
	lines = list_to_array(lst);
	ft_lstclear(&lst, free);
	if (!lines)
		return (err_hub(10, "in <read_file>"), NULL);
	return (lines);
}
