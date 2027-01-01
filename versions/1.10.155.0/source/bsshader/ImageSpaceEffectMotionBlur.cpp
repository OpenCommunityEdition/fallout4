#include "f4_common.h"


// @f4 0x142871580
// ImageSpaceEffectMotionBlur::ImageSpaceEffectMotionBlur   imagespaceeffectmotionblur.cpp:17
namespace f4m_142871590 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned char u8;
};

extern float ImageSpaceEffectMotionBlur_fThreshold;
extern void* DAT_143098a28[];
void ImageSpaceEffect_ctor();

Object* ImageSpaceEffectMotionBlur_ctor(Object* apThis)
{
	ImageSpaceEffect_ctor();
	apThis->u8 = 1;
	apThis->pVtable = DAT_143098a28;
	ImageSpaceEffectMotionBlur_fThreshold = 70.0f;
	return apThis;
}
}   // namespace f4m_142871590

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

// @f4 0x142871900
// ImageSpaceEffectMotionBlur::IsActive   imagespaceeffectmotionblur.cpp:86
namespace f4m_142871910 {
extern bool DAT_1438c9ad8;
struct Object_142871910 {
    char pad00[8];
    bool enabled;  // 08
};

// True when both the global flag at 0x1438c9ad8 and the object's flag are set.
bool ImageSpaceEffectMotionBlur_IsActive(Object_142871910* object)
{
    return DAT_1438c9ad8 && object->enabled;
}
}   // namespace f4m_142871910

// @f4 0x142871920
// ImageSpaceEffectMotionBlur::`scalar deleting destructor'
namespace f4m_142871930 {
class ImageSpaceEffectMotionBlur;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void ImageSpaceEffectMotionBlur_dtor(ImageSpaceEffectMotionBlur* effect);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

class ImageSpaceEffectMotionBlur
{
public:
    // Releases the base-class state and, when the delete flag is set, the object's memory. Returns this.
    ImageSpaceEffectMotionBlur* ImageSpaceEffectMotionBlur_scalar_deleting_destructor(uint32_t deleteFlags);
};

ImageSpaceEffectMotionBlur* ImageSpaceEffectMotionBlur::ImageSpaceEffectMotionBlur_scalar_deleting_destructor(uint32_t deleteFlags)
{
    ImageSpaceEffectMotionBlur_dtor(this);
    if (deleteFlags & 1)
    {
        ReleaseMemory(this);
    }
    return this;
}
}   // namespace f4m_142871930
