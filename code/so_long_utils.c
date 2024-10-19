/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncolomer <ncolomer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2019/10/07 16:26:33 by ncolomer          #+#    #+#             */
/*   Updated: 2024/10/17 21:16:59 by jianliew         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	free_map(char **map)
{
	int	row;

	row = -1;
	while (map[++row] != NULL)
		free(map[row]);
	free(map);
}

char	**dup_map(char *file, int height)
{
	char	**map;
	int		fd;
	int		row;

	fd = open(file, O_RDONLY);
	row = -1;
	map = malloc((height + 1) * sizeof(char *));
	while (++row <= height)
		map[row] = get_next_line(fd);
	return (map);
}

int	update_map(t_map *map_i, int *ori_cord)
{
	if (map_i->map[map_i->p_cord[1]][map_i->p_cord[0]] == 'C')
		map_i->c_cnt--;
	if (map_i->map[map_i->p_cord[1]][map_i->p_cord[0]] == 'E')
	{
		if (map_i->c_cnt <= 0)
			return (ft_exit(map_i));
	}
	if ((map_i->p_cord[0] != ori_cord[0]) || (map_i->p_cord[1] != ori_cord[1]))
		map_i->steps++;
	ft_printf("Steps maked: %d\n", map_i->steps);
	map_i->map[map_i->p_cord[1]][map_i->p_cord[0]] = 'P';
	return (0);
}

int	flood_fill(char **map, int row, int col, int track)
{
	char	dir[4];

	dir[0] = map[row][col + 1];
	dir[1] = map[row - 1][col];
	dir[2] = map[row + 1][col];
	dir[3] = map[row][col - 1];
	if (map[row][col] == 'C')
		track--;
	if (map[row][col] == 'E')
	{
		map[row][col] = 'F';
		return (--track);
	}
	map[row][col] = 'F';
	if ((dir[0] != '1') && (dir[0] != 'F'))
		track = flood_fill(map, row, col + 1, track);
	if ((dir[1] != '1') && (dir[1] != 'F'))
		track = flood_fill(map, row - 1, col, track);
	if ((dir[2] != '1') && (dir[2] != 'F'))
		track = flood_fill(map, row + 1, col, track);
	if ((dir[3] != '1') && (dir[3] != 'F'))
		track = flood_fill(map, row, col - 1, track);
	return (track);
}

int	ft_exit(t_map *map_i)
{
	int	index;

	index = -1;
	mlx_loop_end(map_i->eng);
	while (map_i->map[++index] != NULL)
		free(map_i->map[index]);
	free(map_i->map[index]);
	free(map_i->map);
	free(map_i->p_cord);
	free(map_i->e_cord);
	mlx_destroy_image(map_i->eng, map_i->img.p);
	mlx_destroy_image(map_i->eng, map_i->img.w);
	mlx_destroy_image(map_i->eng, map_i->img.f);
	mlx_destroy_image(map_i->eng, map_i->img.e);
	mlx_destroy_image(map_i->eng, map_i->img.eo);
	mlx_destroy_image(map_i->eng, map_i->img.c);
	return (1);
}
