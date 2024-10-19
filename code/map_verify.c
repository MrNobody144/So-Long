/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_verify.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncolomer <ncolomer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2019/10/07 16:26:33 by ncolomer          #+#    #+#             */
/*   Updated: 2019/10/14 11:48:50 by ncolomer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	map_verify(char **map)
{
	int	row;
	int	col;

	row = 0;
	col = 0;
	while (map[row] != NULL)
	{
		if (((row == 0) || (map[row + 1] == NULL)) && (map[row][col] != '1'))
			return (0);
		else if (map[row][0] != '1')
			return (0);
		else if ((map[row][col + 1] == '\0') && (map[row][col] != '1'))
			return (0);
		else if (forbidden_char(map[row][col], 0))
			return (0);
		if ((map[row][col + 1] == '\n') || map[row][col + 1] == '\0')
		{
			if ((map[++row] != NULL) && forbidden_char(map[row][col + 1], 1))
				return (0);
			col = 0;
		}
		col++;
	}
	return (1);
}

int	*map_get_player(char **map)
{
	int	*cords;
	int	row;
	int	col;

	cords = NULL;
	row = 1;
	col = 1;
	while (map[row + 1] != NULL)
	{
		if ((!cords) && (map[row][col] == 'P'))
		{
			cords = malloc(2 * sizeof(int));
			if (!cords)
				return (NULL);
			cords[0] = col;
			cords[1] = row;
		}
		else if (map[row][col] == 'P')
			return (NULL);
		if ((map[row][++col + 1] == '\n') && (row++))
			col = 0;
	}
	return (cords);
}

int	*map_get_exit(char **map)
{
	int	*cords;
	int	row;
	int	col;

	cords = NULL;
	row = 1;
	col = 1;
	while (map[row + 1] != NULL)
	{
		if ((!cords) && (map[row][col] == 'E'))
		{
			cords = malloc(2 * sizeof(int));
			if (!cords)
				return (NULL);
			cords[0] = col;
			cords[1] = row;
		}
		else if (map[row][col] == 'E')
			return (NULL);
		if ((map[row][++col + 1] == '\n') && (row++))
			col = 0;
	}
	return (cords);
}

int	map_get_collects(char **map)
{
	int	collectibles;
	int	row;
	int	col;

	collectibles = 0;
	row = 1;
	col = 1;
	while (map[row + 1] != NULL)
	{
		if (map[row][col] == 'C')
			collectibles++;
		if ((map[row][++col + 1] == '\n') && (row++))
			col = 1;
	}
	return (collectibles);
}

int	forbidden_char(char ch, int end)
{
	if (!end)
	{
		if ((ch == '0') || (ch == '1') || (ch == 'E'))
			return (0);
		if ((ch == 'P') || (ch == 'C'))
			return (0);
	}
	if ((ch == '\n') || (ch == '\0'))
		return (0);
	return (1);
}
