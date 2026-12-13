/*
% cc -o blackbody_test blackbody_test.c `pkgconf --cflags --libs libblackbody`
% ./blackbody_test
*/
#include <stdio.h>
#include <blackbody.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define W (30)
#define H (900)
#define NAME "blackbody_test.png"

int
main(void)
{
	double T;
	uint8_t rgb[3], img[H * W * 3];
	uint32_t x, y;

	/* Write to PNG file, 1000[K] - 10000[K] */
	for (y = 0, T = 1000.0; T < 10000.0; y++, T += 10.0) {
		blackbody_rgb256(T, rgb);
		for (x = 0; x < W; x++) {
			uint32_t i = (y * W + x) * 3;
			img[i + 0] = rgb[0];
			img[i + 1] = rgb[1];
			img[i + 2] = rgb[2];
		}
	}
	(void)stbi_write_png(NAME, W, H, 3, img, W * 3);
	puts(NAME);
	return (0);
}
