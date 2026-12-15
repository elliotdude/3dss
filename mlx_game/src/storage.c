/*
#include "mlx_game.h"

int main(void)
{
    int     value;
    int     square_root;
    int     power;
    float   num;
    float   rounded;

    value = 20;
    square_root = sqrt(value);
    power = pow(value, 2);

    printf("Square Root of %d = %d\n", value, square_root);
    printf("%d to the power of 2 = %d\n", value, power);

    num = 23.942;
    rounded = fabs(num);
    rounded = round(rounded);

    printf("%0.2f rounded is %0.2f\n", num, rounded);

    return (1);
}
*/
/*
x and y are coordinates. So they should be the start points for the circle
To draw a cirlce lets think. We need to go out then in.  

I need to use the Midpoint Circle Algorithm. 

*/
/*
void    draw_circle(mlx_image_t *img, float x, float y)
{
    int     i;
    int     j;

    i = 0;
    while (i < 100)
    {
        j = 0;
        while (j < 100)
        {
            mlx_put_pixel(img, x + i, y + j, 0x4287F5FF);
            j++;
        }
        i++;
    }
}
*/

/*

at the moment I have a decent understanding of the dda algorithum 

But theres a few things that im having trouble with

Here is my understanding of the DDA alogrithm so far

We start with a few important values 

Grid Informatoin:

Grid square width   = 33
Grid square height  = 33
Total grid length   = 600
Total grid height   = 600

Player Information:

Player x_position   = 45
Player y_position   = 45
Ray_direction       = 50 degrees | x_direction = cos(0.8727) = 0.6428 | y_direction = sin(0.8727) = 0.7660

So if we put a pixel at the original x and y orging point which is (45, 45) then we add (0.64, 0.76) each time
we loop around then the line will be drawn at the correct angle. 


The start of the grid square is 33 and the end is 66. So we can do:

45 - 33 = 12 
45 - 66 = 21 

33                             66                            99
--------------------------------------------------------------
|           |                 |                              |
|           | 12              |                              |
|   12      |          21     |                              |
| <----> player <------------>|                              |
|           |                 |                              |
|           |                 |                              |
|           |                 |                              |
|           |21               |                              |
|           |                 |                              |
|           |                 |                              |
|           |                 |                              |
--------------------------------------------------------------
66                                                           99

Now lets cacluate the distance of the ray from the x and y line intersect points

dist_x = 21 / x_direction: 0.64 = 32.67   <---- surley the x direction line would always be longer
dist_y = 12 / y_direction: 0.76 = 15:67

Actually wait, yes this could change depending on the angle, we could have a really short distance from the player to the
next x_line but if the ange is not going in that direction then the ray will hit the other line before it hits that one. 

Now, to continue and keep moving along to the next grid square I need to caculate something called the delta_dist_x and
delta_dist_y 

delta_dist_x = grid_square_width / x_direction


NEW SETUP

Ok now I'm going to explain to you everything I know so far with the DDA algorithum and I want you
to correct anything I get wrong or am mis undertanding

In this new setup we have a grid.
Each grid square is 40 by 40 and the total grid lenghts and height is 160

The player position is pos_x 70 and pos_y 50 

The ray angle is 80 degrees which means the ray is going up and right from the players
position 

The next vertical line on the right is 10 away from the player 80 - 70 = 10 and the next horizontal
line above the player is 30 away, 80 - 50 = 30 

The radian value of 80 degrres is 1.396 

and the x_dir is = 0.1736
the y_dir is = 0.984

We can use these values to figure out the distence to the next x axis intersect point and the same for
the y axis intercept point

by dividing the next_line_distance_x by the x_dir and the next_line_distance_y by the y_dir

this gives us the following

x_interesct_distance = 57.60 
y_interesct_distance = 30.48

We can compare these two distances to then determin the square to be filled in 

Next we need to move along, to do this we use the delta_dist_x and the delta_dist_y

To get these two values we just divide the grid_square_size by the x_dir or y_dir

for example

40 / 0.1736 = 231.21
40 / 0.984 = 40.65

Now finally we add the delta dist to the next_line_distance_y or next_line_distance_x depending on
the one that was smallest last

I want you to tell me if this is all correct and I also want you to do a really good visualisation 
of what I have just said with the values that I have said focusing on highlighting the delta
distance. 





*/

/*
void    draw_line(mlx_image_t *line_image, float x_origin, float y_origin, int angle)
{
    int     i;

    float   x_direction;
    float   y_direction;

    x_direction = cos(convert_to_radian(angle));
    y_direction = sin(convert_to_radian(angle));

    i = 0;
    while (i < 400)
    {
        mlx_put_pixel(line_image, x_origin + (i * x_direction), y_origin + (i * y_direction), 0x00AD17FF);
        i++;
    }
}

*/