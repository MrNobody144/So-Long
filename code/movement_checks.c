/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement_checks.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncolomer <ncolomer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2019/10/07 16:26:33 by ncolomer          #+#    #+#             */
/*   Updated: 2024/10/17 21:47:13 by jianliew         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	*check_wall(t_map *map_i)
{
	int	*sur;
	int	index;

	index = -1;
	sur = malloc(4 * sizeof(int));
	if (!sur)
		return (NULL);
	while (++index < 4)
		sur[index] = 0;
	if (map_i->map[map_i->p_cord[1]][map_i->p_cord[0] - 1] != '1')
		sur[0] = 1;
	if (map_i->map[map_i->p_cord[1] - 1][map_i->p_cord[0]] != '1')
		sur[1] = 1;
	if (map_i->map[map_i->p_cord[1] + 1][map_i->p_cord[0]] != '1')
		sur[2] = 1;
	if (map_i->map[map_i->p_cord[1]][map_i->p_cord[0] + 1] != '1')
		sur[3] = 1;
	return (sur);
}

int	*check_exit(t_map *map_i, int *sur)
{
	if (sur[0])
	{
		if (map_i->map[map_i->p_cord[1]][map_i->p_cord[0] - 1] == 'E')
			sur[0] = 0;
	}
	if (sur[1])
	{
		if (map_i->map[map_i->p_cord[1] - 1][map_i->p_cord[0]] == 'E')
			sur[1] = 0;
	}
	if (sur[2])
	{
		if (map_i->map[map_i->p_cord[1] + 1][map_i->p_cord[0]] == 'E')
			sur[2] = 0;
	}
	if (sur[3])
	{
		if (map_i->map[map_i->p_cord[1]][map_i->p_cord[0] + 1] == 'E')
			sur[3] = 0;
	}
	return (sur);
}

int	count_lines(int fd)
{
	char	*line;
	int		cnt;

	cnt = 0;
	while (fd)
	{
		line = get_next_line(fd);
		if (!line)
			return (cnt);
		free(line);
		cnt++;
	}
	return (cnt);
}

void	init_img(t_map *map_i, int s)
{
	map_i->eng = mlx_init();
	map_i->img.p = mlx_xpm_file_to_image(map_i->eng, PLAYER, &s, &s);
	map_i->img.w = mlx_xpm_file_to_image(map_i->eng, WALL, &s, &s);
	map_i->img.c = mlx_xpm_file_to_image(map_i->eng, COLLECT, &s, &s);
	map_i->img.e = mlx_xpm_file_to_image(map_i->eng, EXIT, &s, &s);
	map_i->img.eo = mlx_xpm_file_to_image(map_i->eng, EXIT_F, &s, &s);
	map_i->img.f = mlx_xpm_file_to_image(map_i->eng, FLOOR, &s, &s);
}
