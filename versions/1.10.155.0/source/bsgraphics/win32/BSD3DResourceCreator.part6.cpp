#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <d3d11.h>
#include <string.h>

// @f4 0x141d4db30
// BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::AllocateBlock   bsd3dresourcecreator.cpp:448
namespace f4m_141d4db40 {
struct StoreBlock;
// src: PC_PDB_2019 RBTNode, Mathisto layout drop edec9b8
struct RBTNode
{
    StoreBlock* pLeft;
    StoreBlock* pRight;
    StoreBlock** ppRoot;
    unsigned __int64 uiParentAndBlack;
};
// src: PC_PDB_2019 StoreBlock, Mathisto layout drop edec9b8
struct StoreBlock
{
    RBTNode Addr, Free;
    StoreBlock* pLeft;
    StoreBlock* pRight;
    unsigned int Address, Size;
    unsigned int size() const { return Size & 0x1fffffffu; }
    unsigned int kind() const { return Size & 0x20000000u; }
};
namespace BSD3DResourceCreator { namespace BufferAllocator { class D3DBufferHeap; } }
extern StoreBlock* BufferAllocator_D3DBufferHeap_FindBestBlock(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, unsigned int, unsigned int, unsigned int);
extern void BufferAllocator_D3DBufferHeap_RemoveFreeBlock(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, StoreBlock*);
extern StoreBlock* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(void*);
extern void BufferAllocator_D3DBufferHeap_InsertFreeBlock(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, StoreBlock*);
extern void BSTIntrusiveRBTree_Insert(StoreBlock**, StoreBlock*, StoreBlock**);
namespace BSD3DResourceCreator { namespace BufferAllocator {
class D3DBufferHeap
{
    StoreBlock* pSmallBlockA[16];
    unsigned int SmallBlockFreeeCountA[16], SmallBlockMaxFreeCountA[16];
    void* pStoreBlockAllocator;
    StoreBlock* pFreeList;
    StoreBlock* pActiveList;
    StoreBlock* pLastBlock;
    void* pBuffer;
    unsigned int TotalFree, TotalAllocated;
    StoreBlock* AllocateBlock(unsigned __int64 aSize, unsigned int aAlignment);
};
// src: PC_PDB_2019 0x141d4db40
StoreBlock* D3DBufferHeap::AllocateBlock(unsigned __int64 aSize, unsigned int aAlignment)
{
    const unsigned int alignment = (aAlignment + 255) & ~255u;
    const unsigned int size = (static_cast<unsigned int>(aSize) + 255) & ~255u;
    const unsigned int mask = 0u - alignment;
    const unsigned int extra = alignment - 1;
    StoreBlock* block = BufferAllocator_D3DBufferHeap_FindBestBlock(this, mask, extra, size);
    if (block)
    {
        const unsigned int offset = (block->Address + extra) & mask;
        const unsigned int kind = block->kind();
        unsigned int remaining = block->size();
        const unsigned int leading = offset - block->Address;
        BufferAllocator_D3DBufferHeap_RemoveFreeBlock(this, block);
        StoreBlock* hint;
        if (leading)
        {
            StoreBlock* aligned = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(pStoreBlockAllocator);
            block->Size = leading;
            BufferAllocator_D3DBufferHeap_InsertFreeBlock(this, block);
            remaining -= leading;
            aligned->Address = offset;
            aligned->Size = kind | remaining;
            BSTIntrusiveRBTree_Insert(&pActiveList, aligned, &hint);
            if (aligned->Address > pLastBlock->Address) pLastBlock = aligned;
            block = aligned;
        }
        if (remaining > size)
        {
            StoreBlock* tail = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(pStoreBlockAllocator);
            tail->Address = offset + size;
            remaining -= size;
            tail->Size = kind | remaining;
            BSTIntrusiveRBTree_Insert(&pActiveList, tail, &hint);
            if (tail->Address > pLastBlock->Address) pLastBlock = tail;
            BufferAllocator_D3DBufferHeap_InsertFreeBlock(this, tail);
        }
        block->Size = size | 0x80000000u;
        TotalAllocated += size;
        TotalFree -= size;
    }
    return block;
}
} }
}   // namespace f4m_141d4db40
