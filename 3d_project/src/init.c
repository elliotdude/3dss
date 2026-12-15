#include "cube3d.h"

void    init_memory_space(t_game **game)
{
     *game = malloc(sizeof(t_game));
    if (!*game)
        return ;

    (*game)->data = malloc(sizeof(t_data));
    if (!(*game)->data)
        return ;

    (*game)->player = malloc(sizeof(t_player));
    if (!(*game)->player)
        return ;
}

void    init_default_values(t_game **game)
{
    (*game)->player->player_angle = PLAYER_ANGLE;
    (*game)->player->player_dir_x = cos(convert_to_radian((*game)->player->player_angle));
    (*game)->player->player_dir_y = sin(convert_to_radian((*game)->player->player_angle));
}

void    init(t_game **game)
{
    init_memory_space(game);

    if (!*game || !(*game)->data || !(*game)->player)
        return ;

    init_default_values(game);

    (*game)->mlx = mlx_init(WINDOW_WIDTH, WINDOW_HEIGHT, "MLX GAME", true);

    if (!(*game)->mlx)
    {
        printf("MLX ERROR: %s\n", mlx_strerror(mlx_errno));
        return ;
    }

    (*game)->data->wall = mlx_new_image((*game)->mlx, WINDOW_WIDTH, WINDOW_HEIGHT); 
    mlx_image_to_window((*game)->mlx, (*game)->data->wall, 0, 0);

    (*game)->data->grid_square = mlx_new_image((*game)->mlx, GRID_SQUARE_SIZE, GRID_SQUARE_SIZE);
    (*game)->data->ray = mlx_new_image((*game)->mlx, GRID_HEIGHT, GRID_WIDTH);
}