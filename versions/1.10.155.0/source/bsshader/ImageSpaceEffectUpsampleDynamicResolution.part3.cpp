#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x1428d8dd0
// ImageSpaceEffectUpsampleDynamicResolution::~ImageSpaceEffectUpsampleDynamicResolution   imagespaceeffectupsampledynamicresolution.cpp:20
namespace f4m_1428d8de0 {
// An object held in an image space effect's array, deleted through its virtual destructor.  src: reasoned
class ImageSpaceEffectItem {
public:
    virtual ~ImageSpaceEffectItem();
};

// NiTArray<ImageSpaceEffectItem*> (Gamebryo array: base, max size, size, used size, grow-by).  src: reasoned (layout)
struct ImageSpaceEffectItemArray {
    void SetAt(uint16_t index, ImageSpaceEffectItem* element)
    {
        if (index >= m_usSize) {
            m_usSize = index + 1;
            if (element) ++m_usESize;
        } else if (element) {
            if (!m_pBase[index]) ++m_usESize;
        } else if (m_pBase[index]) {
            --m_usESize;
        }
        m_pBase[index] = element;
    }

    const void* const* vtable;
    ImageSpaceEffectItem** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// ImageSpaceEffectUpsampleDynamicResolution over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectUpsampleDynamicResolution_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectUpsampleDynamicResolution (src: RTTI)
extern const void* const DAT_14309e3a8[];
// ImageSpaceEffect destructor
void ImageSpaceEffect_dtor(void* effect);

// src: RTTI (ImageSpaceEffectUpsampleDynamicResolution vtable): its destructor
void DestroyImageSpaceEffectUpsampleDynamicResolution(ImageSpaceEffectUpsampleDynamicResolution_Object* effect)
{
    effect->vtable = DAT_14309e3a8;
    if (ImageSpaceEffectItem* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    ImageSpaceEffect_dtor(effect);
}
}   // namespace f4m_1428d8de0
