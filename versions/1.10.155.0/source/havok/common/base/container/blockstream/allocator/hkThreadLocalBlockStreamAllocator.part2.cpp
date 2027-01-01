#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141764da0
// hkThreadLocalBlockStreamAllocator::blockAlloc   hkthreadlocalblockstreamallocator.cpp:16
namespace f4m_141764db0 {
struct Object_141764db0
{
    virtual void unk00();                              
    virtual void unk08();                              
    virtual void unk10();                              
    virtual void unk18();                              
    virtual void unk20(void* objects, uint32_t count);  
};

struct ObjectPool_141764db0
{
    void* unk00;                            
    Object_141764db0* allocator;     
    int32_t count;                          
    void* objects[6];                       
};

void* hkThreadLocalBlockStreamAllocator_blockAlloc(ObjectPool_141764db0* pool)
{
    int32_t count = pool->count;
    if (count > 0)
    {
        --count;
        pool->count = count;
        return pool->objects[count];
    }
    pool->allocator->unk20(pool->objects, 6);
    pool->count = 5;
    return pool->objects[5];
}
}   // namespace f4m_141764db0

// @f4 0x141764df0
// hkThreadLocalBlockStreamAllocator::blockFree   hkthreadlocalblockstreamallocator.cpp:41
namespace f4m_141764e00 {
struct CallbackOwner_141764e00 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* items, uint32_t count);
};

struct ItemBatch_141764e00 {
    uint64_t unk00;                          
    CallbackOwner_141764e00* owner;          
    int32_t count;                           
    uint32_t unk14;                          
    void* items[8];                          
};

void hkThreadLocalBlockStreamAllocator_blockFree(ItemBatch_141764e00* batch, void* value)
{
    batch->items[batch->count++] = value;
    int32_t count = batch->count;
    if (count < 8)
        return;
    CallbackOwner_141764e00* owner = batch->owner;
    int32_t remaining = count - 6;
    owner->unk28(&batch->items[remaining], 6);
    batch->count = remaining;
}
}   // namespace f4m_141764e00

// @f4 0x141764e50
// hkThreadLocalBlockStreamAllocator::blockFreeBatch   hkthreadlocalblockstreamallocator.cpp:101
namespace f4m_141764e60 {
struct hkBlockStreamBase
{
    struct Block;
};

class hkBlockStreamAllocator
{
public:
    virtual void dummy00();
    virtual void dummy08();
    virtual void dummy10();
    virtual void dummy18();
    virtual void dummy20();
    virtual void blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks);
};

// src: PC_PDB_2019 0x141764e60
class hkThreadLocalBlockStreamAllocator
{
public:
    void blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks);

    int m_threadId;
    hkBlockStreamAllocator* m_blockStreamAllocator;
    int m_numFreeBlocks;
    hkBlockStreamBase::Block* m_freeBlocks[64];
};

void hkThreadLocalBlockStreamAllocator::blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks)
{
    if (nblocks >= 6)
    {
        m_blockStreamAllocator->blockFreeBatch(blocks, nblocks);
        return;
    }
    int numFree = m_numFreeBlocks;
    if (numFree + nblocks >= 8)
    {
        int n = numFree > 6 ? 6 : numFree;
        numFree -= n;
        m_blockStreamAllocator->blockFreeBatch(&m_freeBlocks[numFree], n);
        m_numFreeBlocks = numFree;
    }
    for (int i = 0; i < nblocks; i++)
        m_freeBlocks[m_numFreeBlocks + i] = blocks[i];
    m_numFreeBlocks += nblocks;
}
}   // namespace f4m_141764e60
