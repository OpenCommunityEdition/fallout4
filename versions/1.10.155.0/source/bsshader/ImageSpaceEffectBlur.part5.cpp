#include "f4_common.h"
#include <stdint.h>
#include <math.h>

// @f4 0x1428995c0
// ImageSpaceShaderParam::SetDispatchValues   imagespaceshaderparam.h:85
namespace f4m_1428995d0 {
struct Object_1428995d0 {
    char pad00[0x80];
    uint32_t width;   // 80
    uint32_t height;  // 84
};

// Stores the two values at +0x80 and +0x84.
void ImageSpaceShaderParam_SetDispatchValues(Object_1428995d0* object, uint32_t width, uint32_t height)
{
    object->width = width;
    object->height = height;
}
}   // namespace f4m_1428995d0
