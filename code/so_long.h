/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: prossi <prossi@student.42adel.org.au>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/02/21 20:15:54 by prossi            #+#    #+#             */
/*   Updated: 2024/10/17 21:48:03 by jianliew         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H 
# define FLOOR "assets/Floor.xpm"
# define WALL "assets/Wall.xpm"
# define PLAYER "assets/Player.xpm"
# define COLLECT "assets/Collectible.xpm"
# define EXIT "assets/Exit_Closed.xpm"
# define EXIT_F "assets/Exit_Opened.xpm"

# include <stdlib.h>
# include <stdio.h>
# include <fcntl.h>
# include <X11/X.h>
# include <X11/keysym.h>
# include "../gnl/get_next_line.h"
# include "../printf/ft_printf.h"
# include "../mlx_linux/mlx.h"

typedef struct s_img
{
	void	*p;
	void	*w;
	void	*c;
	void	*e;
	void	*eo;
	void	*f;
}	t_img;

typedef struct s_map
{
	t_img	img;
	char	**map;
	void	*eng;
	void	*win;
	int		*p_cord;
	int		*e_cord;
	int		c_cnt;
	int		steps;
	int		h;
	int		w;
}	t_map;

char	**dup_map(char *file, int height);

int		map_verify(char **map);

int		*map_get_player(char **map);

int		*map_get_exit(char **map);

int		map_get_collects(char **map);

int		forbidden_char(char ch, int end);

int		*check_wall(t_map *map_i);

int		*check_exit(t_map *map_i, int *sur);

int		ft_exit(t_map *map_i);

int		update_map(t_map *map_i, int *ori_cord);

int		flood_fill(char **map, int row, int col, int c_cnt);

int		count_lines(int fd);

void	free_map(char **map);

void	init_img(t_map *map_i, int s);

#endif
