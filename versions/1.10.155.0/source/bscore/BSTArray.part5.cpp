#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <cctype>
#include <ctype.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <stddef.h>

// @f4 0x141b10d00
// BSTArrayBase::MoveItems   bstarray.cpp:514
namespace f4m_141b10d10 {
void BSTArrayBase_MoveItems(uint64_t arg1, uint64_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
    static_cast<uint32_t>(memmove_s(reinterpret_cast<void*>((static_cast<uint64_t>((arg6 * arg3)) + arg2)), static_cast<size_t>((arg5 * arg6)), reinterpret_cast<const void*>((static_cast<uint64_t>((arg4 * arg6)) + arg2)), static_cast<size_t>((arg5 * arg6))));
    return;
}
}   // namespace f4m_141b10d10

// @f4 0x141b10f30
// BSTArrayBase::SetAllocSize   bstarray.cpp:646
namespace f4m_141b10f40 {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* apArray, BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiAllocSize, uint32_t auiNewAllocSize, uint32_t auiElemSize)
{
    bool bResult = true;
    uint32_t uiSize = apArray->size;
    if (auiNewAllocSize < uiSize)
    {
        auiNewAllocSize = uiSize;
    }

    if (auiNewAllocSize != auiAllocSize)
    {
        if (auiNewAllocSize == 0)
        {
            arFunctor.Deallocate();
        }
        else if (auiNewAllocSize > auiAllocSize)
        {
            if (auiAllocSize == 0)
            {
                bResult = arFunctor.Allocate(auiNewAllocSize, auiElemSize);
            }
            else
            {
                bResult = arFunctor.Reallocate(auiNewAllocSize, uiSize, 0, 0, auiElemSize);
            }
        }
    }

    return bResult;
}
}   // namespace f4m_141b10f40

// @f4 0x141b10fe0
// BSTArrayHeapAllocator::Allocate   bstarray.cpp:43
namespace f4m_141b10ff0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t count, uint32_t itemSize, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141b10ff0 {
    void* data;
    uint32_t capacity;
};

extern "C" bool BSTArrayHeapAllocator_Allocate(Cls_141b10ff0* self, uint32_t count, uint32_t itemSize)
{
    uint32_t cap = 4;
    if (count > cap) {
        cap = count;
    }
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* ptr = MemoryManager_Allocate(&DAT_1438cc980, cap * itemSize, 0, false);
    self->data = ptr;
    if (ptr != nullptr) {
        self->capacity = cap;
    }
    return ptr != nullptr;
}
}   // namespace f4m_141b10ff0

// @f4 0x141b111e0
// BSTArrayHeapAllocator::Deallocate   bstarray.cpp:130
namespace f4m_141b111f0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator)
{
    void* data = allocator->data;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, data, false);
    allocator->data = 0;
    allocator->capacity = 0;
}
}   // namespace f4m_141b111f0

// @f4 0x141b11250
// BSTArrayInternal::SwapElements   bstarray.cpp:160
namespace f4m_141b11260 {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void*, size_t, const void*, size_t);

void BSTArrayInternal_SwapElements(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	memmove_s((void*)auiArg2, (unsigned int)auiArg3, (const void*)auiArg0, (unsigned int)auiArg3);
	memmove_s((void*)auiArg0, (unsigned int)auiArg3, (const void*)auiArg1, (unsigned int)auiArg3);
	memmove_s((void*)auiArg1, (unsigned int)auiArg3, (const void*)auiArg2, (unsigned int)auiArg3);
}
}   // namespace f4m_141b11260

// @f4 0x141b11500
// BSTAlignedHeapArrayAllocatorBase::Allocate   bstarray.cpp:284
namespace f4m_141b11510 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint32_t, uint64_t, uint8_t);

bool BSTAlignedHeapArrayAllocatorBase_Allocate(int64_t *argument1,uint8_t argument2,uint32_t argument3,int argument4)

{
  int64_t value1;
  uint32_t value2;
  
  value2 = 4;
  if (4 < argument3) {
    value2 = argument3;
  }
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  value1 = MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint32_t)(value2 * argument4),(uint64_t)(argument2),(uint8_t)(1));
  *argument1 = value1;
  if (value1 != 0) {
    *(uint32_t *)(argument1 + 1) = value2;
  }
  return value1 != 0;
}
}   // namespace f4m_141b11510

// @f4 0x141b11590
// BSTAlignedHeapArrayAllocatorBase::Reallocate   bstarray.cpp:307
namespace f4m_141b115a0 {
class MemoryManager {
public:
    void* Allocate(size_t aeSize, unsigned int aeAlignment, bool abAligned);
    void Deallocate(void* apMem, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apInitState);
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

struct MemoryManagerAccess : MemoryManager {
    static __forceinline void Init() { UpdateInitState(DAT_1438cc980, &DAT_1438cce00); }
};

static __forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManagerAccess::Init();
    }
    return *(MemoryManager*)DAT_1438cc980;
}

class BSTAlignedHeapArrayAllocatorBase {
public:
    bool Reallocate(unsigned char aucAlignment, unsigned int aiMinNewSizeInItems, unsigned int aiFrontCopyCount,
                    unsigned int aiShiftCount, unsigned int aiBackCopyCount, unsigned int aiElemSize);

    void* pBuffer;
    unsigned int iAllocSize;
};

// src: PC_PDB_2019 0x141b115a0
bool BSTAlignedHeapArrayAllocatorBase::Reallocate(unsigned char aucAlignment, unsigned int aiMinNewSizeInItems,
                                                   unsigned int aiFrontCopyCount, unsigned int aiShiftCount,
                                                   unsigned int aiBackCopyCount, unsigned int aiElemSize)
{
    unsigned int iNewSize = aiMinNewSizeInItems;
    if (iAllocSize * 2 > iNewSize)
        iNewSize = iAllocSize * 2;

    bool bSuccess;
    if (!pBuffer) {
        unsigned int iInitialSize = 4;
        if (iNewSize > iInitialSize)
            iInitialSize = iNewSize;
        pBuffer = GetMemoryManager().Allocate(iInitialSize * aiElemSize, aucAlignment, true);
        if (pBuffer)
            iAllocSize = iInitialSize;
        bSuccess = pBuffer != 0;
    } else {
        char* pNewBuffer = (char*)GetMemoryManager().Allocate(iNewSize * aiElemSize, aucAlignment, true);
        bSuccess = pNewBuffer != 0;
        if (bSuccess) {
            if (aiFrontCopyCount)
                memmove_s(pNewBuffer, aiFrontCopyCount * aiElemSize, pBuffer, aiFrontCopyCount * aiElemSize);
            if (aiBackCopyCount)
                memmove_s(pNewBuffer + (aiFrontCopyCount + aiShiftCount) * aiElemSize, aiBackCopyCount * aiElemSize,
                          (char*)pBuffer + aiFrontCopyCount * aiElemSize, aiBackCopyCount * aiElemSize);
            void* pOldBuffer = pBuffer;
            if (pOldBuffer)
                GetMemoryManager().Deallocate(pOldBuffer, true);
            pBuffer = pNewBuffer;
            iAllocSize = iNewSize;
        }
    }
    return bSuccess;
}
}   // namespace f4m_141b115a0

// @f4 0x141b11710
// BSTAlignedHeapArrayAllocatorBase::Deallocate   bstarray.cpp:365
namespace f4m_141b11720 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void BSTAlignedHeapArrayAllocatorBase_Deallocate(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, true);
	apThis->u0 = 0;
	apThis->u8 = 0;
	return;
	}
	apThis->u0 = 0;
	apThis->u8 = 0;
}
}   // namespace f4m_141b11720

// @f4 0x141b11840
// BSTAlignedScrapArrayAllocatorBase::Reallocate   bstarray.cpp:419
namespace f4m_141b11850 {
extern "C" {
__declspec(dllimport) int __cdecl memmove_s(void* dest, size_t numberOfElements, const void* src, size_t count);
void* ScrapHeap_Allocate(void*, size_t, size_t);
void ScrapHeap_Deallocate(void*, void*);
}

struct ScrapAlloc {
    void* heap;
    void* data;
    uint32_t capacity;
};

extern "C" bool BSTAlignedScrapArrayAllocatorBase_Reallocate(ScrapAlloc* self, uint8_t align, uint32_t minCap, uint32_t frontCount, uint32_t gapCount, uint32_t backCount, uint32_t elemSize) {
    uint32_t doubled = 2 * self->capacity;
    uint32_t newCap = (doubled > minCap) ? doubled : minCap;
    bool result;

    if (!self->data) {
        uint32_t allocCap = (newCap > 4) ? newCap : 4;
        self->data = ScrapHeap_Allocate(self->heap, allocCap * elemSize, align);
        if (self->data) {
            self->capacity = allocCap;
        }
        result = (self->data != 0);
    } else {
        void* newData = ScrapHeap_Allocate(self->heap, newCap * elemSize, align);
        result = (newData != 0);
        if (result) {
            if (frontCount) {
                uint32_t bytes = frontCount * elemSize;
                memmove_s(newData, bytes, self->data, bytes);
            }
            if (backCount) {
                uint32_t bytes = backCount * elemSize;
                memmove_s((char*)newData + (frontCount + gapCount) * elemSize, bytes, (char*)self->data + frontCount * elemSize, bytes);
            }
            ScrapHeap_Deallocate(self->heap, self->data);
            self->data = newData;
            self->capacity = newCap;
        }
    }
    return result;
}
}   // namespace f4m_141b11850
