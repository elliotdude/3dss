#include "cube3d.h"

void    extract_textures(char *path, t_game *game)
{
    int         fd;
    int         count;
    char        *line;

    fd = open(path, O_RDONLY);

    count = 0;
    while (count < 4)
    {
        line = get_next_line(fd);
        if (line == NULL)
            break ; 
        if (ft_strncmp(line, "NO", 2) == 0)
        {
            game->data->north_texture = ft_substr(line, 3, ft_strlen(line));
            game->data->north_texture = ft_strtrim(game->data->north_texture, "\n");
            count++; 
        }
        else if (ft_strncmp(line, "SO", 2) == 0)
        {
            game->data->south_texture = ft_substr(line, 3, ft_strlen(line));
            game->data->south_texture = ft_strtrim(game->data->south_texture, "\n");
            count++; 
        }
        else if (ft_strncmp(line, "WE", 2) == 0)
        {
            game->data->west_texture = ft_substr(line, 3, ft_strlen(line)); 
            game->data->west_texture = ft_strtrim(game->data->west_texture, "\n");
            count++; 
        }
        else if (ft_strncmp(line, "EA", 2) == 0)
        {
            game->data->east_texture = ft_substr(line, 3, ft_strlen(line)); 
            game->data->east_texture = ft_strtrim(game->data->east_texture, "\n");
            count++; 
        }
        free(line);
    }
    empty_gnl(fd);
    close(fd);
}

void    extract_floor_and_ceiling(char *path, t_game *game)
{
    int    fd;
    int    count;
    char   *line;

    fd = open(path, O_RDONLY);

    count = 0;
    while (count < 2)
    {
        line = get_next_line(fd);
        if (line == NULL)
            break ;
        if (ft_strncmp(line, "F ", 2) == 0)
        {
            game->data->floor_colour = line;
            game->data->floor_colour = ft_strtrim(game->data->floor_colour, "\n");
            count++; 
        }
        else if (ft_strncmp(line, "C ", 2) == 0)
        {
            game->data->ceiling_colour = line;
            game->data->ceiling_colour = ft_strtrim(game->data->ceiling_colour, "\n");
            count++;
        }
    }
    free(line);
    empty_gnl(fd);
    close(fd);
}

int detect_wall(char *str)
{
    int i;

    if (!str || str[0] == '\0' || str[0] == '\n')
        return (0);

    i = 0;
    while (str[i])
    {
        if (str[i] != '1' && str[i] != '\n' && str[i] != '\t' && str[i] != ' ')
            return (0);
        i++;
    }
    return (1);
}

void    collect_map_data(char *path, t_game *game)
{
    int     fd;
    char    *line;
    int     map_width;
    int     map_height;

    fd = open(path, O_RDONLY);
    line = get_next_line(fd);
    
    while (line && detect_wall(line) == 0)
    {
        free(line);
        line = get_next_line(fd);        
    }
    if (line == NULL)
    {
        close(fd);
        exit(1);
    }

    map_width = 0;
    while (line != NULL)
    {
        if (ft_strlen(line) > map_width)
            map_width = ft_strlen(line);
        
        free(line);
        line = get_next_line(fd);
    }
    close(fd);
    free(line);
    fd = open(path, O_RDONLY);
    line = get_next_line(fd);
    while (detect_wall(line) == 0)
        line = get_next_line(fd);
    
    map_height = 0;
    while (line != NULL)
    {
        line = get_next_line(fd);
        map_height++;
    }
    free(line);
    empty_gnl(fd);
    close(fd);

    game->data->map_height = map_height;
    game->data->map_width = map_width - 1;
}

void    build_map(t_game *game)
{
    int     i;

    game->data->map = malloc(sizeof(char *) * game->data->map_height);

    i = 0;
    while (i < game->data->map_height)
    {
        game->data->map[i] = malloc(sizeof(char) * game->data->map_width);
        i++;
    }
}

void    extract_map_data(char *path, t_game *game)
{
    int     i;
    int     fd;
    char    *line;

    fd = open(path, O_RDONLY);
    line = get_next_line(fd);
    while (detect_wall(line) == 0)
        line = get_next_line(fd);
 
    i = 0;
    while (i < game->data->map_height)
    {
        game->data->map[i] = ft_strdup(line);
        if (i + 1 == game->data->map_height)
            game->data->map[i][ft_strlen(line)] = '\0';
        else
            game->data->map[i][ft_strlen(line) - 1] = '\0';
        free(line);
        line = get_next_line(fd);
        i++;
    }
    free(line);
    empty_gnl(fd);
    close(fd);
}

void    extract_map(char *path, t_game *game)
{
    collect_map_data(path, game);

    build_map(game);

    extract_map_data(path, game);
}

void    parse_data(char *path, t_game *game)
{
    extract_textures(path, game);

    extract_floor_and_ceiling(path, game);

    extract_map(path, game);

    //print_map(game);
   
    return ;
}
