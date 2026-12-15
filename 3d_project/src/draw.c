#include "cube3d.h"

void	draw_grid(t_game *game)
{
	int	i;
	int	j;

    game->data->grid = mlx_new_image(game->mlx, game->data->map_width * GRID_SQUARE_WIDTH + 1, game->data->map_height * GRID_SQUARE_HEIGHT + 1);

	i = 0;
	while (i < (game->data->map_height * GRID_SQUARE_HEIGHT) + 1)
	{
		j = 0;
		while (j < game->data->map_width * (GRID_SQUARE_WIDTH) + 1)
		{
			if (i % GRID_SQUARE_HEIGHT == 0 || j % GRID_SQUARE_WIDTH == 0)
				mlx_put_pixel(game->data->grid, j, i, 0xFC3503FF);
			j++;
		}
		i++;
	}
	mlx_image_to_window(game->mlx, game->data->grid, 0, 0);
}

void    fill_grid_square(t_game *game, int x, int y)
{
	int			i;
	int			j;
    mlx_image_t *grid_square_image;

	grid_square_image = mlx_new_image(game->mlx, GRID_SQUARE_WIDTH, GRID_SQUARE_HEIGHT);

	if (grid_square_image == NULL)
		return ;
	
	i = 0;
	while (i < GRID_SQUARE_HEIGHT - 2)
	{
		j = 0;
		while (j < GRID_SQUARE_WIDTH - 2)
		{
			mlx_put_pixel(grid_square_image, j, i, 0x5C0600FF);
			j++;
		}
		i++;
	}
	mlx_image_to_window(game->mlx, grid_square_image, y * GRID_SQUARE_WIDTH, x * GRID_SQUARE_HEIGHT);
}

void	draw_square(t_game *game)
{
	int		i;
	int		j;

	game->player->player = mlx_new_image(game->mlx, PLAYER_SIZE, PLAYER_SIZE);

	i = 0;
	while (i < PLAYER_SIZE)
	{
		j = 0;
		while (j < PLAYER_SIZE)
		{
			mlx_put_pixel(game->player->player, j, i, 0x26B537FF);
			j++;
		}
		i++;
	}
}

void	draw_2d_map(t_game *game)
{
	int		i;
	int		j;
	
	i = 0;
	while (i < game->data->map_height)
	{
		j = 0;
		while (j < game->data->map_width)
		{
			if (game->data->map[i][j] == '1')
				fill_grid_square(game, i, j);
			j++;
		}
		i++;
	}
}

void	draw_player(t_game *game)
{
	get_player_information(game);

	draw_square(game);

	mlx_image_to_window(game->mlx,
						game->player->player,
						game->player->player_pos_x - PLAYER_SIZE / 2,
						game->player->player_pos_y - PLAYER_SIZE / 2);
}

void	draw(t_game *game)
{
	//draw_grid(game);

	//draw_2d_map(game);

	draw_player(game);

}