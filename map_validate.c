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
#include <limits.h>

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

static size_t	count_tile(const t_game *game, char tile)
{
	size_t	count;
	int		x;
	int		y;

	count = 0;
	y = 0;
	while (y < game->height)
	{
		x = 0;
		while (x < game->width)
		{
			if (game->map[y][x] == tile)
				count++;
			x++;
		}
		y++;
	}
	return (count);
}

static void	find_player(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->height)
	{
		x = 0;
		while (x < game->width)
		{
			if (game->map[y][x] == 'P')
			{
				game->player_x = x;
				game->player_y = y;
				return ;
			}
			x++;
		}
		y++;
	}
}

const char	*validate_map(t_game *game)
{
	size_t	collectibles;

	if (!valid_chars(game))
		return ("Map contains an invalid character.");
	if (!check_walls(game))
		return ("Map must be surrounded by walls.");
	if (count_tile(game, 'P') != 1)
		return ("Map must contain exactly one player (P).");
	if (count_tile(game, 'E') != 1)
		return ("Map must contain exactly one exit (E).");
	collectibles = count_tile(game, 'C');
	if (collectibles == 0)
		return ("Map must contain at least one collectible (C).");
	if (collectibles > INT_MAX)
		return ("Map contains too many collectibles.");
	game->collectibles = (int)collectibles;
	find_player(game);
	return (NULL);
}
