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

// step = walk dir on grid; side = dist from player to first cell border.
static void	init_steps(t_ray *ray, t_player *p)
{
	if (ray->dir_x < 0)
	{
		ray->step_x = -1;
		ray->side_x = (p->x - ray->map_x) * ray->delta_x;
	}
	else
	{
		ray->step_x = 1;
		ray->side_x = (ray->map_x + 1.0 - p->x) * ray->delta_x;
	}
	if (ray->dir_y < 0)
	{
		ray->step_y = -1;
		ray->side_y = (p->y - ray->map_y) * ray->delta_y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_y = (ray->map_y + 1.0 - p->y) * ray->delta_y;
	}
}

// Sets ray direction + DDA step/delta for screen column `x`.
void	init_ray(t_ray *ray, t_player *p, int x)
{
	double	camera_x;

	camera_x = 2.0 * x / WIDTH - 1.0;
	ray->dir_x = p->dir_x + p->plane_x * camera_x;
	ray->dir_y = p->dir_y + p->plane_y * camera_x;
	ray->map_x = (int)p->x;
	ray->map_y = (int)p->y;
	ray->delta_x = fabs(1.0 / ray->dir_x);
	ray->delta_y = fabs(1.0 / ray->dir_y);
	init_steps(ray, p);
}

// Walks the grid border-to-border until a wall ('1') is hit.
void	run_dda(t_ray *ray, char **map)
{
	int	hit;

	hit = 0;
	while (!hit)
	{
		if (ray->side_x < ray->side_y)
		{
			ray->side_x += ray->delta_x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->side_y += ray->delta_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
		if (map[ray->map_y][ray->map_x] == '1')
			hit = 1;
	}
}

// Perpendicular distance: avoids fisheye distortion.
void	set_perp_dist(t_ray *ray)
{
	if (ray->side == 0)
		ray->perp_dist = ray->side_x - ray->delta_x;
	else
		ray->perp_dist = ray->side_y - ray->delta_y;
}

// Projected wall height + clamped vertical draw bounds.
void	set_column(t_ray *ray)
{
	ray->line_h = (int)(HEIGHT / ray->perp_dist);
	ray->start = -ray->line_h / 2 + HEIGHT / 2;
	ray->end = ray->line_h / 2 + HEIGHT / 2;
	if (ray->start < 0)
		ray->start = 0;
	if (ray->end >= HEIGHT)
		ray->end = HEIGHT - 1;
}

// Full pipeline for one screen column.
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
