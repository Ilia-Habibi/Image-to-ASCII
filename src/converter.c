/*
 * converter.c
 * This is where the actual image -> ASCII conversion happens.
 *
 * The idea is pretty simple:
 *   1. Load the image using stb_image
 *   2. Resize it (in memory) to fit the desired output width
 *   3. Convert each pixel to grayscale
 *   4. Map that grayscale value to an ASCII character
 *   5. Write everything to a text file
 *
 * I'm using a character ramp that goes from dense (@) to empty (space)
 * to represent dark-to-light pixels. The aspect ratio correction is
 * needed because terminal characters are roughly twice as tall as wide.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "converter.h"

#define STB_IMAGE_IMPLEMENTATION
#include "../include/stb_image.h"

/* ASCII brightness ramp — from darkest to lightest */
static const char ASCII_RAMP[] = "@%#*+=-:. ";
#define RAMP_LEN (sizeof(ASCII_RAMP) - 1)

/*
 * Font aspect ratio correction.
 * Most monospace fonts are about 2x taller than wide,
 * so we skip every other row to keep proportions looking right.
 */
#define ASPECT_RATIO 2.2

char brightness_to_ascii(unsigned char brightness, int invert)
{
    if (invert) {
        brightness = 255 - brightness;
    }

    /* Map 0-255 to an index in our ramp */
    int index = (int)((brightness / 255.0) * (RAMP_LEN - 1));

    /* Clamp just in case */
    if (index < 0) index = 0;
    if (index >= (int)RAMP_LEN) index = (int)RAMP_LEN - 1;

    return ASCII_RAMP[index];
}

/*
 * Helper: converts RGB to grayscale using the luminosity method.
 * These weights match how our eyes perceive color brightness.
 * (red isn't as bright as green to us, etc.)
 */
static unsigned char rgb_to_grayscale(unsigned char r, unsigned char g,
                                      unsigned char b)
{
    return (unsigned char)(0.299 * r + 0.587 * g + 0.114 * b);
}

/*
 * Peeks at the first few bytes of a file to figure out the real format.
 * This is super helpful when someone downloads a WebP from the internet
 * and it gets saved as .jpg or .png — happens way more than you'd think.
 */
static const char *detect_real_format(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;

    unsigned char header[12];
    size_t read = fread(header, 1, 12, f);
    fclose(f);

    if (read < 12) return "unknown (file too small)";

    /* JPEG: starts with FF D8 FF */
    if (header[0] == 0xFF && header[1] == 0xD8 && header[2] == 0xFF)
        return "JPEG";

    /* PNG: starts with 89 50 4E 47 */
    if (header[0] == 0x89 && header[1] == 0x50 &&
        header[2] == 0x4E && header[3] == 0x47)
        return "PNG";

    /* BMP: starts with 42 4D */
    if (header[0] == 0x42 && header[1] == 0x4D)
        return "BMP";

    /* GIF: starts with GIF8 */
    if (header[0] == 'G' && header[1] == 'I' &&
        header[2] == 'F' && header[3] == '8')
        return "GIF";

    /* WebP: RIFF....WEBP */
    if (header[0] == 'R' && header[1] == 'I' &&
        header[2] == 'F' && header[3] == 'F' &&
        header[8] == 'W' && header[9] == 'E' &&
        header[10] == 'B' && header[11] == 'P')
        return "WebP";

    /* AVIF / HEIF: ....ftyp */
    if (header[4] == 'f' && header[5] == 't' &&
        header[6] == 'y' && header[7] == 'p')
        return "AVIF/HEIF";

    return "unknown";
}

int convert_image_to_ascii(const char *input_path,
                           const char *output_path,
                           ConvertOptions opts)
{
    int img_w, img_h, channels;

    /* Load the image — stb_image handles format detection for us */
    unsigned char *img_data = stbi_load(input_path, &img_w, &img_h,
                                        &channels, 3);
    if (!img_data) {
        fprintf(stderr, "Error: couldn't load image '%s'\n", input_path);
        fprintf(stderr, "  stb_image says: %s\n", stbi_failure_reason());

        /* Try to be helpful — check if the file is actually a different format */
        const char *real_fmt = detect_real_format(input_path);
        if (real_fmt) {
            fprintf(stderr, "  Detected format: %s\n", real_fmt);

            if (strcmp(real_fmt, "WebP") == 0 || strcmp(real_fmt, "AVIF/HEIF") == 0) {
                fprintf(stderr, "\n  This file is actually %s, which isn't supported.\n", real_fmt);
                fprintf(stderr, "  (Browsers sometimes save images as WebP/AVIF even with a .jpg extension)\n");
                fprintf(stderr, "  Try converting it to PNG or JPG first, e.g.:\n");
                fprintf(stderr, "    ffmpeg -i \"%s\" output.png\n", input_path);
            } else if (strcmp(real_fmt, "GIF") == 0) {
                fprintf(stderr, "\n  GIF files aren't supported. Convert to PNG first.\n");
            }
        }
        return 1;
    }

    printf("Loaded image: %dx%d (%d channels)\n", img_w, img_h, channels);

    /* Figure out output dimensions */
    int out_w = opts.output_width;
    if (out_w <= 0) out_w = 100;  /* default width */

    /*
     * Calculate output height to maintain aspect ratio.
     * We divide by ASPECT_RATIO because chars are taller than wide.
     */
    double scale = (double)out_w / img_w;
    int out_h = (int)(img_h * scale / ASPECT_RATIO);

    if (out_h <= 0) out_h = 1;

    printf("Output size: %d x %d characters\n", out_w, out_h);

    /* Open output file */
    FILE *fp = fopen(output_path, "w");
    if (!fp) {
        fprintf(stderr, "Error: can't open output file '%s'\n", output_path);
        stbi_image_free(img_data);
        return 1;
    }

    /*
     * Main conversion loop.
     * For each "cell" in the output, we sample the corresponding pixel
     * from the image and map it to an ASCII character.
     */
    for (int y = 0; y < out_h; y++) {
        for (int x = 0; x < out_w; x++) {
            /* Map output coords back to image coords */
            int src_x = (int)((double)x / out_w * img_w);
            int src_y = (int)((double)y / out_h * img_h);

            /* Stay in bounds */
            if (src_x >= img_w) src_x = img_w - 1;
            if (src_y >= img_h) src_y = img_h - 1;

            /* Get pixel data — 3 bytes per pixel (RGB) */
            int pixel_idx = (src_y * img_w + src_x) * 3;
            unsigned char r = img_data[pixel_idx];
            unsigned char g = img_data[pixel_idx + 1];
            unsigned char b = img_data[pixel_idx + 2];

            unsigned char gray = rgb_to_grayscale(r, g, b);
            char ascii_char = brightness_to_ascii(gray, opts.invert_brightness);

            fputc(ascii_char, fp);
        }
        fputc('\n', fp);
    }

    fclose(fp);
    stbi_image_free(img_data);

    printf("Done! ASCII art saved to '%s'\n", output_path);
    return 0;
}
