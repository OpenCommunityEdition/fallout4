#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include <new>
#include <atomic>

// @f4 0x14026ad30
// NVFlex::PinnedArrayAllocator::Allocate   pinnedarrayallocator.cpp:25
namespace f4m_14026ad40 {
// The game's allocator (import thunk).  src: shared symbol map
extern "C" void* flexAlloc(int aSize);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;  // 0x00
    int m_i8;    // 0x08
};

// Allocates the element buffer and records its stride.
// src: reasoned name
bool NVFlex_PinnedArrayAllocator_Allocate(Self* self, int a2, int a3)
{
    self->m_p0 = flexAlloc(a2 * a3);
    if (self->m_p0 != NULL)
    {
        self->m_i8 = a2;
        return true;
    }
    return false;
}
}   // namespace f4m_14026ad40

// @f4 0x14026ad80
// NVFlex::PinnedArrayAllocator::Reallocate   pinnedarrayallocator.cpp:44
namespace f4m_14026ad90 {
extern "C" void* flexAlloc(unsigned int size);
extern "C" void flexFree(void* ptr);
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dest, size_t destSize, const void* src, size_t count);

namespace NVFlex
{

class PinnedArrayAllocator
{
public:
    bool Allocate(unsigned int aNewSize, unsigned int aElemSize)
    {
        bool success = false;
        pBuffer = flexAlloc(aNewSize * aElemSize);
        if (pBuffer != 0)
        {
            uiAllocSize = aNewSize;
            success = true;
        }
        return success;
    }

    bool Reallocate(
        unsigned int aMinNewSizeInItems,
        unsigned int aFrontCopyCount,
        unsigned int aShiftCount,
        unsigned int aBackCopyCount,
        unsigned int aElemSize);

    void* pBuffer;
    unsigned int uiAllocSize;
};

}

// src: PC_PDB_2019 0x14026ad90
bool NVFlex::PinnedArrayAllocator::Reallocate(
    unsigned int aMinNewSizeInItems,
    unsigned int aFrontCopyCount,
    unsigned int aShiftCount,
    unsigned int aBackCopyCount,
    unsigned int aElemSize)
{
    unsigned int newSize = aMinNewSizeInItems;
    unsigned int doubled = uiAllocSize * 2;
    if (doubled > aMinNewSizeInItems)
    {
        newSize = doubled;
    }

    bool success;
    if (pBuffer == 0)
    {
        success = Allocate(newSize, aElemSize);
    }
    else
    {
        void* newBuffer = flexAlloc(newSize * aElemSize);
        success = (newBuffer != 0);
        if (success)
        {
            if (aFrontCopyCount != 0)
            {
                unsigned int frontBytes = aFrontCopyCount * aElemSize;
                memmove_s(newBuffer, frontBytes, pBuffer, frontBytes);
            }
            if (aBackCopyCount != 0)
            {
                unsigned int backBytes = aBackCopyCount * aElemSize;
                unsigned int dstOffset = (aFrontCopyCount + aShiftCount) * aElemSize;
                unsigned int srcOffset = aFrontCopyCount * aElemSize;
                memmove_s(
                    static_cast<uint8_t*>(newBuffer) + dstOffset,
                    backBytes,
                    static_cast<uint8_t*>(pBuffer) + srcOffset,
                    backBytes);
            }
            flexFree(pBuffer);
            pBuffer = newBuffer;
            uiAllocSize = newSize;
        }
    }
    return success;
}
}   // namespace f4m_14026ad90

// @f4 0x14026ae80
// NVFlex::PinnedArrayAllocator::Deallocate   pinnedarrayallocator.cpp:105
namespace f4m_14026ae90 {
uint64_t flexFree_f(uint64_t);

uint32_t NVFlex_PinnedArrayAllocator_Deallocate(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        flexFree_f(value1);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    return 0;
}
}   // namespace f4m_14026ae90
