#define MADLOL_CREATE_REFERENCE_PIXEL
#include "MadLOL_frame_buffer.h"

MadLOL_Status_t MadLOL_setColor(MadLOL_Pixel* pixel, MadLOL_Color color) {
  if (!pixel)
    return LOL_NULLPTR;

  pixel->color = color;

  return LOL_SUCCESS;
}

MadLOL_Status_t MadLOL_setAlpha(MadLOL_Pixel* pixel, MadLOL_Color color, MadLOL_Alpha alpha) {
  MadLOL_Color color_target = color;

  if (!pixel)
    return LOL_NULLPTR;

  if (MadLOL_ALPHA_TRANSPARENT == alpha)
    return LOL_SUCCESS;

  if (MadLOL_ALPHA_OPAQUE != alpha) {
    MadLOL_Color color_background = pixel->color;
    uint16_t multiplier_bg = 256 - alpha;
    uint16_t channel_target;

    // Developer's note: integer safety is preserved as the input values are constrained by their types. Assuming the
    // worst-case scenario in which each channel is its maximum value e.g. 31 for the Red channel and an alpha value
    // of 128 (i.e. roughly half-and-half), the intermediary variable channel_target would be 31 * 128 + 31 * 128 =
    // 7936. This value, then bit-shifted right by 8 (i.e. divided by 256), returns the expected maximum value 31. The
    // reader may wish to repeat this with other values, but may otherwise be assured that this property holds true
    // under all cases.
    channel_target = multiplier_bg * color_background.R + alpha * color.R;
    color_target.R = (uint8_t)(channel_target >> 8);
    channel_target = multiplier_bg * color_background.G + alpha * color.G;
    color_target.G = (uint8_t)(channel_target >> 8);
    channel_target = multiplier_bg * color_background.B + alpha * color.B;
    color_target.B = (uint8_t)(channel_target >> 8);
  }

  return MadLOL_setColor(pixel, color_target);
}
