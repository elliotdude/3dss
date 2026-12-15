#include "cube3d.h"

void	loops(t_game *game)
{
	mlx_loop_hook(game->mlx, &move_player, game);
	mlx_loop_hook(game->mlx, &draw_3d_map, game);
}

/*
At the moment the movement feels incorrect. Because it is only for the 2d map. I
need to change the movement so that it moves correctly for  the  3d  player.  So
when the player is facing a certain direction and he wants to  move  forward  it
sends him in that direction. 

So if x or y is increased or decreased depends on the player angle. If the player
angle is say 90 so he is fasing up then when I press MLX_KEY_W then I must decrease
new_y. However if he is facing -90 degrees and he wants to go forward then I must
increaset new_y.

Thinking, should I make four if these 
    player_facing_up()
    player_facing_down()
    player_facing_left()
    player_facing_right()

Is this the most effecient way to do this?

I need to figure out what angle is facing up, left
and right.

We calculate the veiwing direction like this

dir_x = cos(angle);

I have got a feeling that
    - 0 degrees is facing right
    - 180 is facing left
    - 90 up
    - 270 is down

Maybe we shouldnt just use the angle? Or maybe that is enough 

The think is is that if we are facing right then the angle can be 
beween 

45 and 0 and also 0 and 325 so how can we put that in an if statement?

Look at this in the morning. 


*/
void	move_player(void *param)
{
    int     new_x;
    int     new_y;
    int     new_player_angle;
	t_game	*game;

	game = (t_game *)param;

    new_x = game->player->player_pos_x;
    new_y = game->player->player_pos_y;
    new_player_angle = game->player->player_angle;

    if (new_player_angle < 355 && new_player_angle > 182)
        player_facing_down();

    if (new_player_angle < 180 && new_player_angle > 0)
        player_facing_up();

    
    if (new_player_angle < 180 && new_player_angle > 0)
        player_facing_up();



    

    if (mlx_is_key_down(game->mlx, MLX_KEY_W))
        new_y -= SPEED;
    if (mlx_is_key_down(game->mlx, MLX_KEY_S))
        new_y += SPEED;
    if (mlx_is_key_down(game->mlx, MLX_KEY_A))
        new_x -= SPEED;
    if (mlx_is_key_down(game->mlx, MLX_KEY_D))
        new_x += SPEED;
    if (mlx_is_key_down(game->mlx, MLX_KEY_LEFT))
        new_player_angle -= SPEED;
    if (mlx_is_key_down(game->mlx, MLX_KEY_RIGHT))
        new_player_angle += SPEED;

    game->player->player_pos_x = new_x;
	game->player->player_pos_y = new_y;
	game->player->player->instances[0].x = new_x - PLAYER_SIZE / 2;
	game->player->player->instances[0].y = new_y - PLAYER_SIZE / 2;
    game->player->player_angle = new_player_angle;
}

void    draw_3d_map(void *param)
{
    t_game  *game;
    int     i;
    float   ray_angle;
    float   angle_increment;
    float   distance;

    game = (t_game *)param;

	draw_background(game->data->wall);

    angle_increment = (float)PLAYER_FEILD_OF_VIEW / WINDOW_WIDTH;

    ray_angle = game->player->player_angle - (PLAYER_FEILD_OF_VIEW / 2.0f);

    i = 0;
    while (i < WINDOW_WIDTH)
    {
        distance = dda_algorithum(game, ray_angle);
        distance = distance * cos(convert_to_radian(ray_angle - game->player->player_angle));

        if (distance >= 0)
            draw_wall_line(game->data->wall, distance, i);

        ray_angle += angle_increment;
        i++;
    }
}

void    draw_background(mlx_image_t *image)
{
    int x;
    int y;

    y = 0;
    while (y < (int)image->height)
    {
        x = 0;
        while (x < (int)image->width)
        {
            if (y < (int)image->height / 2)
                mlx_put_pixel(image, x, y, 0xE11E00BB);
            else
                mlx_put_pixel(image, x, y, 0xDC6400BB);
            x++;
        }
        y++;
    }
}