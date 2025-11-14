#ifndef	__IMAGE_H__
#define	__IMAGE_H__

#define	SIZE_MAX 1000000
#define	SCALE_SIZE 91

typedef struct
{
	int	height, width;
	char	*data;
} image;

void				load_image(char *filepath, image **img);
unsigned char	rgb_to_luminance(unsigned char r, unsigned char g, unsigned char b);
void				luminance_to_ascii(image *img);
void				free_image(image *img);

#endif	/* __IMAGE_H__ */