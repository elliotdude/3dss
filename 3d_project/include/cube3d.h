#ifndef CUB3D_H
#define CUB3D_H

/*::::::::::::  FUNCTIONS   ::::::::::::*/
#include "MLX42/MLX42.h"
#include "libft.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <fcntl.h>
#include <math.h>
#include <stdbool.h>

/*::::::::::::  DEFINE  ::::::::::::*/
#define PI 3.14159265358979323846
#define BUFFER_SIZE 10
#define WINDOW_WIDTH 1800
#define WINDOW_HEIGHT 1200
#define GRID_WIDTH 500
#define GRID_HEIGHT 500
#define GRID_SQUARE_SIZE 50
#define GRID_SQUARE_HEIGHT 50
#define GRID_SQUARE_WIDTH 40
#define RAY_LENGTH 50
#define PLAYER_SIZE 10
#define PLAYER_ANGLE 270
#define PLAYER_FEILD_OF_VIEW 60
#define SPEED 5

/*::::::::::::::  STRUCTS   ::::::::::::::*/

typedef struct s_data t_data;
typedef struct s_player t_player;

typedef struct s_game
{
    t_data      *data;
    t_player    *player;
    mlx_t       *mlx;
}
t_game;

typedef struct s_data
{
    mlx_image_t *grid;
    mlx_image_t *grid_square;
    mlx_image_t *ray;
    mlx_image_t *wall;

    char        *path_to_map;
    char        **map;
    char        *floor_colour;
    char        *ceiling_colour;
    char        *north_texture;
    char        *south_texture;
    char        *east_texture;
    char        *west_texture;

    int         map_height;
    int         map_width;
}
t_data;

typedef struct s_player
{
    mlx_image_t *player;

    int         player_pos_x;
    int         player_pos_y;
    int         player_angle;
    float       player_dir_x;
    float       player_dir_y;
    float       distance_to_wall;
}
t_player;

/*::::::::::::::  FUNCTIONS   ::::::::::::::*/

void	check_args(int argc, char **argv);
void    init(t_game **game);
void    init_memory_space(t_game **game);
void    init_default_values(t_game **game);
void    parse_data(char *path, t_game *game);
float   convert_to_radian(float angle);

// Extract
char	*get_next_line(int fd);
char	*read_file(int fd, char *storage);
char	*extract_line(char *storage);
char	*update_storage(char *storage);
void	custom_print(char *str);

// Parse
void    extract_textures(char *path, t_game *game);
void    extract_floor_and_ceiling(char *path, t_game *game);
void    print_map(t_game *game);
void	get_player_information(t_game *game);

// Draw
void	draw_grid(t_game *game);
void    fill_grid_square(t_game *game, int x, int y);
void	draw_square(t_game *game);
void	draw_2d_map(t_game *game);
void	draw_3d_map(void *param);
void	draw_player(t_game *game);
void	draw(t_game *game);
void    draw_background(mlx_image_t *image);

// Utils
void    empty_gnl(int fd);
void	print_player_information(t_game *game);

// Algorithm
float   dda_algorithum(t_game *game, float ray_angle);
void    draw_wall_line(mlx_image_t *image, float distance, int screen_x);

// Move
void	move_player(void *param);
void	loops(t_game *game);

#endif //CUB3D_H