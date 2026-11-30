/*! @file MadLOL_frame_buffer.h
 *  @brief FrameBuffer type definitions
 *
 * Definition for Frame Buffer type.
 */

#ifndef MADLOL_FRAME_BUFFER_H
#define MADLOL_FRAME_BUFFER_H

#include "MadLOL_types.h"

#ifndef MADLOL_CUSTOM_PIXEL

/*! @brief Reference color definition.
 *
 * Reference color definition upon which this library is tested. 5-6-5 format is selected as it represents an unusual
 * case, and seems like a reasonable challenge to the author of this library.
 *
 *  @var MadLOL_Color::R
 * Red channel definition
 *
 *  @var MadLOL_Color::G
 * Green channel definition
 *
 *  @var MadLOL_Color:B
 * Blue channel definition
 */
typedef struct __attribute__((__packed__)) {
  uint8_t B : 5;
  uint8_t G : 6;
  uint8_t R : 5;
} MadLOL_Color;

/*! @typedef MadLOL_Alpha
 *  @brief Reference transparency definition.
 *
 * Reference transparency (a.k.a. alpha) definition with which this library is tested. The value @c 0 indicates full
 * transparency such that only the background color is selected. The value @c 255 represents full opacity such that the
 * associated color (or other effect) is applied regardless of the background color. Intermediary values scale
 * proportionally. See the reference @ref MadLOL_setAlpha() for some additional information regarding the exact encoding
 * scheme.
 */
typedef uint8_t MadLOL_Alpha;

/*! @define MasLOL_ALPHA_OPAQUE
 *  @brief Constant value for fully opaque @ref MadLOL_Alpha
 */
#define MadLOL_ALPHA_OPAQUE 255

/*! @define MasLOL_ALPHA_TRANSPARENT
 *  @brief Constant value for fully transparent @ref MadLOL_Alpha
 */
#define MadLOL_ALPHA_TRANSPARENT 0

/*! @brief Reference pixel definition.
 *
 * Reference implementation for the pixels upon which the library operates.
 * This does not support transparency.
 *
 *  @var MadLOL_Pixel::color
 * Color of the current pixel.
 */
typedef struct {
  MadLOL_Color color;
} MadLOL_Pixel;

#else
#include "MadLOL_pixel.h"
#endif

/*! @brief Frame Buffer type definition.
 *
 * Type definition for a fully-fledged FrameBuffer in the MadLOL library. Note that the frame must be a
 * properly-allocated pixel array of size `size.width * size.height`.
 *
 *  @warning Other than checks for NULL, this struct will assume you have correctly allocated the frame.
 *
 *  @var MadLOL_FrameBuffer::size
 * Size of the FrameBuffer
 *
 *  @var MadLOL_FrameBuffer::frame
 * Pointer to array of MadLOL Pixels of @c width by @c height. This must be a standard, 1-dimensional array to preserve
 * contiguity in memory.
 */
typedef struct {
  MadLOL_Size size;
  MadLOL_Pixel* frame;
} MadLOL_FrameBuffer;

/*! @brief Declaration for fundamental color application function.
 *
 * Declaration for the base color application function. Must be defined by the user if the reference pixel
 * implementation is not used.
 *
 * For the reference implementation, this is a simple copy operation. Extended implementations may implement
 * transparency via clever math that the library author is too lazy to implement and test.
 *
 * Note that the following is true for the reference implementation; for return type, calling functions only check for
 * @ref LOL_SUCCESS.
 *
 *  @param pixel: Pointer to the individual pixel upon which to apply the @c color.
 *  @param color: Color to apply to the @c pixel.
 *  @returns Returns @ref LOL_SUCCESS if operation succeeded, @ref LOL_NULLPTR if @c pixel was a null pointer.
 */
MadLOL_Status_t MadLOL_setColor(MadLOL_Pixel* pixel, MadLOL_Color color);

/*! @brief Declaration for alpha application function.
 *
 * Declaration of the alpha application function. Must be defined by the user if the reference pixel implementation is
 * not used.
 *
 * For the reference implementation, this calculates the color to be applied by proportionally applying the background
 * and the applied color to an appropriately intermediate color, then applying the calculated color as expected.
 * Mathematically, the applied color is calculated by multiplying @c color by @c alpha, multiplying the color in @c
 * pixel by 256 - @c alpha, adding the two together, and right-shifting the result by 8 (i.e. dividing by 256). This
 * puts a very slight bias in favor of the color in @c pixel (i.e. colors will round towards the background color).
 *
 * The @c alpha values 255 and 0 are special cases; in the former case, the @c color is applied directly, and in the
 * latter, the @c pixel is left unmodified.
 *
 *  @param pixel: Pointer to the individual pixel to operate upon.
 *  @param color: Foreground color to use in transparency calculation.
 *  @param alpha: Transparency setting. See @ref MadLOL_Alpha for details.
 *  @returns Returns @ref LOL_SUCCESS is operation succeeded, @ref LOL_NULLPTR if @c pixel was a null pointer.
 */
MadLOL_Status_t MadLOL_setAlpha(MadLOL_Pixel* pixel, MadLOL_Color color, MadLOL_Alpha alpha);

#endif
