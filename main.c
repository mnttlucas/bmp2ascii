#include <stdio.h>
#include "image.h"

int main(int argc, char **argv)
{
	image *img = NULL;
	load_image(argv[1], &img);
	luminance_to_ascii(img);
	free_image(img);
	return(0);
}