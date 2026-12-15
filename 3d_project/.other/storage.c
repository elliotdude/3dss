/*
WHEN I COME BACK 

Keep building the structure of everything  out  and  keeping  it  organised  and
logical. I need to parse the data from  the  file,  take  each  of  the  peices,
oragnise it and store it in the structs. Then I can start drawing everything and
use the new drawing functions I have along with a map  and  walls.  This  should
give me a good result.

Then I can add some loops so I can move the feild of view and the player around.
This should look really cool  and  bring  me  really  close  to  finishing  this
project.


float   dda_algorithum(int player_pos_x, int player_pos_y, int ray_angle, mlx_t *mlx)
{
    int     i;

    float   distance;

    int     next_line_distance_x;
    int     next_line_distance_y;

    float   x_direction;
    float   y_direction;

    float   ray_x_dist;
    float   ray_y_dist;

    float   delta_dist_x;
    float   delta_dist_y;

    int     square_x;
    int     square_y;

    distance = 0;

    square_x = player_pos_x / GRID_SQUARE_WIDTH;
    square_y = player_pos_y / GRID_SQUARE_HEIGHT;

    x_direction = cos(convert_to_radian(ray_angle));
    y_direction = sin(convert_to_radian(ray_angle));

    if (y_direction > 0)
        next_line_distance_y = GRID_SQUARE_HEIGHT - (player_pos_y % GRID_SQUARE_HEIGHT);
    else
        next_line_distance_y = player_pos_y % GRID_SQUARE_HEIGHT;

    if (x_direction > 0)
        next_line_distance_x = GRID_SQUARE_WIDTH - (player_pos_x % GRID_SQUARE_WIDTH);
    else
        next_line_distance_x = player_pos_x % GRID_SQUARE_WIDTH;

    ray_x_dist = next_line_distance_x / fabs(x_direction);
    ray_y_dist = next_line_distance_y / fabs(y_direction);

    delta_dist_x = GRID_SQUARE_WIDTH / fabs(x_direction);
    delta_dist_y = GRID_SQUARE_HEIGHT / fabs(y_direction);

    i = 0;
    while (i < 9
        && square_x * GRID_SQUARE_WIDTH <= 720 && square_x * GRID_SQUARE_WIDTH >= 0
        && square_y * GRID_SQUARE_HEIGHT <= 720 && square_y * GRID_SQUARE_HEIGHT >= 0)
    {
        if (ray_x_dist < ray_y_dist)
        {
            distance = ray_x_dist;
            ray_x_dist = ray_x_dist + delta_dist_x;
            
            if (x_direction > 0)
                square_x++;
            else
                square_x--;
        }
        else
        {
            distance = ray_y_dist;
            ray_y_dist = ray_y_dist + delta_dist_y;
            
            if (y_direction > 0)
                square_y++;
            else
                square_y--;
        }
        i++;
        /*
        if (map[square_y][square_x] == '1')
        {
            break;
        }
    }
    return (distance);
}


void    draw_wall_line(mlx_image_t *image, float distance, int screen_x)
{
    int i;
    int line_height; 
    int start;
    int end;

    line_height = (1200 * 10) / distance;
    start = (1200 / 2) - (line_height / 2);
    end = (1200 / 2) + (line_height / 2);

    if (start < 0)
        start = 0;

    if (end >= 1200)
        end = 1200 - 1;

    i = start;
    while (i < end)
    {
        mlx_put_pixel(image, screen_x, i, 0x03B1FCFF);
        i++;
    }
}

*/