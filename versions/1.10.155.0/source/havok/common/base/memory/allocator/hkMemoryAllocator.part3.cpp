#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14174c970
// hkMemoryAllocator::~hkMemoryAllocator   hkmemoryallocator.cpp:19
namespace f4m_14174c980 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dbce88[];

void* hkMemoryAllocator_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dbce88;
    return DAT_142dbce88;
}
}   // namespace f4m_14174c980

// @f4 0x14174c990
// hkMemoryAllocator::bufAlloc   hkmemoryallocator.cpp:23
namespace f4m_14174c9a0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1(int);
};

struct Object2
{
    int m0; // +0x0
};


void hkMemoryAllocator_bufAlloc(Object* apArg1, Object2* apArg2)
{
    apArg1->vf1(apArg2->m0);
}
}   // namespace f4m_14174c9a0

// @f4 0x14174c9b0
// hkMemoryAllocator::bufRealloc   hkmemoryallocator.cpp:31
namespace f4m_14174c9c0 {
namespace hkMemUtil
{
    void memCpy(void* dst, const void* src, int nbytes);
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

// src: PC_PDB_2019 0x14174c9c0
void* hkMemoryAllocator::bufRealloc(void* pold, int oldNumBytes, int& reqBytesInOut)
{
    void* pnew = bufAlloc(reqBytesInOut);
    if (pnew)
    {
        int n = oldNumBytes < reqBytesInOut ? oldNumBytes : reqBytesInOut;
        hkMemUtil::memCpy(pnew, pold, n);
    }
    bufFree(pold, oldNumBytes);
    return pnew;
}
}   // namespace f4m_14174c9c0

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
