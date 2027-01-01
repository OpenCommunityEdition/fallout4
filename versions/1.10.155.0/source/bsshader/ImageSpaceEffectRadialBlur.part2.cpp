#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x142899db0
// ImageSpaceEffectRadialBlur::ImageSpaceEffectRadialBlur   imagespaceeffectradialblur.cpp:32
namespace f4m_142899dc0 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40_Object k40;
};

extern void* DAT_14309a5e8[];
void ImageSpaceEffect_ctor();
void NiTArray_SetSize(void*, unsigned int);

Object* ImageSpaceEffectRadialBlur_ctor(Object* apThis)
{
	ImageSpaceEffect_ctor();
	apThis->pVtable = DAT_14309a5e8;
	NiTArray_SetSize(&apThis->k40, 2);
	return apThis;
}
}   // namespace f4m_142899dc0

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

// @f4 0x142899fe0
// ImageSpaceEffectRadialBlur::UpdateParams   imagespaceeffectradialblur.cpp:72
namespace f4m_142899ff0 {
// src: reasoned layout from this function: the image-space parameters (the radial-blur block at +0xF0)
struct RadialBlurParameters {
    uint8_t unk000[0xf0];
    float constant0X;  // F0
    float constant0Y;  // F4
    float constant0Z;  // F8
    float constant0W;  // FC
    float constant1Z;  // 100
    float constant1X;  // 104
    float constant1Y;  // 108
};

extern RadialBlurParameters* ImageSpaceManager_pInstance;  // the current image-space parameters
extern float DAT_143850cb8;                  // the fourth component of the second constant

// src: RTTI (.?AVImageSpaceEffectRadialBlur@@, an ImageSpaceEffect); fields from this function
struct ImageSpaceEffectRadialBlurView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void** shaders;  // 30 the effect's shader list (first entry used)
};

void ImageSpaceShaderParam_SetPixelConstant(void* shader, int index, float x, float y, float z, float w);  // sets a four-float shader constant

// src: RTTI (slot 9 of ImageSpaceEffectRadialBlur's vtable); the function's name is not known. Copies the radial-blur
// parameters into the first shader's constants 0 and 1 and reports success.
bool ImageSpaceEffectRadialBlur_UpdateParams(ImageSpaceEffectRadialBlurView* effect, void* parameters)
{
    RadialBlurParameters* blur = ImageSpaceManager_pInstance;
    void* shader = effect->shaders[0];
    float z = blur->constant1Z;
    float x = blur->constant1X;
    float y = blur->constant1Y;
    ImageSpaceShaderParam_SetPixelConstant(shader, 0, blur->constant0X, blur->constant0Y, blur->constant0Z, blur->constant0W);
    ImageSpaceShaderParam_SetPixelConstant(shader, 1, x, y, z, DAT_143850cb8);
    return true;
}
}   // namespace f4m_142899ff0

// @f4 0x14289a410
// ImageSpaceEffectRadialBlur::`scalar deleting destructor'
namespace f4m_14289a420 {
struct ImageSpaceEffectRadialBlur
{
    ImageSpaceEffectRadialBlur* ImageSpaceEffectRadialBlur_scalar_deleting_destructor(uint32_t flags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void ImageSpaceEffectRadialBlur_dtor(ImageSpaceEffectRadialBlur* effect);

ImageSpaceEffectRadialBlur* ImageSpaceEffectRadialBlur::ImageSpaceEffectRadialBlur_scalar_deleting_destructor(uint32_t flags)
{
    ImageSpaceEffectRadialBlur_dtor(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14289a420
