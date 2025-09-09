/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hooks.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mawako <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 17:03:00 by mawako            #+#    #+#             */
/*   Updated: 2025/08/28 14:57:27 by mawako           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	key_press(int keycode, t_vars *vars)
{
	if (keycode == 119)
		vars->keys.up = 1;
	if (keycode == 115)
		vars->keys.down = 1;
	if (keycode == 97)
		vars->keys.left = 1;
	if (keycode == 100)
		vars->keys.right = 1;
	if (keycode == 65361)
		vars->keys.rot_left = 1;
	if (keycode == 65363)
		vars->keys.rot_right = 1;
	if (keycode == 65307)
		exit(0);
	return (0);
}

int	key_release(int keycode, t_vars *vars)
{
	if (keycode == 119)
		vars->keys.up = 0;
	if (keycode == 115)
		vars->keys.down = 0;
	if (keycode == 97)
		vars->keys.left = 0;
	if (keycode == 100)
		vars->keys.right = 0;
	if (keycode == 65361)
		vars->keys.rot_left = 0;
	if (keycode == 65363)
		vars->keys.rot_right = 0;
	return (0);
}
