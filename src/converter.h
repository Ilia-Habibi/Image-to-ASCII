#ifndef CONVERTER_H
#define CONVERTER_H

/*
 * converter.h
 * Handles the core logic of turning pixel data into ASCII characters.
 */

/* Holds all the settings we need for the conversion */
typedef struct {
    int output_width;       /* how many characters wide the output should be */
    int invert_brightness;  /* 1 = white bg (terminal), 0 = dark bg */
} ConvertOptions;

/*
 * Converts an image file to ASCII art and writes it to a .txt file.
 * Returns 0 on success, non-zero on failure.
 *
 * input_path:  path to the image (supports jpg, png, bmp, tga)
 * output_path: where to save the .txt result
 * opts:        conversion settings
 */
int convert_image_to_ascii(const char *input_path,
                           const char *output_path,
                           ConvertOptions opts);

/*
 * Returns the ASCII character that best represents a given
 * brightness value (0-255). 0 is black, 255 is white.
 */
char brightness_to_ascii(unsigned char brightness, int invert);

#endif /* CONVERTER_H */
