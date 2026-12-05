/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_read.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elikavak <elikavak@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:10:47 by elikavak          #+#    #+#             */
/*   Updated: 2026/11/28 00:10:47 by elikavak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <fcntl.h>
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

static int	has_ber_extension(const char *path)
{
	size_t	length;

	length = 0;
	while (path[length] != '\0')
		length++;
	if (length < 5)
		return (0);
	length -= 4;
	if (path[length - 1] == '/')
		return (0);
	return (path[length] == '.' && path[length + 1] == 'b'
		&& path[length + 2] == 'e' && path[length + 3] == 'r');
}

static int	read_row(int fd, char *row, int max_width)
{
	ssize_t	bytes_read;
	char	tile;
	int		length;

	length = 0;
	bytes_read = read(fd, &tile, 1);
	while (bytes_read == 1 && tile != '\n')
	{
		if (length == max_width || tile == '\0')
			return (-1);
		if (row != NULL)
			row[length] = tile;
		length++;
		bytes_read = read(fd, &tile, 1);
	}
	if (bytes_read < 0 || (bytes_read == 1 && length == 0))
		return (-1);
	if (row != NULL)
		row[length] = '\0';
	return (length);
}

static const char	*measure_map(int fd, t_game *game)
{
	int	row_width;

	row_width = read_row(fd, NULL, INT_MAX);
	while (row_width > 0)
	{
		if (game->height == 0)
			game->width = row_width;
		if (row_width != game->width)
			return ("Map must be rectangular.");
		if (game->height == INT_MAX)
			return ("Map has too many rows.");
		game->height++;
		row_width = read_row(fd, NULL, INT_MAX);
	}
	if (row_width < 0)
		return ("Map contains an invalid or unreadable row.");
	if (game->height == 0)
		return ("Map file is empty.");
	return (NULL);
}

static const char	*load_rows(int fd, t_game *game)
{
	int	y;

	y = 0;
	if ((size_t)game->height + 1 > SIZE_MAX / sizeof(*game->map))
		return ("Map has too many rows.");
	game->map = malloc(((size_t)game->height + 1) * sizeof(*game->map));
	if (game->map == NULL)
		return ("Could not allocate the map.");
	game->map[0] = NULL;
	while (y < game->height)
	{
		game->map[y] = malloc((size_t)game->width + 1);
		if (game->map[y] == NULL)
			return ("Could not allocate a map row.");
		game->map[y + 1] = NULL;
		if (read_row(fd, game->map[y], game->width) != game->width)
			return ("Map changed or could not be read.");
		y++;
	}
	if (read_row(fd, NULL, game->width) != 0)
		return ("Map changed or could not be read.");
	return (NULL);
}

const char	*read_map(t_game *game, const char *path)
{
	const char	*error;
	int			fd;

	if (!has_ber_extension(path))
		return ("Map filename must end in .ber.");
	fd = open(path, O_RDONLY);
	if (fd == -1)
		return ("Cannot open the map file.");
	error = measure_map(fd, game);
	close(fd);
	if (error != NULL)
		return (error);
	fd = open(path, O_RDONLY);
	if (fd == -1)
		return ("Cannot reopen the map file.");
	error = load_rows(fd, game);
	close(fd);
	return (error);
}
