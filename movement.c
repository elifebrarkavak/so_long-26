/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elikavak <elikavak@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:32:39 by elikavak          #+#    #+#             */
/*   Updated: 2026/11/28 00:37:01 by elikavak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <unistd.h>

#define KEY_ESCAPE 65307
#define KEY_UP 65362
#define KEY_DOWN 65364
#define KEY_LEFT 65361
#define KEY_RIGHT 65363
#define KEY_W 119
#define KEY_A 97
#define KEY_S 115
#define KEY_D 100

static void	put_number(size_t number)
{
	char	digit;

	if (number > 9)
		put_number(number / 10);
	digit = '0' + number % 10;
	write(STDOUT_FILENO, &digit, 1);
}

static void	print_move(const t_game *game)
{
	write(STDOUT_FILENO, "Move: ", 6);
	put_number(game->moves);
	write(STDOUT_FILENO, " Coin: ", 7);
	put_number(game->collectibles);
	write(STDOUT_FILENO, "\n", 1);
}

static void	try_move(t_game *game, int dx, int dy)
{
	int		x;
	int		y;
	char	tile;

	x = game->player_x + dx;
	y = game->player_y + dy;
	tile = game->map[y][x];
	if (tile == '1' || (tile == 'E' && game->collectibles != 0))
		return ;
	if (tile == 'C')
		game->collectibles--;
	game->map[game->player_y][game->player_x] = '0';
	game->map[y][x] = 'P';
	game->player_x = x;
	game->player_y = y;
	game->moves++;
	print_move(game);
	if (tile == 'E')
		stop_loop(game);
	else
		draw_map(game);
}

int	handle_key(unsigned long key, void *param)
{
	t_game	*game;

	game = param;
	if (key == KEY_ESCAPE)
		return (stop_loop(game));
	if (key == KEY_W || key == KEY_UP)
		try_move(game, 0, -1);
	else if (key == KEY_S || key == KEY_DOWN)
		try_move(game, 0, 1);
	else if (key == KEY_A || key == KEY_LEFT)
		try_move(game, -1, 0);
	else if (key == KEY_D || key == KEY_RIGHT)
		try_move(game, 1, 0);
	return (0);
}
