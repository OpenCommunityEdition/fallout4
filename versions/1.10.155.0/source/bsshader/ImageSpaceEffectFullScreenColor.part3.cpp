#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <string.h>
#include "NiTransform.h"
#include "NiPoint2.h"
#include <emmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1428a0e00
// ImageSpaceEffectFullScreenColor::~ImageSpaceEffectFullScreenColor   imagespaceeffectfullscreencolor.cpp:30
namespace f4m_1428a0e10 {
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

// ImageSpaceEffectFullScreenColor over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectFullScreenColor_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectFullScreenColor (src: RTTI)
extern const void* const DAT_14309abe8[];
// ImageSpaceEffect destructor
void ImageSpaceEffect_dtor(void* effect);

// src: RTTI (ImageSpaceEffectFullScreenColor vtable): its destructor
void DestroyImageSpaceEffectFullScreenColor(ImageSpaceEffectFullScreenColor_Object* effect)
{
    effect->vtable = DAT_14309abe8;
    if (ImageSpaceEffectItem* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    ImageSpaceEffect_dtor(effect);
}
}   // namespace f4m_1428a0e10
