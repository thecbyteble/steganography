# steganography

# C BMP

First get the content of this bmp repository, I used it to read images:

    `https://github.com/mattflow/cbmp.git`

C Library to read, manipulate, and save BMP images.

# Build and run:

    `gcc -o steganography src/*.c cbmp/cbmp.c -I cbmp/ -I inc`

Then:

    `./steganography images/tanrica-cat-9868506_640.bmp images/billithecat-graphic-3315399_640.bmp 3`