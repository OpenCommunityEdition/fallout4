#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <string.h>
#include <new>
#include <random>
#include <utility>

// @f4 0x141b11990
// BSTSmallArrayHeapAllocatorCore::Allocate   bstsmallarray.cpp:22
namespace f4m_141b119a0 {
class BSTSmallArrayHeapAllocatorCore
{
public:
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        void* pHeapBuffer;
        char cInternalBuffer[8];
    } Buffer;
};

// src: PC_PDB_2019 0x141b119a0
bool BSTSmallArrayHeapAllocatorCore::Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize)
{
    bool bResult = true;
    if (auiMinNewSize * auiElemSize <= auiActualInternalBufferSize)
    {
        uiAllocSize = auiActualInternalBufferSize / auiElemSize;
    }
    else
    {
        unsigned int uiNewSize = (16 + auiElemSize - 1) / auiElemSize;
        if (auiMinNewSize > uiNewSize)
            uiNewSize = auiMinNewSize;
        const unsigned int uiBytes = uiNewSize * auiElemSize;
        void* pBuffer = MemoryManager::Instance().Allocate(uiBytes, 0, false);
        Buffer.pHeapBuffer = pBuffer;
        if (pBuffer)
        {
            uiAllocSize = uiNewSize;
            uiUsingInternalBuffer = 0;
        }
        else
        {
            bResult = false;
        }
    }
    return bResult;
}
}   // namespace f4m_141b119a0

// @f4 0x141b11a50
// BSTSmallArrayHeapAllocatorCore::Reallocate   bstsmallarray.cpp:69
namespace f4m_141b11a60 {
void ourFree(void* memory);

// src: PC_PDB_2019 (BSCore/BSTSmallArray.cpp)
class BSTSmallArrayHeapAllocatorCore
{
public:
    bool Allocate(unsigned int auiMinNewSizeInItems, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);
    bool Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount, unsigned int auiBackCopyCount, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char cInternal[8];
        void* pExternal;
    } Buffer;
};

// src: PC_PDB_2019 0x141b11a60
bool BSTSmallArrayHeapAllocatorCore::Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount, unsigned int auiBackCopyCount, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize)
{
    if (!uiAllocSize)
        return Allocate(auiMinNewSizeInItems, auiElemSize, auiActualInternalBufferSize);

    char* pOldBuffer = reinterpret_cast<char*>(&Buffer);
    if (!uiUsingInternalBuffer)
        pOldBuffer = static_cast<char*>(Buffer.pExternal);

    char* pNewBuffer;
    if (auiMinNewSizeInItems * auiElemSize <= auiActualInternalBufferSize)
    {
        pNewBuffer = reinterpret_cast<char*>(&Buffer);
        uiAllocSize = auiActualInternalBufferSize / auiElemSize;
        uiUsingInternalBuffer = 1;
    }
    else
    {
        unsigned int uiNewSize = (auiElemSize + 15) / auiElemSize;
        unsigned int uiMinSize = auiMinNewSizeInItems > uiNewSize ? auiMinNewSizeInItems : uiNewSize;
        uiNewSize = uiMinSize > uiAllocSize * 2 ? uiMinSize : uiAllocSize * 2;
        pNewBuffer = static_cast<char*>(MemoryManager::Instance().Allocate(uiNewSize * auiElemSize, 0, false));
        if (!pNewBuffer)
            return false;
        uiAllocSize = uiNewSize;
        uiUsingInternalBuffer = 0;
    }

    if (auiFrontCopyCount && pOldBuffer != pNewBuffer)
    {
        unsigned int uiFrontBytes = auiElemSize * auiFrontCopyCount;
        memmove_s(pNewBuffer, uiFrontBytes, pOldBuffer, uiFrontBytes);
    }
    if (auiBackCopyCount && (pOldBuffer != pNewBuffer || auiShiftCount))
    {
        unsigned int uiBackBytes = auiElemSize * auiBackCopyCount;
        memmove_s(pNewBuffer + auiElemSize * (auiFrontCopyCount + auiShiftCount), uiBackBytes,
                  pOldBuffer + auiElemSize * auiFrontCopyCount, uiBackBytes);
    }

    // Q14: split the external-pointer update across both free/no-free paths with explicit returns
    char* pInternalBuffer = reinterpret_cast<char*>(&Buffer);
    if (pOldBuffer != pInternalBuffer)
    {
        ourFree(pOldBuffer);
        if (pNewBuffer != pInternalBuffer)
        {
            Buffer.pExternal = pNewBuffer;
            return true;
        }
        return true;
    }
    else if (pNewBuffer != pInternalBuffer)
    {
        Buffer.pExternal = pNewBuffer;
        return true;
    }
    return true;
}
}   // namespace f4m_141b11a60

// @f4 0x141b11bd0
// BSTSmallArrayHeapAllocatorCore::Deallocate   bstsmallarray.cpp:157
namespace f4m_141b11be0 {
struct Object;

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* apThis)
{
	if (!(apThis->u0 & 0x80000000))
	{
	unsigned __int64 v0 = apThis->u8;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u0 = 0x80000000;
	return;
	}
	apThis->u0 = 0x80000000;
}
}   // namespace f4m_141b11be0

// @f4 0x141b11c40
// BSTSmallArrayHeapAllocatorCore::Adopt   bstsmallarray.cpp:176
namespace f4m_141b11c50 {
struct InlineBuffer;

void ourFree_f(void* data);
void BSTSmallArrayHeapAllocatorCore_Reallocate(InlineBuffer* buffer, uint32_t count, size_t size, uint32_t alignment,
                   uint32_t options, uint32_t stride, uint32_t inlineCapacity);
void BSTSmallArrayHeapAllocatorCore_Deallocate(InlineBuffer* buffer);

struct InlineBuffer
{
    static const uint32_t usingInlineStorage = 0x80000000u;

    uint32_t capacityAndFlags;
    union
    {
        void* allocation;
        uint64_t inlineStorage;
    };

    void* Data() { return (capacityAndFlags & usingInlineStorage) ? &inlineStorage : allocation; }

    void BSTSmallArrayHeapAllocatorCore_Adopt(InlineBuffer& source, uint32_t count, uint32_t stride, uint32_t inlineCapacity);
};

void InlineBuffer::BSTSmallArrayHeapAllocatorCore_Adopt(InlineBuffer& source, uint32_t count, uint32_t stride, uint32_t inlineCapacity)
{
    if (!(source.capacityAndFlags & usingInlineStorage) && count * stride > inlineCapacity)
    {
        if (!(capacityAndFlags & usingInlineStorage))
            ourFree_f(allocation);
        capacityAndFlags = source.capacityAndFlags & ~usingInlineStorage;
        allocation = source.allocation;
        source.capacityAndFlags = usingInlineStorage;
    }
    else
    {
        BSTSmallArrayHeapAllocatorCore_Reallocate(this, count, 0, 0, 0, stride, inlineCapacity);
        memcpy(Data(), source.Data(), count * stride);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&source);
    }
}
}   // namespace f4m_141b11c50

// @f4 0x141b12520
// BSTSmallArray<float,3>::~BSTSmallArray<float,3>
namespace f4m_141b12530 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141b12530 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141b12530 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_141b12530 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_141b12530::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141b12530
