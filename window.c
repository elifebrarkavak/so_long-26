/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elikavak <elikavak@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:24:27 by elikavak          #+#    #+#             */
/*   Updated: 2026/11/28 01:13:46 by elikavak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "mlx.h"
#include <stdint.h>

#define KEY_PRESS_EVENT 2
#define KEY_PRESS_MASK 1
#define WINDOW_CLOSE_EVENT 17

int	stop_loop(void *param)
{
	t_game	*game;

	game = param;
	mlx_loop_end(game->mlx);
	return (0);
}

const char	*run_window(t_game *game)
{
	const char	*error;

	if (game->width - 1 > INT16_MAX / TILE_SIZE
		|| game->height - 1 > INT16_MAX / TILE_SIZE)
		return ("Map is too large for an X11 window.");
	game->mlx = mlx_init();
	if (game->mlx == NULL)
		return ("Could not initialize MiniLibX. Check the X11 display.");
	game->window = mlx_new_window(game->mlx, game->width * TILE_SIZE,
			game->height * TILE_SIZE, "so_long");
	if (game->window == NULL)
		return ("Could not create the game window.");
	error = load_images(game);
	if (error != NULL)
		return (error);
	mlx_hook(game->window, KEY_PRESS_EVENT, KEY_PRESS_MASK,
		handle_key, game);
	mlx_hook(game->window, WINDOW_CLOSE_EVENT, 0, stop_loop, game);
	mlx_expose_hook(game->window, draw_map, game);
	draw_map(game);
	mlx_loop(game->mlx);
	return (NULL);
}
