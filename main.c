/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elikavak <elikavak@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:06:59 by elikavak          #+#    #+#             */
/*   Updated: 2026/11/28 01:06:13 by elikavak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "mlx.h"
#include <stdlib.h>
#include <unistd.h>

static int	report_error(const char *message)
{
	size_t	length;

	length = 0;
	while (message[length] != '\0')
		length++;
	write(STDERR_FILENO, "Error\n", 6);
	write(STDERR_FILENO, message, length);
	write(STDERR_FILENO, "\n", 1);
	return (EXIT_FAILURE);
}

static void	free_map(char **map)
{
	int	row;

	if (map == NULL)
		return ;
	row = 0;
	while (map[row] != NULL)
	{
		free(map[row]);
		row++;
	}
	free(map);
}

static void	destroy_images(t_game *game)
{
	if (game->floor_image != NULL)
		mlx_destroy_image(game->mlx, game->floor_image);
	if (game->wall_image != NULL)
		mlx_destroy_image(game->mlx, game->wall_image);
	if (game->player_image != NULL)
		mlx_destroy_image(game->mlx, game->player_image);
	if (game->collectible_image != NULL)
		mlx_destroy_image(game->mlx, game->collectible_image);
	if (game->exit_image != NULL)
		mlx_destroy_image(game->mlx, game->exit_image);
}

static void	cleanup_game(t_game *game)
{
	if (game->mlx != NULL)
	{
		destroy_images(game);
		if (game->window != NULL)
			mlx_destroy_window(game->mlx, game->window);
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	free_map(game->map);
	*game = (t_game){0};
}

int	main(int argc, char **argv)
{
	t_game		game;
	const char	*error;

	if (argc != 2)
		return (report_error("Usage = ./so_long <map name>"));
	game = (t_game){0};
	error = read_map(&game, argv[1]);
	if (error == NULL)
		error = validate_map(&game);
	if (error == NULL)
		error = validate_path(&game);
	if (error == NULL)
		error = run_window(&game);
	cleanup_game(&game);
	if (error != NULL)
		return (report_error(error));
	return (EXIT_SUCCESS);
}
