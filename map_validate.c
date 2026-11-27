/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elikavak <elikavak@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:14:44 by elikavak          #+#    #+#             */
/*   Updated: 2026/11/28 01:13:56 by elikavak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	valid_chars(const t_game *game)
{
	int		x;
	int		y;
	char	tile;

	y = 0;
	while (y < game->height)
	{
		x = 0;
		while (x < game->width)
		{
			tile = game->map[y][x];
			if (tile != '0' && tile != '1' && tile != 'P'
				&& tile != 'E' && tile != 'C')
				return (0);
			x++;
		}
		y++;
	}
	return (1);
}

static int	check_walls(const t_game *game)
{
	int	x;
	int	y;

	x = 0;
	while (x < game->width)
	{
		if (game->map[0][x] != '1'
			|| game->map[game->height - 1][x] != '1')
			return (0);
		x++;
	}
	y = 0;
	while (y < game->height)
	{
		if (game->map[y][0] != '1' || game->map[y][game->width - 1] != '1')
			return (0);
		y++;
	}
	return (1);
}

const char	*validate_map(t_game *game)
{
	if (!valid_chars(game))
		return ("Map contains an invalid character.");
	if (!check_walls(game))
		return ("Map must be surrounded by walls.");
	return (NULL);
}
