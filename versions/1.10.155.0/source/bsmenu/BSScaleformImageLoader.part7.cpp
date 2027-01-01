#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1422e6cf0
// BSScaleformExternalTexture::QRenderTarget   bsscaleformexternaltexture.h:47
namespace f4m_1422e6d00 {
struct Object_1422e6d00
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t BSScaleformExternalTexture_QRenderTarget(const Object_1422e6d00* object)
{
    return object->value;
}
}   // namespace f4m_1422e6d00
