#include <stdio.h>
#include <stdlib.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

typedef struct {
    int x;
    int y;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
}Pixel; //I like this

void printPixelArrays(const unsigned char *img, int width, int height, int channels, int image_number) { //lowk adding extra steps but at least organizes the pixel data individually so it could then be read
    
    const char *arrayname = NULL; //initialize arrayname pointer as a constant character
    
    if (image_number==1) {
        arrayname = "Image1Array.txt"; //array for image 1 (easily distinguishable and consistent)
    }
    else if (image_number==2) {
        arrayname = "Image2Array.txt"; //array for image 2
    }
    else {
        printf("ERROR!!!!!!! (image number was %d)\n", image_number); //if the image number isn't 1 or 2 somehow...
        return;
    }
    
	FILE *pointer = fopen(arrayname, "w");
	
	if (pointer == NULL) {
		printf("Error opening file: %s\n", arrayname);
		return;
	}
		for (int y = 0; y < height; y++) {
			for (int x = 0; x < width; x++) {
				// Calculate the starting index for pixel (x, y)
				int index = (y * width + x) * channels;

				/** Check if all color channels are 255 (pure white)
				for (int c = 0; c < channels; c++) {
				if (img[index + c] != 255) { break; }
				else { continue; }
				} **/

				fprintf(pointer, "%d %d ", x, y);
				printf("Pixel (%d, %d): [", x, y);
				for (int c = 0; c < channels; c++) {
					fprintf(pointer, "%u", img[index + c]);
					printf("%u", img[index + c]);
					if (c < channels - 1) {
						fprintf(pointer, " ");
						printf(", ");
					}
				}
				fprintf(pointer, "\n");
				printf("]\n");
			}
		}
		fclose(pointer);
	}

    void readPixelArrays(int image_number) { //reads the pixel data from the corresponding array file based on the image number [NOT IN USE YET!!!!!]
        const char *arrayname = NULL;    
        if (image_number==1) {
            arrayname = "Image1Array.txt";
        }
        else if (image_number==2) {
            arrayname = "Image2Array.txt";
        }
        else {
            printf("ERROR!!!!!!! (image number was %d)\n", image_number);
            return;
        }

        FILE *pointer = fopen(arrayname, "r");
        if (pointer == NULL) {
            printf("Error opening file: %s\n", arrayname);
            return;
        }
        int x, y; //coordinates of the pixel being read from the file (from pixel structure)
        unsigned int r, g, b, a; //color components of the pixel being read from the file 
        int i = 0;
        while (!feof(pointer)) {
            fscanf(pointer, "%d %d %d %d %d %d", &x, &y, &r, &g, &b, &a); //reads the pixel data from the file
        if (image_number==1) {
            Pixel Image1Pixels[128 * 128]; //array to store all pixels for image 1
            Image1Pixels[i] = (Pixel){x, y, r, g, b, a};
        }
        else if (image_number==2) {
            Pixel Image2Pixels[128 * 128]; //array to store all pixels for image 2
            Image2Pixels[i] = (Pixel){x, y, r, g, b, a};
        }
            i++;
            if (i >= 128 * 128) {
                break;
            }
        }
        fclose(pointer);
    }

	int main(void) {
	    const char *filename1 = NULL;
	    const char *filename2 = NULL;
    int img_1, img_2;

prompt_first_image:
   printf("Select your first image (Enter number)\n 1-Obama\n 2-Sergio\n 3-Paul\n 4-HotDog\n 5-Four Corners\n");
   scanf("%d", &img_1);
prompt_second_image:
   printf("Select your second image (Enter number)\n 1-Obama\n 2-Sergio\n 3-Paul\n 4-HotDog\n 5-Four Corners\n");
   scanf("%d", &img_2);
   
   //write switch statement that matches the users choice to each file

   switch(img_1)
   {
       case 1:
            filename1 = "obama.jpg";
        break;
        
       case 2:
            filename1 = "sergio.jpg";
        break;
        
       case 3:
            filename1 = "paul.jpg";
        break;

       case 4:
            filename1 = "hotdog.jpg";
        break;

       case 5:
            filename1 = "FourCorners.jpg";
        break;

       default:
            printf("Invalid first image selection.\n"); //asks the user to select a valid first image
			goto prompt_first_image;
            return 1;
   }
   
   switch(img_2)
     {
       case 1:
           filename2 = "obama.jpg";
        break;
        
       case 2:
            filename2 = "sergio.jpg";
        break;
        
       case 3:
            filename2 = "paul.jpg";
        break;

		case 4:
            filename2 = "hotdog.jpg";
        break;

       case 5:
            filename2 = "FourCorners.jpg";
        break;

       default:
            printf("Invalid second image selection.\n");
			goto prompt_second_image;
            return 1;
   }
//Image 1 Processing
		int width1, height1, channels1;
		//const char *filename1 = "Tiny_Blackhole.png";
		// Load the image with its original number of channels (e.g., 3 for RGB, 4 for RGBA)
		unsigned char *img1 = stbi_load(filename1, &width1, &height1, &channels1, 3);
		if (img1 == NULL) {
			printf("Error: Could not load %s.\n", filename1);
			return 1;
		}
		printf("Image 1 (%s) loaded: %dx%d with %d channels\n", filename1, width1, height1, channels1);
		printPixelArrays(img1, width1, height1, 3, 1);
        readPixelArrays(1);
		stbi_image_free(img1);
		
//Image 2 Processing
    	int width2, height2, channels2;
		//const char *filename2 = "Minecraft logo.png";
		unsigned char *img2 = stbi_load(filename2, &width2, &height2, &channels2, 3);
		if (img2 == NULL) {
			printf("Error: Could not load %s.\n", filename2);
			return 1;
		}
		printf("Image 2 (%s) loaded: %dx%d with %d channels\n", filename2, width2, height2, channels2);
		printPixelArrays(img2, width2, height2, 3, 2);
        readPixelArrays(2);
		stbi_image_free(img2);

        for(int k = 0; k < width1 * height1; k++) //Get the colors from Array 1, compare to Array 2, closest match from Array 1 to Array 2 takes the position from Array 2
        {
            
        }













		return 0;
	}