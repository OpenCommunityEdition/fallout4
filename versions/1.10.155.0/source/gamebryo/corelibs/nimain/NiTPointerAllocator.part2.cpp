#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bb7440
// BSPointerAllocator::Allocate   nitpointerallocator.cpp:46
namespace f4m_141bb7450 {
uint64_t BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_145c0a1a0;

uint64_t BSPointerAllocator_Allocate(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = DAT_145c0a1a0;
    const uint64_t value2 = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(value1, arg2, arg3, arg4);
    *reinterpret_cast<uint64_t*>(value2) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(value2 + 0x10) = static_cast<uint64_t>(0);
    return value2;
}
}   // namespace f4m_141bb7450

// @f4 0x141bb7490
// BSPointerAllocator::_SDMInit   nitpointerallocator.cpp:64
namespace f4m_141bb74a0 {
extern int DAT_1438cce00;
extern int DAT_145c0a1e8;
extern unsigned char DAT_142e170c0[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1438ccdb0;
extern void* DAT_145c0a1a0;
extern void* allocInstance;
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(void*, void*, int, int);

void* BSPointerAllocator_SDMInit()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    BSSmallBlockAllocatorUtil_UserPoolBase_ctor(&allocInstance, DAT_1438ccdb0, 0 + 0x18, 0);
    DAT_145c0a1e8 = 0;
    allocInstance = DAT_142e170c0;
    DAT_145c0a1a0 = &allocInstance;
    return DAT_142e170c0;
}
}   // namespace f4m_141bb74a0

// @f4 0x141bb7500
// BSPointerAllocator::_SDMShutdown   nitpointerallocator.cpp:71
namespace f4m_141bb7510 {
class DispatchSlots141bb7510 {
public:

    virtual uint64_t Invoke(uint32_t, uint64_t, uint64_t) = 0;
};

extern uint64_t DAT_145c0a1a0;

uint64_t BSPointerAllocator_SDMShutdown(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = DAT_145c0a1a0;
    const uint64_t value2 = reinterpret_cast<DispatchSlots141bb7510*>(value1)->Invoke(0, arg3, arg4);
    DAT_145c0a1a0 = 0;
    return value2;
}
}   // namespace f4m_141bb7510

// @f4 0x141bb77b0
// BSSmallBlockAllocatorUtil::ExternalAllocHelper<`anonymous namespace'::BSPointerAllocatorPageAllocator>::ExternalDealloc   bssmallblockallocator.h:165
namespace f4m_141bb77c0 {
// BSSmallBlockAllocatorUtil::ExternalAllocHelper<`anonymous namespace'::BSPointerAllocatorPageAllocator>::ExternalDealloc
// src: PC_PDB_2019 0x141bb77c0
void NiFree(void* apMem);

namespace BSSmallBlockAllocatorUtil {

struct BlockPage
{
    char* QBlockStartAddressExternal();
    BlockPage* pPrev;
    BlockPage* pNext; // +0x08
};

struct Pool
{
    bool DeallocateToPage(BlockPage* apPage, void* apPtr);
    void RemovePage(BlockPage* apPage);
    BlockPage* pPageList; // +0x00
    char pad08[0x18];
};

template <class PageAllocator> class ExternalAllocHelper
{
public:
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

}

namespace {
class BSPointerAllocatorPageAllocator {};
}

template <>
bool BSSmallBlockAllocatorUtil::ExternalAllocHelper<BSPointerAllocatorPageAllocator>::ExternalDealloc(void* apPtr, Pool& arPool)
{
    BlockPage* pFirst = arPool.pPageList;
    if (pFirst)
    {
        BlockPage* pPage = pFirst;
        do
        {
            char* pStart = pPage->QBlockStartAddressExternal();
            if (apPtr >= pStart && apPtr < pStart + 0x2000)
            {
                if (arPool.DeallocateToPage(pPage, apPtr))
                {
                    arPool.RemovePage(pPage);
                    NiFree(pPage->QBlockStartAddressExternal());
                }
                return true;
            }
            pPage = pPage->pNext;
        } while (pPage != pFirst);
        return false;
    }
    return false;
}
}   // namespace f4m_141bb77c0

// @f4 0x142aef390
// `dynamic initializer for 'NiTAbstractPoolAllocator<unsigned __int64>::ms_kSpinLock''   nitpointerallocator.cpp:23
namespace f4m_142aef3a0 {
extern uint32_t DAT_145c0a1ac;

void init_ms_kSpinLock()
{
    DAT_145c0a1ac = 0;
}
}   // namespace f4m_142aef3a0
