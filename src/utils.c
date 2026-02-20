#include "utils.h"

#define MAX_REMOVABLE_BITS 9 // 8 (+ 1 if we remove 0 bits)
#define DEBUG 0

static uint8_t MASK_REMOVE_RIGTH_BITS[MAX_REMOVABLE_BITS] = {
    0xFF, // index[0] = 11111111
    0xFE, // index[1] = 11111110
    0xFC, // index[2] = 11111100
    0xF8, // index[3] = 11111000
    0xF0, // index[4] = 11110000
    0xE0, // index[5] = 11100000
    0xC0, // index[6] = 11000000
    0x80, // index[7] = 10000000
    0x00, // index[8] = 00000000
};

void GetCoverMask(const uint8_t r, const uint8_t g, const uint8_t b,
    uint8_t *newR, uint8_t *newG, uint8_t *newB, const uint8_t nbBitShift)
{
    if(nbBitShift >= MAX_REMOVABLE_BITS)
    {
        ThrowError("Requested bit shift count in greater than MAX_REMOVABLE_BITS.");
    }

    // Zeros are set on the nbBitShift right bits
    *newR = (r & MASK_REMOVE_RIGTH_BITS[nbBitShift]);
    *newG = (g & MASK_REMOVE_RIGTH_BITS[nbBitShift]);
    *newB = (b & MASK_REMOVE_RIGTH_BITS[nbBitShift]);
}

void GetSecretMask(const uint8_t r, const uint8_t g, const uint8_t b,
    uint8_t *newR, uint8_t *newG, uint8_t *newB, const uint8_t nbBitShift)
{
    if(nbBitShift >= MAX_REMOVABLE_BITS)
    {
        ThrowError("Requested bit shift count in greater than MAX_REMOVABLE_BITS.");
    }

    // Zeros are set on the nbBitShift left bits
    *newR = (r >> (8 - nbBitShift));
    *newG = (g >> (8 - nbBitShift));
    *newB = (b >> (8 - nbBitShift));
}

// function to convert decimal to binary
void PrintBinary(const char* const prefixMsg, const uint8_t r, const uint8_t g, const uint8_t b)
{
    if(!DEBUG) return;

    // array to store binary numbers
    uint8_t binaryNum[3][1000];
    uint8_t pixel[3] = {r, g, b};

    printf("\n---------------%s-------------", prefixMsg);

    for (uint8_t i = 0; i < 3; i++)
    {
        // counter for binary array
        int j = 0;
        printf("\nn[%d]=%d -> ", i, pixel[i]);

        while (pixel[i] > 0)
        {
            // storing remainder in binary array
            binaryNum[i][j] = pixel[i] % 2;
            pixel[i] = pixel[i] / 2;
            j++;
        }

        // printing binary array in reverse order
        for (int k = j - 1; k >= 0; k--)
        {
            printf("%d|", binaryNum[i][k]);
        }
    }
}

void ThrowError(const char* msg)
{
    fprintf(stderr, "Error : %s", msg);
    exit(EXIT_FAILURE);
}