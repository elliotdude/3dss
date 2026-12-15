#ifndef MLX_GAME_H
#define MLX_GAME_H

/* INCLUDED LIBRARIES */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <math.h>
#include "MLX42/MLX42.h"

/* DEFENITIONS */

#define PI 3.1415926535

/* STRUCTURES */

typedef struct s_game
{


}
t_game;


/* FUNCTIONS */

void            draw_grid(mlx_image_t *grid_image, int colour);
void            draw_in_image(mlx_image_t *img, int colour);
void            draw_filled_circle(mlx_image_t *img, int cx, int cy, int radius);
float           convert_to_radian(int angle);
char            *ft_itoa(int n);
size_t          digitcount(int num);
void            write_text(mlx_t *mlx);
void            draw_ray(mlx_t *mlx, float x_origin, float y_origin, int angle);
void            fill_grid_square(mlx_t *mlx, int x, int y);


#endif // MLX_GAME_H
