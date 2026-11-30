#include <stdio.h>
#include <stdlib.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <stdbool.h> //adds booleans (true or false)

void printPixelArrays(const unsigned char *img, int width, int height, int channels) {
	FILE *pointer = fopen("Image1Array.txt", "a");

	if (pointer == NULL) {
		printf("Error opening file");
	}
		for (int y = 0; y < height; y++) {
			for (int x = 0; x < width; x++) {
				// Calculate the starting index for pixel (x, y)
				int index = (y * width + x) * channels;

				/** Check if all color channels are 255 (pure white)
				bool is_white = true;
				for (int c = 0; c < channels; c++) {
				if (img[index + c] != 255) {
				is_white = false;
				break;
				}
				}

				if (is_white) {
				continue; // Skip printing this pixel
				} **/

				fprintf(pointer, "Pixel (%d, %d): [", x, y);
				for (int c = 0; c < channels; c++) {
					fprintf(pointer, "%u", img[index + c]);
					if (c < channels - 1) {
						fprintf(pointer, ", ");
					}
				}
				fprintf(pointer, "]\n");
			}
		}
		fclose(pointer);
	}

	int main(void) {

		int width, height, channels;
		// Load the image with its original number of channels (e.g., 3 for RGB, 4 for RGBA)
		unsigned char *img = stbi_load("hot-dog.jpg", &width, &height, &channels, 3);
		if (img == NULL) {
			printf("Error: Could not load image.\n");
			return 1;
		}

		printf("Image 1 loaded: %dx%d with %d channels\n", width, height, channels);
		printPixelArrays(img, width, height, channels);


		stbi_image_free(img);
		return 0;
	}
