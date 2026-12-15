#include "cube3d.h"

void	custom_print(char *str)
{
	int 	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
			printf("[\\n]");
		else
			printf("%c", str[i]);
		i++;
	}
	printf("[\\0]");
	printf("\n");
}

char	*update_storage(char *storage)
{
	int		i;
	int		j;
	char	*new_storage;

	i = 0;
	while (storage[i] && storage[i] != '\n')
		i++;
	if (storage[i] == '\0')
		return (NULL);
	if (storage[i] == '\n')
		i++;
	
	new_storage = malloc(ft_strlen(storage) - i + 1);
	if (new_storage == NULL)
		return (NULL);

	j = 0;
	while (storage[i])
	{
		new_storage[j] = storage[i];
		i++;
		j++;
	}	
	new_storage[j] = '\0';
	free(storage);
	return (new_storage);
}

char	*extract_line(char *storage)
{
	int		i;
	int		len;
	char	*line;

	len = 0;
	while (storage[len] && storage[len] != '\n')
		len++;
	if (storage[len] == '\0')
		return (storage);
	if (storage[len] == '\n')
		len++;
	
	line = malloc(len + 1);
	if (line == NULL)
		return (NULL);
	
	i = 0;
	while (i < len)
	{
		line[i] = storage[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

char	*read_file(int fd, char *storage)
{
	char	*tmp;
	char	*buff;
	int		bytes;

	bytes = 1;

	if (storage == NULL)
		storage = ft_strdup("");
	
	buff = malloc(BUFFER_SIZE + 1);
	if (buff == NULL)
		return (NULL);

	while ((ft_strchr(storage, '\n') == 0 && bytes != 0))
	{
		bytes = read(fd, buff, BUFFER_SIZE);
		if (bytes <= 0)
			break ;
		
		buff[bytes] = '\0';
		tmp = storage;
		storage = ft_strjoin(tmp, buff);
		free(tmp);
	}
	if (storage == NULL || storage[0] == '\0')
	{
		free(buff);
		free(storage);
		return (NULL);
	}
	free(buff);
	return (storage);
}

char	*get_next_line(int fd)
{
	static char	*storage;
	char		*line;

	if (fd < 0)
		return (NULL);

	storage = read_file(fd, storage);
	if (storage == NULL)
		return (NULL);
	
	line = extract_line(storage);
	storage = update_storage(storage);
	return (line);
}

void	get_player_information(t_game *game)
{
	int		i;
	int		j;

	i = 0;
	while (i < game->data->map_height)
	{
		j = 0;
		while (j < game->data->map_width)
		{
			if (game->data->map[i][j] == 'N')
			{
				game->player->player_pos_x =
				j * GRID_SQUARE_WIDTH + GRID_SQUARE_WIDTH / 2;
				game->player->player_pos_y =
				i * GRID_SQUARE_HEIGHT + GRID_SQUARE_HEIGHT / 2;
				return ;
			}
			j++;
		}
		i++;
	}
}