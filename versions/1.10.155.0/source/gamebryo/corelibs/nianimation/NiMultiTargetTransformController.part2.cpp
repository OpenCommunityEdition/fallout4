#include "f4_common.h"
#include "NiObject.h"
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x141c1cf90
// NiMultiTargetTransformController::AllocateStorage   nimultitargettransformcontroller.cpp:162
namespace f4m_141c1cfa0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void*, uint32_t*);
void* MemoryManager_Allocate(void*, size_t, uint32_t, uint32_t);
void NiBlendTransformInterpolator_ctor(void*);
void* NiMalloc(size_t);

struct BlendTransform
{
    uint64_t mVtable;
    long mRefCount;
    uint8_t padC[0x3C];

    BlendTransform()
    {
        NiBlendTransformInterpolator_ctor(this);
    }
    ~BlendTransform() {}

    static void* operator new[](size_t aSize)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Allocate(DAT_1438cc980, aSize, 0, 0);
    }
};

struct NiMultiTargetTransformController
{
    uint8_t pad0[0x48];
    BlendTransform* mTransforms;
    void** mTargets;
    uint16_t mCount;

    void AllocateStorage(uint16_t usCount);
};

// src: PC_PDB_2019 0x141c1cfa0
void NiMultiTargetTransformController::AllocateStorage(uint16_t usCount)
{
    mCount = usCount;
    if (usCount != 0)
    {
        mTransforms = new BlendTransform[usCount];
        for (uint16_t i = 0; i < usCount; ++i)
        {
            _InterlockedIncrement(&mTransforms[i].mRefCount);
        }
        size_t bytes = (size_t)usCount * 8;
        mTargets = (void**)NiMalloc(bytes);
        memset(mTargets, 0, bytes);
    }
}
}   // namespace f4m_141c1cfa0
