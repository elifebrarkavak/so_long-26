/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elikavak <elikavak@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:06:59 by elikavak          #+#    #+#             */
/*   Updated: 2026/11/28 01:06:13 by elikavak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include <stddef.h>

# define TILE_SIZE 32

typedef struct s_game
{
	char	**map;
	int		width;
	int		height;
	int		player_x;
	int		player_y;
	int		collectibles;
	size_t	moves;
	void	*mlx;
	void	*window;
	void	*wall_image;
	void	*floor_image;
	void	*player_image;
	void	*collectible_image;
	void	*exit_image;
}	t_game;

const char	*read_map(t_game *game, const char *path);
const char	*validate_map(t_game *game);
const char	*validate_path(const t_game *game);
const char	*run_window(t_game *game);
const char	*load_images(t_game *game);
int			draw_map(void *param);
int			handle_key(unsigned long key, void *param);
int			stop_loop(void *param);

#endif
