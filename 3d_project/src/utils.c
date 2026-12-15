#include "cube3d.h"

float   convert_to_radian(float angle)
{
    return (angle * (PI / 180.0f));
}

void    print_map(t_game *game)
{
    int     i;

    printf("MAP\n");

    i = 0;
    while (i < game->data->map_height)
    {
        printf("%s\n", game->data->map[i]);
        i++;
    }
}

void	print_player_information(t_game *game)
{
	printf("%0.2f\n", game->player->player_dir_x);
	printf("%0.2f\n", game->player->player_dir_y);
	printf("%d\n", game->player->player_pos_x);
	printf("%d\n", game->player->player_pos_y);
}

void    empty_gnl(int fd)
{
    char    *line;

    line = get_next_line(fd);
    while (line)
    {
        free(line);
        line = get_next_line(fd);
    }
}