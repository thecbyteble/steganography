#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

/**
 * @brief Print error message to stderr and exit the program.
 * 
 * @param[in] msg   : Error message to print.
 */
void ThrowError(const char* const msg);

/**
 * @brief Print the binary representiation of a decimal value
 * 
 * @param[in] prefixMsg : Message to print before the binary value.
 * @param[in] r         : Red   component to print as binary.
 * @param[in] g         : Green component to print as binary.
 * @param[in] b         : Blue  component to print as binary.
 */
void PrintBinary(const char* const prefixMsg, const uint8_t r, const uint8_t g, const uint8_t b);

/**
 * @brief Get the rgb mask by applying a left shift of \c nbBitShift .
 * 
 * @param[in] r         : Red   byte.
 * @param[in] g         : Green byte.
 * @param[in] b         : Blue  byte.
 * @param[out] newR     : \c r shifted by \c nbBitShift to the left.
 * @param[out] newG     : \c g shifted by \c nbBitShift to the left.
 * @param[out] newB     : \c b shifted by \c nbBitShift to the left.
 */
void GetCoverMask(const uint8_t r, const uint8_t g, const uint8_t b,
    uint8_t *newR, uint8_t *newG, uint8_t *newB, const uint8_t nbBitShift);

/**
 * @brief Get rgb mask by applying a right shift of \c nbBitShift .
 * 
 * @param[in] r         : Red   byte.
 * @param[in] g         : Green byte.
 * @param[in] b         : Blue  byte.
 * @param[out] newR     : \c r shifted by \c nbBitShift to the right.
 * @param[out] newG     : \c g shifted by \c nbBitShift to the right.
 * @param[out] newB     : \c b shifted by \c nbBitShift to the right.
 */
void GetSecretMask(const uint8_t r, const uint8_t g, const uint8_t b,
    uint8_t *newR, uint8_t *newG, uint8_t *newB, const uint8_t nbBitShift);