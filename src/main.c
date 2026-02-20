#include "cbmp.h"
#include "utils.h"

int main(int argc, char** argv)
{
    if (argc != 4)
    {
        fprintf(stderr, "Usage: %s <cover image> <secret image> <nbShift> \n", argv[0]);
        exit(1);
    }

    // Read Cover & Secret images into BMP struct
    BMP* bmpCover  = bopen(argv[1]);
    BMP* bmpSecret = bopen(argv[2]);

    const uint8_t nbShiftRequest = (uint8_t) atoi(argv[3]);

    unsigned int x, y, widthCover, heightCover, widthSecret, heightsecret;
    unsigned char rCover, gCover, bCover, rSecret, gSecret, bSecret;
    unsigned char newR, newG, newB;
    unsigned char coverMaskR, coverMaskG, coverMaskB;
    unsigned char secretMaskR, secretMaskG, secretMaskB;

    // Gets image width in pixels
    widthCover  = get_width(bmpCover);
    widthSecret = get_width(bmpCover);

    // Gets image height in pixels
    heightCover  = get_height(bmpCover);
    heightsecret = get_height(bmpCover);

    if((heightCover > heightsecret) || (widthCover > widthSecret))
    {
        ThrowError("Cover picture dimensions should be bigger or equal to secret picture.");
    }

    for (x = 0; x < widthSecret; x++)
    {
        for (y = 0; y < heightsecret; y++)
        {
            /* ----------- Gets pixel rgb values at point (x, y) ------ */
            get_pixel_rgb(bmpCover,  x, y, &rCover,  &gCover,  &bCover);
            get_pixel_rgb(bmpSecret, x, y, &rSecret, &gSecret, &bSecret);
            PrintBinary("bmpCover Initial",  rCover, gCover, bCover);
            PrintBinary("bmpSecret Initial", rSecret, gSecret, bSecret);

            /* ----------- Get the mask of Cover and Secret photo ----- */
            GetCoverMask (rCover,  gCover,  bCover,  &coverMaskR, 
                &coverMaskG,  &coverMaskB,  nbShiftRequest);
            // Right Shift, zeros are se on the 8 - nbBitShift bit
            GetSecretMask(rSecret, gSecret, bSecret, &secretMaskR,
                &secretMaskG, &secretMaskB, nbShiftRequest);

            PrintBinary("bmpCover Mask",  coverMaskR,  coverMaskG,  coverMaskB);
            PrintBinary("bmpSecret Mask", secretMaskR, secretMaskG, secretMaskB);

            /* ----------- Sets pixel rgb values at point (x, y) ------- */
            newR = (coverMaskR | secretMaskR);
            newG = (coverMaskG | secretMaskG);
            newB = (coverMaskB | secretMaskB);

            set_pixel_rgb(bmpCover, x, y, newR, newG, newB);

            PrintBinary("newRGB", newR, newG, newB);
            //int v =0;
            //scanf("%d", &v);
        }
    }

    // Write bmp result to file
    bwrite(bmpCover, "Stegan_result.bmp");

    // Free memory
    bclose(bmpCover);

    return 0;
}