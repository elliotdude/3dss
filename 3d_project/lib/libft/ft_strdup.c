#include "libft.h"

char	*ft_strdup(char *str)
{
	int		i;
	char	*buff;

	i = 0;
	if (str == NULL)
	{
		buff = malloc(1);
		buff[0] = '\0';
		return (buff);
	}
	buff = malloc(ft_strlen(str) + 1);
	if (buff == NULL)
		return (NULL);
	while (str[i])
	{
		buff[i] = str[i];
		i++;
	}
	buff[i] = '\0';
	return (buff);
}