#include "libft.h"

char	*ft_strjoin(char *s1, char *s2)
{
	int		i;
	int		j;
	char	*buff;

	i = 0;
	j = 0;
	buff = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (buff == NULL)
		return (NULL);

	while (s1[i])
	{
		buff[i] = s1[i];
		i++;
	}
	while (s2[j])
	{
		buff[i] = s2[j];
		i++;
		j++;
	}
	buff[i] = '\0';
	return (buff);
}