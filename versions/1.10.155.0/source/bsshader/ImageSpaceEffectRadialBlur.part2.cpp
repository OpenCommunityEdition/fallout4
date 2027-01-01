#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x142899df0
// ImageSpaceEffectRadialBlur::~ImageSpaceEffectRadialBlur   imagespaceeffectradialblur.cpp:40
namespace f4m_142899e00 {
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

// ImageSpaceEffectRadialBlur over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectRadialBlur_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectRadialBlur (src: RTTI)
extern const void* const DAT_14309a5e8[];
// ImageSpaceEffect destructor
void ImageSpaceEffect_dtor(void* effect);

// src: RTTI (ImageSpaceEffectRadialBlur vtable): its destructor
void DestroyImageSpaceEffectRadialBlur(ImageSpaceEffectRadialBlur_Object* effect)
{
    effect->vtable = DAT_14309a5e8;
    if (ImageSpaceEffectItem* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    ImageSpaceEffect_dtor(effect);
}
}   // namespace f4m_142899e00
