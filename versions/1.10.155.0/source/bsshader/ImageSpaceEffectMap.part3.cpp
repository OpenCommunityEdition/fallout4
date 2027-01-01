#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <stdlib.h>

// @f4 0x1428d4e20
// ImageSpaceEffectMap::~ImageSpaceEffectMap   imagespaceeffectmap.cpp:24
namespace f4m_1428d4e30 {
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

// ImageSpaceEffectMap over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectMap_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectMap (src: RTTI)
extern const void* const DAT_14309e0b8[];
// ImageSpaceEffect destructor
void ImageSpaceEffect_dtor(void* effect);

// src: RTTI (ImageSpaceEffectMap vtable): its destructor
void DestroyImageSpaceEffectMap(ImageSpaceEffectMap_Object* effect)
{
    effect->vtable = DAT_14309e0b8;
    if (ImageSpaceEffectItem* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    ImageSpaceEffect_dtor(effect);
}
}   // namespace f4m_1428d4e30

// @f4 0x1428d50a0
// ImageSpaceEffectMap::IsActive   imagespaceeffectmap.h:44
namespace f4m_1428d50b0 {
class Target_1428d50b0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Run();  // slot 8
};
struct Object_1428d50b0 {
    char pad00[0x18];
    Target_1428d50b0** target;  // 18
};

// Calls slot 8 of the object behind the pointer at +0x18.
void ImageSpaceEffectMap_IsActive(Object_1428d50b0* object)
{
    (*object->target)->Run();
}
}   // namespace f4m_1428d50b0
