/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shuu <shuu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 17:39:48 by mawako            #+#    #+#             */
/*   Updated: 2025/09/09 17:59:36 by shuu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "ray.h"

extern int tex_line_len;
extern int tex_bpp;
extern int tex_addr;
extern int tex_width;
extern int tex_height;

void	perform_dda(t_vars *vars, t_ray *ray)
{
	while (!ray->hit)
	{
		if (ray->side_dist_x < ray->side_dist_y)
		{
			ray->side_dist_x += ray->delta_dist_x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->side_dist_y += ray->delta_dist_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
		if (ray->map_x < 0 || ray->map_x >= MAPWIDTH
			|| ray->map_y < 0 || ray->map_y >= MAPHEIGHT)
		{
			ray->hit = 1;
			break ;
		}
		if (vars->world_map[ray->map_y][ray->map_x] > 0)
			ray->hit = 1;
	}
}

static double	compute_perp_dist(t_vars *vars, t_ray *ray)
{
	double	d;

	if (ray->side == 0)
		d = (ray->map_x - vars->pos_x + (1 - ray->step_x) * 0.5)
			/ ray->ray_dir_x;
	else
		d = (ray->map_y - vars->pos_y + (1 - ray->step_y) * 0.5)
			/ ray->ray_dir_y;
	if (d < 1e-4)
		d = 1e-4;
	return (d);
}

static void	calc_bounds(double dist, t_vline *v)
{
	int	h;

	h = (int)(SCREENHEIGHT / dist);
	v->start = -h / 2 + SCREENHEIGHT / 2;
	if (v->start < 0)
		v->start = 0;
	v->end = h / 2 + SCREENHEIGHT / 2;
	if (v->end >= SCREENHEIGHT)
		v->end = SCREENHEIGHT - 1;
}

// void	draw_stripe(t_vars *vars, int x, t_ray *ray)
// {
// 	double	dist;
// 	t_vline	v;
// 	double wallX;

// 	dist = compute_perp_dist(vars, ray);
// 	calc_bounds(dist, &v);
// 	if (ray->side == 0)
//         wallX = vars->pos_y + dist * ray->ray_dirY;
//     else
//         wallX = vars->posX + dist * ray->ray_dirX;
// 	// v.color = 0xFF0000;
// 	// if (ray->side == 1)
// 	// 	v.color /= 2;
// 	v.color = *(int *)(vars->tex_addr + (texY * tex_line_size + texX * (tex_bpp / 8)));
// 	if (ray->side == 1)
// 		v.color = 0xFF0000;
// 	draw_vline(vars, x, v);
// }


void draw_stripe(t_vars *vars, int x, t_ray *ray)
{
    double dist = compute_perp_dist(vars, ray);
    t_vline v;
    calc_bounds(dist, &v);

    double wallX;
    if (ray->side == 0)
        wallX = vars->pos_y + dist * ray->ray_dir_y;
    else
        wallX = vars->pos_x + dist * ray->ray_dir_x;
    wallX -= floor(wallX);
    int texX = (int)(wallX * (double)tex_width);
    if ((ray->side == 0 && ray->ray_dir_x > 0) || 
        (ray->side == 1 && ray->ray_dir_y < 0))
        texX = tex_width - texX - 1;

    int lineHeight = v.end - v.start;
    double step = 1.0 * tex_height / lineHeight;
    double texPos = (v.start - SCREENHEIGHT / 2 + lineHeight / 2) * step;

    for (int y = v.start; y < v.end; y++)
    {
        int texY = (int)texPos & (tex_height - 1);
        texPos += step;

        int color = *(int *)(vars->tex_addr + (texY * tex_line_len + texX * (tex_bpp / 8)));
        if (ray->side == 1)
            color = (color >> 1) & 0x7F7F7F;

        my_pixel_put(vars, x, y, color);
    }
}


void	cast_single_ray(t_vars *vars, int x)
{
	t_ray	ray;

	init_ray(vars, x, &ray);
	perform_dda(vars, &ray);
	draw_stripe(vars, x, &ray);
}
