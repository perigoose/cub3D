/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   controls.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/01 14:22:42 by lrussier          #+#    #+#             */
/*   Updated: 2026/06/05 11:50:44 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// TODO: movement
int	on_keydown(int keycode, t_cub *cub)
{
	if (keycode == KEY_ESC)
		game_close(cub, 0);
	return (0);
}
