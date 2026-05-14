/*
 * main.c
 * Entry point for the Image-to-ASCII converter.
 *
 * Usage:
 *   ./img2ascii <input_image> [options]
 *
 * Options:
 *   -o <file>    Output file path (default: output.txt)
 *   -w <number>  Output width in characters (default: 100)
 *   -i           Invert brightness (use for light backgrounds)
 *   -h           Show help message
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "converter.h"

#define VERSION "1.0.0"

static void print_usage(const char *prog_name)
{
    printf("Image to ASCII Art Converter v%s\n\n", VERSION);
    printf("Usage: %s <input_image> [options]\n\n", prog_name);
    printf("Arguments:\n");
    printf("  <input_image>    Path to the image file (jpg, png, bmp, tga)\n\n");
    printf("Options:\n");
    printf("  -o <file>        Output file path (default: output.txt)\n");
    printf("  -w <number>      Width of ASCII output in characters (default: 100)\n");
    printf("  -i               Invert brightness (for light/white backgrounds)\n");
    printf("  -h               Show this help message\n\n");
    printf("Examples:\n");
    printf("  %s photo.png\n", prog_name);
    printf("  %s cat.jpg -o cat_ascii.txt -w 150\n", prog_name);
    printf("  %s logo.png -w 80 -i\n", prog_name);
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    /* Defaults */
    const char *input_path = NULL;
    const char *output_path = "output.txt";
    int width = 100;
    int invert = 0;

    /* Parse command-line arguments */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        }
        else if (strcmp(argv[i], "-o") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Error: -o requires a file path argument\n");
                return 1;
            }
            output_path = argv[++i];
        }
        else if (strcmp(argv[i], "-w") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Error: -w requires a number argument\n");
                return 1;
            }
            width = atoi(argv[++i]);
            if (width <= 0) {
                fprintf(stderr, "Error: width must be a positive number\n");
                return 1;
            }
        }
        else if (strcmp(argv[i], "-i") == 0) {
            invert = 1;
        }
        else if (argv[i][0] == '-') {
            fprintf(stderr, "Error: unknown option '%s'\n", argv[i]);
            fprintf(stderr, "Use -h for help.\n");
            return 1;
        }
        else {
            /* Treat as input file */
            if (input_path != NULL) {
                fprintf(stderr, "Error: multiple input files not supported\n");
                return 1;
            }
            input_path = argv[i];
        }
    }

    if (input_path == NULL) {
        fprintf(stderr, "Error: no input image specified\n");
        fprintf(stderr, "Use -h for help.\n");
        return 1;
    }

    /* Set up conversion options */
    ConvertOptions opts;
    opts.output_width = width;
    opts.invert_brightness = invert;

    printf("Converting '%s' -> '%s' (width: %d, invert: %s)\n",
           input_path, output_path, width, invert ? "yes" : "no");

    /* Do the conversion */
    int result = convert_image_to_ascii(input_path, output_path, opts);

    return result;
}
