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
	char	*newline;
	int		i;

	lines = ft_calloc(ft_lstsize(lst) + 1, sizeof(char *));
	if (!lines)
		return (NULL);
	i = 0;
	while (lst)
	{
		lines[i] = lst->content;
		newline = ft_strchr(lines[i], '\n');
		if (newline)
			*newline = '\0';
		lst->content = NULL;
		lst = lst->next;
		i++;
	}
	return (lines);
}

static int	read_lines(int fd, t_list **lst)
{
	char	*line;
	t_list	*node;

	line = get_next_line(fd);
	if (!line)
		return (error("File: file is empty or a directory"));
	while (line)
	{
		node = ft_lstnew(line);
		if (!node)
			return (free(line), error("malloc failed"));
		ft_lstadd_back(lst, node);
		line = get_next_line(fd);
	}
	return (1);
}

// Single open, single pass: GNL -> linked list -> char ** (NULL-terminated).
char	**read_file(char *path)
{
	int		fd;
	t_list	*lst;
	char	**lines;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (error_sys(path), NULL);
	lst = NULL;
	if (!read_lines(fd, &lst))
		return (close(fd), ft_lstclear(&lst, free), NULL);
	close(fd);
	lines = list_to_array(lst);
	ft_lstclear(&lst, free);
	if (!lines)
		return (error("malloc failed"), NULL);
	return (lines);
}
