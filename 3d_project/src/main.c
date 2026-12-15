#include "cube3d.h"

/*
WHEN I COME BACK 

    I think:
	Something about the player position is wrong
	Something about the big map is wrong too

	- MAKE SURE THE MAP IS DRAWN CORRECTLY
	- COLLECT THE PLAYER DATA FROM THE GRID MAP
	- START DRAWING THE 3D VIEW 
	- Start moving the player
*/

int	main(int argc, char **argv)
{
	t_game	*game;

	check_args(argc, argv);
	
	init(&game);

	parse_data(argv[1], game);

	draw(game);
    
	loops(game);

    mlx_loop(game->mlx);
    mlx_terminate(game->mlx);

    return (0);
}
