#include "mlx_game.h"

void    draw_grid(mlx_image_t *grid_image, int colour)
{
    int     i;
    int     j;

    i = 0;
    j = 0;
    while (i < 801)
    {
        j = 0;
        while (j < 801)
        {
            if (i % 80 == 0 || j % 80 == 0)
            {
                mlx_put_pixel(grid_image, i, j, colour);
            }
            j++;
        }
        i++;
    }
}

void    draw_in_image(mlx_image_t *img, int colour)
{
    int i;
    int j;

    i = 0;
    j = 0;
    while (i < 100)
    {
        j = 0;
        while (j < 100)
        {
            mlx_put_pixel(img, i, j, colour);
            j++;
        }
        i++;
    }
}

void draw_filled_circle(mlx_image_t *img, int cx, int cy, int radius)
{
    int y;
    int x;
    int width;

    y = -radius;
    while (y <= radius)
    {
        width = sqrt(radius * radius - y * y);
        x = -width;
        while (x <= width)
        {
            mlx_put_pixel(img, cx + x, cy + y, 0x22CF00FF);
            x++;
        }
        y++;
    }
}

float   convert_to_radian(int angle)
{
    float   result;

    result = angle * (PI/180);

    return (result);
}

size_t	digitcount(int num)
{
	size_t	length;
	long	nb;

	nb = num;
	length = 0;
	if (nb <= 0)
		length++;
	if (nb < 0)
		nb = -nb;
	while (nb > 0)
	{
		nb = nb / 10;
		length++;
	}
	return (length);
}

char	*ft_itoa(int n)
{
	char	*chain;
	int		length;
	long	number;

	number = n;
	length = digitcount(number);
	chain = (char *)malloc(sizeof(char) * (length + 1));
	if (!chain)
		return (NULL);
	chain[length] = '\0';
	if (number < 0)
	{
		chain[0] = '-';
		number = -number;
	}
	else if (number == 0)
		chain[0] = '0';
	while (number > 0)
	{
		chain[length - 1] = (number % 10) + '0';
		length --;
		number = number / 10;
	}
	return (chain);
}

void    write_text(mlx_t *mlx)
{
    int          i;
	
    i = 0;
    while (i < 10)
    {
        mlx_put_string(mlx, ft_itoa((i * 80)), 0, (i * 80));
        i++;
    }
    i = 0;
    while (i < 10)
    {
        mlx_put_string(mlx, ft_itoa((i * 80)), (i * 80), 0);
        i++;
    }
}

void    draw_ray(mlx_t *mlx, float x_origin, float y_origin, int angle)
{
    int             i;
    float           x_dir;
    float           y_dir;
    mlx_image_t    *ray_image;

    x_dir = cos(convert_to_radian(angle));
    y_dir = sin(convert_to_radian(angle));

    // Create new image
    ray_image = mlx_new_image(mlx, 1200, 1200);

    // Draw the ray line
    i = 0;
    while (i < 500)
    {
        mlx_put_pixel(ray_image, (x_dir * i) + x_origin , (y_dir * i) + y_origin, 0x22CF00FF);
        i++;
    }

    // Put image to window
    mlx_image_to_window(mlx, ray_image, 0, 0);
}

void    fill_grid_square(mlx_t *mlx, int x, int y)
{
    mlx_image_t *grid_square_image;

    grid_square_image = mlx_new_image(mlx, 1200, 1200);

    int i;
    int j;
    int x_start;
    int y_start;

    i = 0;
    x_start = x * 80;
    y_start = y * 80;
    while (i < 80)
    {
        j = 0;
        while (j < 80)
        {
            mlx_put_pixel(grid_square_image, i + x_start, j + y_start, 0x5C0600FF);
            j++;
        }
        i++;
    }
    mlx_image_to_window(mlx, grid_square_image, 0, 0);
}