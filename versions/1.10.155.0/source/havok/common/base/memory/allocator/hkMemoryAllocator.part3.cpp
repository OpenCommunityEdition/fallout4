#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14174ca30
// hkMemoryAllocator::blockAllocBatch   hkmemoryallocator.cpp:42
namespace f4m_14174ca40 {
// src: PC_PDB_2019 0x14174ca40
// Allocates numPtrs blocks of blockSize bytes and stores them in ptrsOut.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize);
};

void hkMemoryAllocator::blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize)
{
    for (int i = 0; i < numPtrs; ++i)
    {
        ptrsOut[i] = blockAlloc(blockSize);
    }
}
}   // namespace f4m_14174ca40

// @f4 0x14174caa0
// hkMemoryAllocator::blockFreeBatch   hkmemoryallocator.cpp:49
namespace f4m_14174cab0 {
struct Receiver_14174cab0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* item, int value) = 0;
};

void hkMemoryAllocator_blockFreeBatch(Receiver_14174cab0* receiver, void** items, uint32_t count, int value)
{
    if ((int)count <= 0)
        return;

    void** cursor = items;
    size_t remaining = count;

    do {
        void* item = *cursor;
        if (item != 0)
            receiver->unk10(item, value);
        cursor += 1;
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_14174cab0
