#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x1428d8d90
// ImageSpaceEffectUpsampleDynamicResolution::ImageSpaceEffectUpsampleDynamicResolution   imagespaceeffectupsampledynamicresolution.cpp:12
namespace f4m_1428d8da0 {
struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0x9f];
	unsigned char ua8;
};
extern void* DAT_14309e3a8[];
void ImageSpaceEffect_ctor(Object* apThis);

Object* ImageSpaceEffectUpsampleDynamicResolution_ctor(Object* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = DAT_14309e3a8;
	apThis->ua8 = 0;
	apThis->u8 = 1;
	return apThis;
}
}   // namespace f4m_1428d8da0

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

// @f4 0x1428d8f90
// ImageSpaceEffectUpsampleDynamicResolution::UpdateParams   imagespaceeffectupsampledynamicresolution.cpp:48
namespace f4m_1428d8fa0 {
// src: PC_PDB_2019 0x1428d8fa0 (declaration types; members are read and written at byte offsets)

extern float DAT_143850cb8;
extern float DAT_143850cbc;
extern uint32_t DAT_14384fd50;
extern uint32_t DAT_14384fd54;
void ImageSpaceShaderParam_SetPixelConstant(uint8_t*, int32_t, float, float, float, float);

bool ImageSpaceEffectUpsampleDynamicResolution_UpdateParams(uint8_t* self, uint8_t* a1)
{
    ImageSpaceShaderParam_SetPixelConstant((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x30)), 0, DAT_143850cb8, DAT_143850cbc, ((float)(int64_t)((uint32_t)(int64_t)((float)(int64_t)DAT_14384fd50 * DAT_143850cb8) - 1) / (float)(int64_t)DAT_14384fd50), ((float)(int64_t)((uint32_t)(int64_t)((float)(int64_t)DAT_14384fd54 * DAT_143850cbc) - 1) / (float)(int64_t)DAT_14384fd54));
    return true;
}
}   // namespace f4m_1428d8fa0

// @f4 0x1428d9020
// ImageSpaceEffectUpsampleDynamicResolution::IsActive   imagespaceeffectupsampledynamicresolution.cpp:98
namespace f4m_1428d9030 {
class ImageSpaceEffectUpsampleDynamicResolution;

bool ImageSpaceEffectUpsampleDynamicResolution_IsActive(const ImageSpaceEffectUpsampleDynamicResolution*)
{
    return false;
}
}   // namespace f4m_1428d9030

// @f4 0x1428d9100
// ImageSpaceEffectUpsampleDynamicResolution::`scalar deleting destructor'
namespace f4m_1428d9110 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectUpsampleDynamicResolution_dtor(void*, int);

void* ImageSpaceEffectUpsampleDynamicResolution_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceEffectUpsampleDynamicResolution_dtor(apArg1, apArg2);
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
}   // namespace f4m_1428d9110
