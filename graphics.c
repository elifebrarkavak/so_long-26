/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphics.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elikavak <elikavak@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:29:23 by elikavak          #+#    #+#             */
/*   Updated: 2026/11/28 01:14:06 by elikavak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "mlx.h"

static void	*load_texture(void *mlx, char *path)
{
	int	width;
	int	height;

	return (mlx_xpm_file_to_image(mlx, path, &width, &height));
}

const char	*load_images(t_game *game)
{
	game->floor_image = load_texture(game->mlx, "textures/floor.xpm");
	if (game->floor_image == NULL)
		return ("Could not load textures/floor.xpm.");
	game->wall_image = load_texture(game->mlx, "textures/wall.xpm");
	if (game->wall_image == NULL)
		return ("Could not load textures/wall.xpm.");
	game->player_image = load_texture(game->mlx, "textures/ani.xpm");
	if (game->player_image == NULL)
		return ("Could not load textures/ani.xpm.");
	game->collectible_image = load_texture(game->mlx, "textures/coin.xpm");
	if (game->collectible_image == NULL)
		return ("Could not load textures/coin.xpm.");
	game->exit_image = load_texture(game->mlx, "textures/exit.xpm");
	if (game->exit_image == NULL)
		return ("Could not load textures/exit.xpm.");
	return (NULL);
}

static void	*tile_image(const t_game *game, char tile)
{
	if (tile == '1')
		return (game->wall_image);
	if (tile == 'P')
		return (game->player_image);
	if (tile == 'C')
		return (game->collectible_image);
	if (tile == 'E')
		return (game->exit_image);
	return (game->floor_image);
}

int	draw_map(void *param)
{
	t_game	*game;
	int		x;
	int		y;

	game = param;
	y = 0;
	while (y < game->height)
	{
		x = 0;
		while (x < game->width)
		{
			mlx_put_image_to_window(game->mlx, game->window,
				tile_image(game, game->map[y][x]),
				x * TILE_SIZE, y * TILE_SIZE);
			x++;
		}
		y++;
	}
	return (0);
}
