#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "image.h"

char ascii_scale[] = " `.-':_,^=;><+!rc*/z?sLTv)J7(|Fi{C}fI31tlu[neoZ5Yxjya]2ESwqkP6h9d4VpOGbUAKXHm8RD#$Bg0MNWQ%&@";

void load_image(char *filepath, image **img)
{
	FILE *fr;
	long compression, effective_row_bytes, image_bytes, image_size, offset, row_bytes, size;
	unsigned char b, *bytes, g, r;
	unsigned long bpp, height, width;

	fr = fopen(filepath, "rb");
	if(!fr)
	{
		printf("[!] load_image() > fopen(): %s\n", strerror(errno));
		exit(EXIT_FAILURE);
	}
	fseek(fr, 0, SEEK_END);
	size = ftell(fr);
	if(size > SIZE_MAX)
	{
		printf("[!] load_image() > file too heavy\n");
		fclose(fr);
		exit(EXIT_FAILURE);
	}
	fseek(fr, 0, SEEK_SET);
	bytes = (unsigned char *) malloc(size * sizeof(unsigned char));
	if(size != fread(bytes, sizeof(unsigned char), size, fr))
	{
		printf("[!] load_image() > reading fail\n");
		free(bytes);
		fclose(fr);
		exit(EXIT_FAILURE);
	}
	fclose(fr);
	if(size < 54 || bytes[0] != 'B' || bytes[1] != 'M')
	{
		printf("[!] load_image() > invalid file\n");
		free(bytes);
		exit(EXIT_FAILURE);
	}
	if(size != (bytes[2] | bytes[3] << 8 | bytes[4] << 16 | bytes[5] << 24))
	{
		printf("[!] load_image() > size mismatch\n");
		free(bytes);
		exit(EXIT_FAILURE);
	}
	offset = bytes[10] | bytes[11] << 8 | bytes[12] << 16 | bytes[13] << 24;
	width = bytes[18] | bytes[19] << 8 | bytes[20] << 16 | bytes[21] << 24;
	height = bytes[22] | bytes[23] << 8 | bytes[24] << 16 | bytes[25] << 24;
	bpp = bytes[28] | bytes[29] << 8;
	compression = bytes[30] | bytes[31] << 8 | bytes[32] << 16 | bytes[33] << 24;
	if(bpp != 24 || compression || width < 1 || height < 1 || width > 64000 || height > 64000)
	{
		printf("[!] load_image() > format not supported\n");
		free(bytes);
		exit(EXIT_FAILURE);
	}
	row_bytes = (width * 3 + 3) / 4 * 4;
	effective_row_bytes = width * 3;
	image_bytes = row_bytes * height;
	if(offset + image_bytes > size)
	{
		printf("[!] load_image() > invalid offset\n");
		free(bytes);
		exit(EXIT_FAILURE);
	}
	*img = malloc(sizeof(image));
	(*img)->height = height;
	(*img)->width = width;
	image_size = width * height;
	(*img)->data = (unsigned char *) malloc(image_size * sizeof(unsigned char));
	unsigned char *dest = (*img)->data;
	unsigned char *src = &bytes[offset];
	for(int i = 0; i < image_size; i++)
	{
		r = *src;
		g = *(src + 1);
		b = *(src + 2);
		*(dest++) = rgb_to_luminance(r, g, b);
		src += 3;
		if(!(i % width))
		{
			src += row_bytes - effective_row_bytes;
		}
	}
	free(bytes);
}

unsigned char rgb_to_luminance(unsigned char r, unsigned char g, unsigned char b)
{
  return((unsigned char) (0.2126 * r + 0.7152 * g + 0.0722 * b));
} 

void luminance_to_ascii(image *img)
{
	unsigned char c;
	for(int y = img->height - 1; y > 0; y--)
	{
		for(int x = 0; x < img->width; x++)
		{
			c = *(img->data + x + img->width * y);
			putchar(ascii_scale[c * SCALE_SIZE / 256]);
		}
		putchar('\n');
	}
}

void free_image(image *img)
{
	if(img)
	{
		if(img->data)
		{
			free(img->data);
		}
		free(img);
	}
}