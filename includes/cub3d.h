/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shuu <shuu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 17:00:11 by mawako            #+#    #+#             */
/*   Updated: 2025/09/09 17:19:27 by shuu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <math.h>
# include <stdlib.h>
# include <mlx.h>
# include <fcntl.h>
# include <unistd.h>
# include <sys/time.h>
#include "../libft/libft.h"
# define SCREENWIDTH 640
# define SCREENHEIGHT 480
# define MAPWIDTH 60
# define MAPHEIGHT 60

typedef struct s_keys
{
	int	up;
	int	down;
	int	left;
	int	right;
	int	rot_left;
	int	rot_right;
}	t_keys;

typedef struct s_vars
{
	void	*mlx;
	void	*win;
	void	*img;
	char	*addr;
	void	*wall_img;
	char 	*tex_addr;
	int		bpp;
	int		line_len;
	int		endian;
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
	int		world_map[MAPHEIGHT][MAPWIDTH];
	t_keys	keys;
	long	last_time;
	double	delta_time;
}	t_vars;

typedef struct s_vline
{
	int	start;
	int	end;
	int	color;
}	t_vline;

void	my_pixel_put(t_vars *vars, int x, int y, int color);
void	draw_background(t_vars *vars);
void	draw_walls(t_vars *vars);
void	draw_vline(t_vars *vars, int x, t_vline v);
void	set_player_start(t_vars *vars, char c, int x, int y);
void	move_forward(t_vars *vars, double move_speed);
void	move_backward(t_vars *vars, double move_speed);
void	move_left(t_vars *vars, double move_speed);
void	move_right(t_vars *vars, double move_speed);
void	rotate_right(t_vars *vars, double rot_speed);
void	rotate_left(t_vars *vars, double rot_speed);
int		render(t_vars *vars);
int		key_press(int keycode, t_vars *vars);
int		key_release(int keycode, t_vars *vars);
int		load_map(t_vars *vars, const char *path);
long	get_time_in_ms(void);
void	update_delta_time(t_vars *vars);

#endif
