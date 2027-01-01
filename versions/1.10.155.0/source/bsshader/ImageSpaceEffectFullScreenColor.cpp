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

// @f4 0x1428a0dd0
// ImageSpaceEffectFullScreenColor::ImageSpaceEffectFullScreenColor   imagespaceeffectfullscreencolor.cpp:24
namespace f4m_1428a0de0 {
struct Object
{
	void** pVtable;
	unsigned char uiValue;
};
extern void* DAT_14309abe8[];
void ImageSpaceEffect_ctor(Object* apThis);

Object* ImageSpaceEffectFullScreenColor_ctor(Object* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = DAT_14309abe8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_1428a0de0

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

// @f4 0x1428a0fe0
// ImageSpaceEffectFullScreenColor::UpdateParams   imagespaceeffectfullscreencolor.cpp:56
namespace f4m_1428a0ff0 {
extern "C" void ImageSpaceTexture_SetFilterMode(void* self, int flag);
extern "C" void ImageSpaceShaderParam_SetPixelConstant(void* self, int a, float b, float c, float d, float e);
extern "C" float ImageSpaceEffectFullScreenColor_FullScreenColorA;
extern "C" float DAT_14673310c;
extern "C" float DAT_146733110;
extern "C" float DAT_146733114;

struct Cls_1428a0ff0 {
    uint8_t unk00[0x30];
    void* ptr30;
    uint8_t unk38[0x10];
    void* ptr48;
};

extern "C" bool ImageSpaceEffectFullScreenColor_UpdateParams(Cls_1428a0ff0* self)
{
    void* p = *reinterpret_cast<void**>(static_cast<uint8_t*>(self->ptr48) + 8);
    ImageSpaceTexture_SetFilterMode(p, 1);
    void* q = *reinterpret_cast<void**>(self->ptr30);
    ImageSpaceShaderParam_SetPixelConstant(q, 0, ImageSpaceEffectFullScreenColor_FullScreenColorA, DAT_14673310c, DAT_146733110, DAT_146733114);
    return true;
}
}   // namespace f4m_1428a0ff0

// @f4 0x1428a1050
// ImageSpaceEffectFullScreenColor::ReturnTextures   imagespaceeffectfullscreencolor.cpp:71
namespace f4m_1428a1060 {
class ImageSpaceEffectFullScreenColor {
public:
    virtual void ReturnTextures();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectFullScreenColor::ReturnTextures()
{
}
}   // namespace f4m_1428a1060

// @f4 0x1428a1060
// ImageSpaceEffectFullScreenColor::`scalar deleting destructor'
namespace f4m_1428a1070 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectFullScreenColor_dtor(void*, int);

void* ImageSpaceEffectFullScreenColor_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceEffectFullScreenColor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428a1070
