#include "mlx_game.h"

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

    square_x = player_pos_x / 80;
    square_y = player_pos_y / 80;

    x_direction = cos(convert_to_radian(ray_angle));
    y_direction = sin(convert_to_radian(ray_angle));

    if (y_direction > 0)
        next_line_distance_y = 80 - (player_pos_y % 80);
    else
        next_line_distance_y = player_pos_y % 80;

    if (x_direction > 0)
        next_line_distance_x = 80 - (player_pos_x % 80);
    else
        next_line_distance_x = player_pos_x % 80;

    ray_x_dist = next_line_distance_x / fabs(x_direction);
    ray_y_dist = next_line_distance_y / fabs(y_direction);

    delta_dist_x = 80 / fabs(x_direction);
    delta_dist_y = 80 / fabs(y_direction);

    fill_grid_square(mlx, player_pos_x / 80, player_pos_y / 80);

    i = 0;
    while (i < 9
        && square_x * 80 <= 720 && square_x * 80 >= 0
        && square_y * 80 <= 720 && square_y * 80 >= 0)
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
        fill_grid_square(mlx, square_x, square_y);
        i++;

        /*
        if (map[square_y][square_x] == '1')
        {
            break;
        }
        */
    }

    return (distance);
}


/*
Now I have the distance from the player to the walls. Although my dda is not perect because
it doesnt reference the map grid I can sort that out later as that is not difficult I just
need to make the structs and make everything organised. But for now I want to focus on 
drawing walls or creating walls based on a distance_to_wall variable and some other variables
that I probably need to draw all the walls. 
*/


void    draw_wall_line(mlx_t *mlx, float distance, int screen_x)
{
    int i;
    int line_height; 
    int start;
    int end;

    mlx_image_t *wall_line;

    wall_line = mlx_new_image(mlx, 1200, 1200);

    line_height = (1200 * 10) / distance;
    start = (1200 / 2) - (line_height / 2);
    end = (1200 / 2) + (line_height / 2);

    // 3. Keep drawing within screen boundaries
    if (start < 0)
        start = 0;

    if (end >= 1200)
        end = 1200 - 1;


    i = start;
    while (i < end)
    {
        mlx_put_pixel(wall_line, screen_x, i, 0x03B1FCFF);
        i++;
    }

    mlx_image_to_window(mlx, wall_line, 0, 0);
}

/*
:::::::::::::    WHEN I COME BACK    :::::::::::::::::::

I will go training now but when I come back I will: 

    - Set this up so it can be a propper project
    - Build the structs 
    - Oranise the project files 
    - Organise the make file and directory structure 
    - Parse in the map
    - Then finally we have walls in the 2d array for the rays
        in the feild of view to bounce of. 

    - Make the grid map (birds eye map) smaller and put it in
    the top left or right corner. 


*/


int main(void)
{
    mlx_t       *mlx;
    mlx_image_t *circle_image;
    mlx_image_t *grid_image;

    int         i;
    int         feild_of_view;

    float       distance;

    // Create MLX Instance
    mlx = mlx_init(1200, 1200, "MLX Window", true);

    // Create Images
    circle_image = mlx_new_image(mlx, 1200, 1200);
	grid_image = mlx_new_image(mlx, 1200, 1200);

    // Draw in images
    draw_grid(grid_image, 0xFC3503FF);
    draw_filled_circle(circle_image, 120, 680, 14);
    
    i = 0;
    feild_of_view = 100;
    while (i < feild_of_view)
    {
        distance = dda_algorithum(120, 680, 10 + i, mlx);
        draw_wall_line(mlx, distance, i);
        i++;
    }

   // draw_ray(mlx, 120, 680, -190);

    // Put images to the window
    //mlx_image_to_window(mlx, circle_image, 0, 0);
    //mlx_image_to_window(mlx, grid_image, 0, 0);
   
    //write_text(mlx);

    // Loop & Terminate
    mlx_loop(mlx);
    mlx_terminate(mlx);

    return (1);
}