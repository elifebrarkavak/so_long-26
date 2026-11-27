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
	game->wall_image = load_texture(game->mlx, "textures/wall.xpm");
	game->player_image = load_texture(game->mlx, "textures/ani.xpm");
	game->collectible_image = load_texture(game->mlx, "textures/coin.xpm");
	game->exit_image = load_texture(game->mlx, "textures/exit.xpm");
	return (NULL);
}
