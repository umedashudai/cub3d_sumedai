/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shuu <shuu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 13:29:31 by mawako            #+#    #+#             */
/*   Updated: 2025/09/09 17:56:30 by shuu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_map_line(const char *s)
{
	int	i;
	int	has_tile;

	if (!s)
		return (0);
	i = 0;
	has_tile = 0;
	while (s[i] && s[i] != '\n')
	{
		if (s[i] != '0' && s[i] != '1' && s[i] != 'N' && s[i] != 'S'
			&& s[i] != 'E' && s[i] != 'W' && s[i] != ' ' && s[i] != '\t')
			return (0);
		if (s[i] == '0' || s[i] == '1' || s[i] == 'N'
			|| s[i] == 'S' || s[i] == 'E' || s[i] == 'W')
			has_tile = 1;
		i++;
	}
	return (has_tile);
}

static void	parse_map_line(t_vars *v, char *line, int row)
{
	int		x;
	char	c;

	x = 0;
	while (line[x] && line[x] != '\n' && x < MAPWIDTH)
	{
		c = line[x];
		if (c == '1' || c == ' ' || c == '\t')
			v->world_map[row][x] = 1;
		else if (c == '0')
			v->world_map[row][x] = 0;
		else if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
		{
			set_player_start(v, c, x, row);
			v->world_map[row][x] = 0;
		}
		else
			v->world_map[row][x] = 1;
		x++;
	}
	while (x < MAPWIDTH)
		v->world_map[row][x++] = 1;
}

static int	skip_to_map(int fd, char **line)
{
	*line = get_next_line(fd);
	while (*line && !is_map_line(*line))
	{
		free(*line);
		*line = get_next_line(fd);
	}
	if (!*line)
		return (-1);
	return (0);
}

static int	read_map_rows(t_vars *v, int fd, char **line)
{
	int	row;

	row = 0;
	while (*line && row < MAPHEIGHT && is_map_line(*line))
	{
		parse_map_line(v, *line, row);
		free(*line);
		*line = get_next_line(fd);
		row++;
	}
	return (row);
}

// void load_txture()
// {
	
// }

int	load_map(t_vars *v, const char *path)
{
	int		fd;
	char	*line;
	int		rows;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (perror("open"), -1);
	// load_texture();
	if (skip_to_map(fd, &line) < 0)
		return (close(fd), ft_printf("Error: no map\n"), -1);
	rows = read_map_rows(v, fd, &line);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	if (rows == 0)
		return (ft_printf("Error: empty map\n"), -1);
	return (0);
}
