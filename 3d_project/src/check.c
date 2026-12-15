#include "cube3d.h"


/*
The map must be closed/surrounded by walls, if not the program must return
an error.
NEED TO IMRPOVE THIS
*/
int     validate_cub_file(int fd)
{
    if (fd < 0)
        return (1);
    else
        return (0);
}

/*NEED TO IMPROVE THIS FURTHER*/
void	check_args(int argc, char **argv)
{
	int		fd;

	if (argc != 2)
	{
		printf("map file needed\n");
		exit(1);
	}

	if ((fd = open(argv[1], O_RDONLY)) == -1)
    {
        printf("Map file path Incorrect. Provide the correct path\n");
		close(fd);
        exit (1);
    }
	
	if (validate_cub_file(fd) == 1)
    {
        printf(".cub file incorrect. Check the file. Make sure it follows the rules.\n");
		close(fd);
        exit (1);
    }
    //else
    //    printf("FILE VALIDATED.\nEXTRACTING DATA.\n");

    close(fd);
}