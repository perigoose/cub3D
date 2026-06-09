/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_id.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/08 21:49:31 by lrussier          #+#    #+#             */
/*   Updated: 2026/06/08 21:49:31 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_id(const char *line, const char *id, size_t len)
{
	return (!ft_strncmp(line, id, len) && ft_isinset(line[len], " \t"));
}
