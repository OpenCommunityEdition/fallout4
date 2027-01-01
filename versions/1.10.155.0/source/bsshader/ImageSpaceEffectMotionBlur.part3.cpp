#include "f4_common.h"


// @f4 0x1428715c0
// ImageSpaceEffectMotionBlur::~ImageSpaceEffectMotionBlur   imagespaceeffectmotionblur.cpp:24
namespace f4m_1428715d0 {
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

// ImageSpaceEffectMotionBlur over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectMotionBlur_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectMotionBlur (src: RTTI)
extern const void* const DAT_143098a28[];
// ImageSpaceEffect destructor
void ImageSpaceEffect_dtor(void* effect);

// src: RTTI (ImageSpaceEffectMotionBlur vtable): its destructor
void DestroyImageSpaceEffectMotionBlur(ImageSpaceEffectMotionBlur_Object* effect)
{
    effect->vtable = DAT_143098a28;
    if (ImageSpaceEffectItem* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    ImageSpaceEffect_dtor(effect);
}
}   // namespace f4m_1428715d0

// @f4 0x142871810
// ImageSpaceEffectMotionBlur::UpdateParams   imagespaceeffectmotionblur.cpp:58
namespace f4m_142871820 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x124];
    float m124; // +0x124
    uint8_t pad128[0x84];
    float m1ac; // +0x1ac
};

extern Object3* ImageSpaceManager_pInstance;
extern float DAT_143850cb8;
extern float DAT_143850cbc;
extern float DAT_145b5b6d4;
extern float ImageSpaceEffectMotionBlur_fThreshold;
extern int DAT_14384fd50;
extern int DAT_14384fd54;
void ImageSpaceShaderParam_SetPixelConstant(void*, int, float, float, float, float);

bool ImageSpaceEffectMotionBlur_UpdateParams(Object* apArg1)
{
    void* value = apArg1->m30->m0;
    ImageSpaceShaderParam_SetPixelConstant(apArg1->m30->m0, 0, (ImageSpaceManager_pInstance->m124 * 0.001f) * (1.0f / DAT_145b5b6d4), ImageSpaceManager_pInstance->m1ac, ImageSpaceEffectMotionBlur_fThreshold, 0.0f);
    ImageSpaceShaderParam_SetPixelConstant(value, 1, DAT_143850cb8, DAT_143850cbc, ((float)((__int64)((unsigned int)(((int)((__int64)(((float)((__int64)((unsigned int)DAT_14384fd50))) * DAT_143850cb8))) - 1)))) / ((float)((__int64)((unsigned int)DAT_14384fd50))), ((float)((__int64)((unsigned int)(((int)((__int64)(((float)((__int64)((unsigned int)DAT_14384fd54))) * DAT_143850cbc))) - 1)))) / ((float)((__int64)((unsigned int)DAT_14384fd54))));
    return true;
}
}   // namespace f4m_142871820
