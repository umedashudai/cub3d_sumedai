/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shuu <shuu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 17:00:14 by mawako            #+#    #+#             */
/*   Updated: 2025/09/09 18:01:58 by shuu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int tex_width;
int tex_height;
int		tex_bpp;
int		tex_line_len;
int		tex_endian;


static void	init_vars(t_vars *vars)
{
	vars->mlx = mlx_init();
	vars->win = mlx_new_window(vars->mlx, SCREENWIDTH, SCREENHEIGHT, "cub3d");
	vars->img = mlx_new_image(vars->mlx, SCREENWIDTH, SCREENHEIGHT);
	vars->addr = mlx_get_data_addr(vars->img, &vars->bpp,
			&vars->line_len, &vars->endian);
	vars->wall_img = mlx_xpm_file_to_image(vars->mlx, "./textures/test/east.xpm", &tex_width, &tex_height);
	vars->tex_addr = mlx_get_data_addr(vars->wall_img, &tex_bpp, &tex_line_len, &tex_endian);
	vars->keys.up = 0;
	vars->keys.down = 0;
	vars->keys.left = 0;
	vars->keys.right = 0;
	vars->keys.rot_left = 0;
	vars->keys.rot_right = 0;
	vars->last_time = get_time_in_ms();
}

static void	clear_map_to_walls(t_vars *vars)
{
	int	x;
	int	y;

	y = 0;
	while (y < MAPHEIGHT)
	{
		x = 0;
		while (x < MAPWIDTH)
		{
			vars->world_map[y][x] = 1;
			x++;
		}
		y++;
	}
}

int	main(int argc, char **argv)
{
	t_vars	vars;

	if (argc != 2)
	{
		ft_printf("Usage: %s map.cub\n", argv[0]);
		return (1);
	}
	init_vars(&vars);
	clear_map_to_walls(&vars);
	if (load_map(&vars, argv[1]) < 0)
		return (1);
	mlx_loop_hook(vars.mlx, render, &vars);
	mlx_hook(vars.win, 2, 1L << 0, key_press, &vars);
	mlx_hook(vars.win, 3, 1L << 1, key_release, &vars);
	mlx_loop(vars.mlx);
}
