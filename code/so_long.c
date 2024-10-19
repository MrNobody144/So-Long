/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncolomer <ncolomer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2019/10/07 16:26:33 by ncolomer          #+#    #+#             */
/*   Updated: 2024/10/17 22:07:21 by jianliew         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	draw_map(t_map *map_i, int row, int col, int s)
{
	void	*img;

	while (row >= 0)
	{
		if (map_i->map[row][col] == '0')
			img = map_i->img.f;
		else if (map_i->map[row][col] == '1')
			img = map_i->img.w;
		else if (map_i->map[row][col] == 'P')
			img = map_i->img.p;
		else if (map_i->map[row][col] == 'C')
			img = map_i->img.c;
		else if ((map_i->map[row][col] == 'E') && (map_i->c_cnt > 0))
			img = map_i->img.e;
		else if (map_i->map[row][col] == 'E')
			img = map_i->img.eo;
		mlx_put_image_to_window(map_i->eng, map_i->win, img, col * s, row * s);
		if (--col < 0)
		{
			row--;
			col = map_i->w - 1;
		}
	}
	return (0);
}

static int	key_pressed(int key, t_map *map_i)
{
	int	*dir;
	int	ori_cord[2];

	dir = check_wall(map_i);
	ori_cord[0] = map_i->p_cord[0];
	ori_cord[1] = map_i->p_cord[1];
	if (map_i->c_cnt > 0)
		dir = check_exit(map_i, dir);
	if (((key == XK_a) || (key == XK_A) || (key == XK_Left)) && (dir[0]))
		map_i->map[map_i->p_cord[1]][--map_i->p_cord[0] + 1] = '0';
	else if (((key == XK_w) || (key == XK_W) || (key == XK_Up)) && (dir[1]))
		map_i->map[--map_i->p_cord[1] + 1][map_i->p_cord[0]] = '0';
	else if (((key == XK_s) || (key == XK_S) || (key == XK_Down)) && (dir[2]))
		map_i->map[++map_i->p_cord[1] - 1][map_i->p_cord[0]] = '0';
	else if (((key == XK_d) || (key == XK_D) || (key == XK_Right)) && (dir[3]))
		map_i->map[map_i->p_cord[1]][++map_i->p_cord[0] - 1] = '0';
	else if ((key == XK_q) || (key == XK_Q) || (key == XK_Escape))
		return (free(dir), mlx_loop_end(map_i->eng), ft_exit(map_i));
	free(dir);
	if (update_map(map_i, ori_cord))
		return (1);
	return (draw_map(map_i, map_i->h - 2, map_i->w - 1, 16));
}

static t_map	map_init(char *map_file, t_map map_info, int idx, int line)
{
	char	**game_map;
	int		fd;

	line = count_lines(open(map_file, O_RDONLY));
	fd = open(map_file, O_RDONLY);
	map_info.map = NULL;
	game_map = malloc((line + 1) * sizeof(char *));
	if (!game_map || line < 3)
		return (map_info);
	while (++idx <= line)
		game_map[idx] = get_next_line(fd);
	if (!map_verify(game_map))
		return (map_info);
	map_info.map = game_map;
	map_info.p_cord = map_get_player(game_map);
	map_info.e_cord = map_get_exit(game_map);
	map_info.c_cnt = map_get_collects(game_map);
	map_info.h = line;
	map_info.w = ft_strlen(game_map[0]) - 1;
	map_info.steps = 0;
	return (map_info);
}

static int	play_game(t_map map_i)
{
	int	win_w;
	int	win_h;

	win_w = map_i.w * 16;
	win_h = map_i.h * 16;
	init_img(&map_i, 16);
	if (!map_i.eng)
		return (-1);
	map_i.win = mlx_new_window(map_i.eng, win_w, win_h, "My Game");
	if (!map_i.eng)
		return (free(map_i.win), -1);
	draw_map(&map_i, map_i.h - 1, map_i.w - 1, 16);
	mlx_hook(map_i.win, 17, 0, &ft_exit, &map_i);
	mlx_hook(map_i.win, KeyPress, KeyPressMask, &key_pressed, &map_i);
	mlx_loop(map_i.eng);
	mlx_destroy_window(map_i.eng, map_i.win);
	mlx_destroy_display(map_i.eng);
	free(map_i.eng);
	return (0);
}

int	main(int argc, char **argv)
{
	t_map	map_info;
	char	**map;
	char	*f;
	int		n[3];

	if ((argc != 2) || (open(argv[1], O_RDONLY) < 0))
		return (ft_printf("Error\nProvide a file only\n"), -1);
	f = argv[1];
	n[0] = ft_strlen(argv[1]);
	if ((f[n[0] - 1] != 'b') && (f[n[0] - 1] != 'e') && (f[n[0] - 1] != 'r'))
		return (ft_printf("Error\nProvide a .ber file\n"), -1);
	map_info = map_init(argv[1], map_info, -1, 0);
	if (!map_info.map || (map_info.h == map_info.w) || (map_info.w < 3))
		return (ft_printf("Error\nMap isn't properly drawn\n"), -1);
	if (!map_info.p_cord || !map_info.e_cord || !map_info.c_cnt)
		return (ft_printf("Error\nMap without correct entities\n"), -1);
	n[1] = map_info.p_cord[1];
	n[2] = map_info.p_cord[0];
	map = dup_map(argv[1], map_info.h);
	if (flood_fill(map, n[1], n[2], map_info.c_cnt + 1))
		return (ft_printf("Error\nInvalid path\n"), free_map(map), -1);
	if (play_game(map_info) < 0)
		return (ft_printf("Error\nGame Crashed!!!\n"), free_map(map), -1);
	return (ft_printf("\n------YOU WON!!!++++++\n"), free_map(map), 0);
}
