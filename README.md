# Image to ASCII

A command-line tool written in C that converts images into ASCII art and saves the result to a text file.

I built this project to get more comfortable with C — specifically file I/O, image processing basics, and working with external libraries. It takes any common image format (PNG, JPG, BMP, TGA) and turns it into a grid of ASCII characters that looks like the original picture when you zoom out or squint a little.

## How it works

The conversion process is straightforward:

1. Load the image using [stb_image](https://github.com/nothings/stb) (a single-header library — no heavy dependencies)
2. For each position in the output grid, sample the corresponding pixel from the image
3. Convert that pixel to grayscale using the luminosity method (`0.299R + 0.587G + 0.114B`)
4. Map the grayscale value to a character from a brightness ramp: `@%#*+=-:. `
5. Write everything to a `.txt` file

Characters like `@` and `%` are "dense" so they represent dark areas, while `.` and spaces represent bright/light areas. The output height is adjusted by an aspect ratio factor (~2.2x) since monospace font characters are taller than they are wide.

## Building

You need `gcc` and `make`. On Linux/macOS:

```bash
make
```

On Windows with MinGW:

```bash
mingw32-make
```

Or compile directly:

```bash
gcc -Wall -Wextra -std=c99 -O2 -o img2ascii src/main.c src/converter.c -lm
```

## Usage

```
./img2ascii <input_image> [options]
```

### Options

| Flag | Description | Default |
|------|-------------|---------|
| `-o <file>` | Output file path | `output.txt` |
| `-w <number>` | Output width (characters) | `100` |
| `-i` | Invert brightness (for light backgrounds) | off |
| `-h` | Show help | — |

### Examples

Basic conversion:
```bash
./img2ascii photo.png
```

Custom width and output file:
```bash
./img2ascii cat.jpg -o cat_ascii.txt -w 150
```

Inverted (if you're viewing on a white background):
```bash
./img2ascii logo.png -w 80 -i
```

## Sample output

Here's what a conversion looks like (width=80):

```
                    .:::::..                    
                .:-=++++++=-:.                  
             .:-=+*###%%##*+=-:.               
           .:=+*#%%@@@@@@%%#*+=-:.             
          :-+*#%@@@@@@@@@@@@%#*+-:             
        .:=*#%@@@@@@@@@@@@@@@%#*=:.            
        :=*#%@@@@@@@@@@@@@@@@@%#*=:            
       :=*#%@@@@@@@@@@@@@@@@@@%#*=:            
       :+*#%@@@@@@@@@@@@@@@@@@%#*+:            
       :+*#%@@@@@@@@@@@@@@@@@@%#*+:            
        :+*#%@@@@@@@@@@@@@@@@%#*+:             
        .:=*#%@@@@@@@@@@@@@@@%#*=:.            
          :=+*#%@@@@@@@@@@@@%#*+-:             
           .:=+*#%%@@@@@@%%#*+=-:.             
             .:-=+*###%%##*+=-:.               
                .:-=++++++=-:.                  
                    .:::::..                    
```
*(this is just a rough example — actual results depend on the input image)*

## Project structure

```
Image-to-ASCII/
├── src/
│   ├── main.c            # CLI argument parsing, entry point
│   ├── converter.c       # Core conversion logic
│   └── converter.h       # Header for converter module
├── include/
│   └── stb_image.h       # stb image loading library (third-party)
├── examples/             # Sample images to try out
├── Makefile
├── .gitignore
├── LICENSE
└── README.md
```


## Possible improvements

- [ ] Add block averaging (sample multiple pixels per cell) for smoother output
- [ ] Support custom ASCII ramps via command-line
- [ ] Add colored ASCII output using ANSI escape codes
- [ ] Edge detection mode for a different art style

## License

MIT — see [LICENSE](LICENSE) for details.
