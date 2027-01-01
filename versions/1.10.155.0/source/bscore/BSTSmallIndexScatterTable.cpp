#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141b16940
// BSTSmallIndexScatterTableUtil::RoundUp   bstsmallindexscattertable.cpp:79
namespace f4m_141b16950 {
// Rounds value up to the next power of two (a power of two is returned unchanged).  src: reasoned name
unsigned int RoundUpToPowerOfTwo(unsigned int value)
{
    --value;
    value |= value >> 1;
    value |= value >> 2;
    value |= value >> 4;
    value |= value >> 8;
    value |= value >> 16;
    return value + 1;
}
}   // namespace f4m_141b16950

// @f4 0x141b16970
// BSTSmallIndexScatterTableUtil::InitializeToUnoccupied   bstsmallindexscattertable.cpp:25
namespace f4m_141b16980 {
// Reasoned: fills a run of 32-bit values with -1.
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(uint32_t* values, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        values[i] = 0xFFFFFFFF;
}
}   // namespace f4m_141b16980

// @f4 0x141b169a0
// BSTSmallIndexScatterTableUtil::ResizeTable   bstsmallindexscattertable.cpp:51
namespace f4m_141b169b0 {
// src: PC_PDB_2019 0x141b169b0
// BSTSmallIndexScatterTableUtil::ResizeTable: grow the index table to the next power of two (at least 2), or clear
// the existing one when it is already big enough. Returns the table's size.

extern char DAT_1438cc980[];          // MemoryManager singleton storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its init state (uiinitFence)
extern unsigned int BSTSmallIndexScatterTableUtil_uiInvalidTableA[];  // the shared empty table every new scatter table starts with

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned);

    static void Free(void* apMemory)
    {
        GetSingleton().Deallocate(apMemory, false);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

struct BSTSmallIndexScatterTableUtil
{
    static unsigned int* NewTable(unsigned int auiSize);
    static unsigned int ResizeTable(unsigned int*& arpTableA, unsigned int auiOldSize, unsigned int auiNewSize);
};

// Smallest power of two that is >= auiValue.
inline unsigned int NextPowerOfTwo(unsigned int auiValue)
{
    unsigned int uiValue = auiValue - 1;
    uiValue |= uiValue >> 1;
    uiValue |= uiValue >> 2;
    uiValue |= uiValue >> 4;
    uiValue |= uiValue >> 8;
    uiValue |= uiValue >> 16;
    return uiValue + 1;
}

unsigned int BSTSmallIndexScatterTableUtil::ResizeTable(unsigned int*& arpTableA, unsigned int auiOldSize,
    unsigned int auiNewSize)
{
    unsigned int uiSize = auiNewSize > 2 ? NextPowerOfTwo(auiNewSize) : 2;
    if (auiOldSize < uiSize) {
        unsigned int* pOldTable = arpTableA;
        arpTableA = NewTable(uiSize);
        if (pOldTable != BSTSmallIndexScatterTableUtil_uiInvalidTableA)
            MemoryManager::Free(pOldTable);
    } else if (arpTableA == BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        arpTableA = NewTable(uiSize);
    } else {
        unsigned int* pTable = arpTableA;
        for (unsigned int i = 0; i < auiOldSize; ++i)
            pTable[i] = 0xFFFFFFFF;
        uiSize = auiOldSize;
    }
    return uiSize;
}
}   // namespace f4m_141b169b0

// @f4 0x141b16aa0
// BSTSmallIndexScatterTableUtil::NewTable   bstsmallindexscattertable.cpp:38
namespace f4m_141b16ab0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

uint32_t* BSTSmallIndexScatterTableUtil_NewTable(uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    uint32_t* data = (uint32_t*)DAT_1438cc980.Allocate((uint64_t)count * sizeof(uint32_t), 0, false);
    for (uint32_t i = 0; i < count; ++i)
        data[i] = 0xffffffff;
    return data;
}
}   // namespace f4m_141b16ab0

// @f4 0x141b16b10
// BSTSmallIndexScatterTableUtil::DeleteTable   bstsmallindexscattertable.cpp:44
namespace f4m_141b16b20 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" char BSTSmallIndexScatterTableUtil_uiInvalidTableA;

extern "C" void BSTSmallIndexScatterTableUtil_DeleteTable(void* self)
{
    if (self == &BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        return;
    }
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, self, false);
}
}   // namespace f4m_141b16b20
