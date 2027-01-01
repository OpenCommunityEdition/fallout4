#include "f4_common.h"
#include <atomic>
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141c278b0
// NiBlendAccumTransformInterpolator::CopyMembers   niblendaccumtransforminterpolator.cpp:629
namespace f4m_141c278c0 {
// NiBlendAccumTransformInterpolator_CopyMembers: NiBlendAccumTransformInterpolator::CopyMembers  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void NiBlendInterpolator_CopyMembers(void* thisObj, void* destObj, void* cloning);
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initState);
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int alignment, bool clear);
void NiBlendAccumTransformInterpolator_AccumArrayItem_ctor(void* item);
void NiBlendAccumTransformInterpolator_AccumArrayItem_op_assign(void* destItem, const void* srcItem);

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2u)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0u, false);
}

struct NiPoint3
{
    float x, y, z;
};

struct NiQuaternion
{
    float w, x, y, z;
};

struct NiQuatTransform
{
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

struct AccumArrayItem
{
    unsigned char unused[0x80];
};

struct NiBlendAccumTransformInterpolator
{
    unsigned char pad0[0x19];
    unsigned char m_ucArraySize;
    unsigned char pad1[0x2e];
    NiQuatTransform m_kAccumulatedTransformValue;
    AccumArrayItem* m_pkAccumArray;

    void NiBlendAccumTransformInterpolator_CopyMembers(NiBlendAccumTransformInterpolator* destObj, void* cloning);
};

void NiBlendAccumTransformInterpolator::NiBlendAccumTransformInterpolator_CopyMembers(
    NiBlendAccumTransformInterpolator* destObj, void* cloning)
{
    NiBlendInterpolator_CopyMembers(this, destObj, cloning);

    int arraySize = m_ucArraySize;
    AccumArrayItem* newArray = new AccumArrayItem[arraySize];

    if (newArray)
    {
        AccumArrayItem* item = newArray;
        for (int i = arraySize - 1; i >= 0; --i)
            NiBlendAccumTransformInterpolator_AccumArrayItem_ctor(item++);
    }
    else
    {
        newArray = nullptr;
    }
    destObj->m_pkAccumArray = newArray;

    for (unsigned char i = 0; i < m_ucArraySize; ++i)
        NiBlendAccumTransformInterpolator_AccumArrayItem_op_assign(&destObj->m_pkAccumArray[i], &m_pkAccumArray[i]);

    NiQuatTransform& src = m_kAccumulatedTransformValue;
    NiQuatTransform& dst = destObj->m_kAccumulatedTransformValue;
    dst.m_kTranslate.x = src.m_kTranslate.x;
    dst.m_kTranslate.y = src.m_kTranslate.y;
    dst.m_kTranslate.z = src.m_kTranslate.z;
    dst.m_kRotate.w = src.m_kRotate.w;
    dst.m_kRotate.x = src.m_kRotate.x;
    dst.m_kRotate.y = src.m_kRotate.y;
    dst.m_kRotate.z = src.m_kRotate.z;
    dst.m_fScale = src.m_fScale;
}
}   // namespace f4m_141c278c0

// @f4 0x142af0f50
// `dynamic initializer for 'NiBlendAccumTransformInterpolator::ms_RTTI''   niblendaccumtransforminterpolator.cpp:20
namespace f4m_142af0f60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendAccumTransformInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendAccumTransformInterpolator type by name.  src: STRING "NiBlendAccumTransformInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendAccumTransformInterpolator_ms_RTTI, "NiBlendAccumTransformInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace f4m_142af0f60
