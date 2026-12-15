#include "cube3d.h"

float   dda_algorithum(t_game *game, float ray_angle)
{
    float   distance;
    float   next_line_distance_x;
    float   next_line_distance_y;
    float   x_direction;
    float   y_direction;
    float   ray_x_dist;
    float   ray_y_dist;
    float   delta_dist_x;
    float   delta_dist_y;
    int     square_x;
    int     square_y;
    int     player_pos_x;
    int     player_pos_y;

    player_pos_x = game->player->player_pos_x;
    player_pos_y = game->player->player_pos_y;

    square_x = player_pos_x / GRID_SQUARE_WIDTH;
    square_y = player_pos_y / GRID_SQUARE_HEIGHT;

    x_direction = cos(convert_to_radian(ray_angle));
    y_direction = sin(convert_to_radian(ray_angle));

    if (x_direction > 0)
        next_line_distance_x = GRID_SQUARE_WIDTH - (player_pos_x % GRID_SQUARE_WIDTH);
    else
        next_line_distance_x = player_pos_x % GRID_SQUARE_WIDTH;

    if (y_direction > 0)
        next_line_distance_y = GRID_SQUARE_HEIGHT - (player_pos_y % GRID_SQUARE_HEIGHT);
    else
        next_line_distance_y = player_pos_y % GRID_SQUARE_HEIGHT;

    ray_x_dist = INFINITY;
    ray_y_dist = INFINITY;
    delta_dist_x = INFINITY;
    delta_dist_y = INFINITY;

    if (fabs(x_direction) > 0.000001)
    {
        ray_x_dist = next_line_distance_x / fabs(x_direction);
        delta_dist_x = GRID_SQUARE_WIDTH / fabs(x_direction);
    }

    if (fabs(y_direction) > 0.000001)
    {
        ray_y_dist = next_line_distance_y / fabs(y_direction);
        delta_dist_y = GRID_SQUARE_HEIGHT / fabs(y_direction);
    }

    while (1)
    {
        if (ray_x_dist < ray_y_dist)
        {
            distance = ray_x_dist;
            ray_x_dist += delta_dist_x;

            if (x_direction > 0)
                square_x++;
            else
                square_x--;
        }
        else
        {
            distance = ray_y_dist;
            ray_y_dist += delta_dist_y;

            if (y_direction > 0)
                square_y++;
            else
                square_y--;
        }

        if (square_x < 0 || square_y < 0
            || square_x >= game->data->map_width
            || square_y >= game->data->map_height)
            return (-1);

        if (square_x >= (int)ft_strlen(game->data->map[square_y]))
            return (-1);

        if (game->data->map[square_y][square_x] == '1')
            return (distance);
    }
}

void    draw_wall_line(mlx_image_t *image, float distance, int screen_x)
{
    int     i;
    int     line_height;
    int     start;
    int     end;
    float   projection_distance;
    float   projected_height;

    if (!image || screen_x < 0 || screen_x >= (int)image->width)
        return ;

    if (distance < 1.0f)
        distance = 1.0f;

    projection_distance = (image->width / 2.0f)
        / tan(convert_to_radian(PLAYER_FEILD_OF_VIEW / 2.0f));

    projected_height = (GRID_SQUARE_HEIGHT * projection_distance)
        / distance;

    if (projected_height > image->height)
        projected_height = image->height;

    line_height = (int)projected_height;

    start = (image->height - line_height) / 2;
    end = start + line_height;

    i = start;
    while (i < end)
    {
        mlx_put_pixel(image, screen_x, i, 0x03B1FCFF);
        i++;
    }
}