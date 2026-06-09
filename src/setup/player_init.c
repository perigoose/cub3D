/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_init.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/07 00:26:26 by lrussier          #+#    #+#             */
/*   Updated: 2026/06/07 00:26:26 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	set_player(t_player *p, int x, int y, char c)
{
	p->x = x + 0.5;
	p->y = y + 0.5;
	p->dir_x = (c == 'E') - (c == 'W');
	p->dir_y = (c == 'S') - (c == 'N');
	p->plane_x = -p->dir_y * PLANE_LEN;
	p->plane_y = p->dir_x * PLANE_LEN;
}
