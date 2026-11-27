/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_check.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elikavak <elikavak@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:18:04 by elikavak          #+#    #+#             */
/*   Updated: 2026/11/28 00:39:39 by elikavak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <stdint.h>
#include <stdlib.h>

static char	*copy_tiles(const t_game *game, size_t cells)
{
	char	*tiles;
	size_t	position;
	int		x;
	int		y;

	tiles = malloc(cells);
	if (tiles == NULL)
		return (NULL);
	position = 0;
	y = 0;
	while (y < game->height)
	{
		x = 0;
		while (x < game->width)
		{
			tiles[position] = game->map[y][x];
			position++;
			x++;
		}
		y++;
	}
	return (tiles);
}

static void	visit_tile(char *tiles, size_t *stack, size_t *used, size_t pos)
{
	if (tiles[pos] == '1')
		return ;
	if (tiles[pos] != 'E')
	{
		stack[*used] = pos;
		(*used)++;
	}
	tiles[pos] = '1';
}

static void	flood_fill(char *tiles, size_t *stack, size_t width, size_t start)
{
	size_t	used;
	size_t	pos;

	used = 0;
	visit_tile(tiles, stack, &used, start);
	while (used > 0)
	{
		used--;
		pos = stack[used];
		visit_tile(tiles, stack, &used, pos - 1);
		visit_tile(tiles, stack, &used, pos + 1);
		visit_tile(tiles, stack, &used, pos - width);
		visit_tile(tiles, stack, &used, pos + width);
	}
}

static const char	*path_error(const char *tiles, size_t cells)
{
	size_t	pos;

	pos = 0;
	while (pos < cells)
	{
		if (tiles[pos] == 'C')
			return ("A collectible is unreachable.");
		if (tiles[pos] == 'E')
			return ("The exit is unreachable.");
		pos++;
	}
	return (NULL);
}

const char	*validate_path(const t_game *game)
{
	size_t		cells;
	char		*tiles;
	size_t		*stack;
	const char	*error;

	if (game->width <= 0 || game->height <= 0
		|| (size_t)game->height > SIZE_MAX / sizeof(*stack) / game->width)
		return ("Invalid map dimensions for path check.");
	cells = (size_t)game->width * game->height;
	tiles = copy_tiles(game, cells);
	if (tiles == NULL)
		return ("Could not allocate path data.");
	stack = malloc(cells * sizeof(*stack));
	if (stack == NULL)
	{
		free(tiles);
		return ("Could not allocate path data.");
	}
	flood_fill(tiles, stack, game->width,
		(size_t)game->player_y * game->width + game->player_x);
	error = path_error(tiles, cells);
	free(stack);
	free(tiles);
	return (error);
}
