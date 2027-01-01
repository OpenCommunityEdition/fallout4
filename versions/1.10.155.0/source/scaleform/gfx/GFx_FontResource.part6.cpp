#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <Windows.h>
#include <string.h>
#include <stdlib.h>

// @f4 0x1423071b0
// Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,261,Scaleform::ArrayDefaultPolicy>::~ArrayLH<Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>,261,Scaleform::ArrayDefaultPolicy>
namespace f4m_1423071c0 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray_1423071c0(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace f4m_1423071c0

// @f4 0x14230c230
// Scaleform::GFx::LoadProcess::IsLoadingFontShapes   gfx_loadprocess.h:254
namespace f4m_14230c240 {
// Always true (a trivial override).
bool GFx_LoadProcess_IsLoadingFontShapes()
{
    return true;
}
}   // namespace f4m_14230c240
