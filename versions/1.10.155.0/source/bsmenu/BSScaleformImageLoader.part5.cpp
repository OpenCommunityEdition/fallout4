#include "f4_common.h"
#include <intrin.h>
#include <stdarg.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <d3d11.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x1422e5aa0
// BSScaleformImageLoader::CreateImage   bsscaleformimageloader.cpp:98
namespace f4m_1422e5ab0 {
struct GlobalState_1422e5ab0 {
    uint8_t unk000[0x1e0];
    uint32_t unk1e0;
};

extern GlobalState_1422e5ab0* DAT_1458d0898;

uint32_t GFx_ImageCreator_CreateImage();

uint32_t BSScaleformImageLoader_CreateImage()
{
    if (DAT_1458d0898->unk1e0 > 0)
        return GFx_ImageCreator_CreateImage();
    return 0;
}
}   // namespace f4m_1422e5ab0
