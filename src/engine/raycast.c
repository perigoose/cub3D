/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/07 19:41:13 by lrussier          #+#    #+#             */
/*   Updated: 2026/06/07 19:41:13 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// Set perpendicular distance to avoid fisheye distortion.
static void	set_perp_dist(t_ray *ray)
{
	if (ray->side == 0)
		ray->perp_dist = ray->side_x - ray->delta_x;
	else
		ray->perp_dist = ray->side_y - ray->delta_y;
}

// Projected wall height + clamped vertical draw bounds.
static void	set_column(t_ray *ray)
{
	ray->line_h = (int)(HEIGHT / ray->perp_dist);
	ray->start = -ray->line_h / 2 + HEIGHT / 2;
	ray->end = ray->line_h / 2 + HEIGHT / 2;
	if (ray->start < 0)
		ray->start = 0;
	if (ray->end >= HEIGHT)
		ray->end = HEIGHT - 1;
}

// Full pipeline for 1 screen column (x).
void	cast_ray(t_cub *cub, int x)
{
	t_ray	ray;

	init_ray(&ray, &cub->player, x);
	run_dda(&ray, cub->map);
	set_perp_dist(&ray);
	set_wall_x(&ray, &cub->player);
	set_column(&ray);
	draw_column(cub, x, &ray);
}
