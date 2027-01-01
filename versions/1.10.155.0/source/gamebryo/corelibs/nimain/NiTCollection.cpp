#include "f4_common.h"
#include <winsock2.h>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x142971b50
// NiBSScrapAdapter::AllocateFromBSScrap   nitcollection.cpp:18
namespace f4m_142971b60 {
// Allocates a block of the given size (8-byte aligned) from the current thread's heap, after making sure the memory
// manager is initialised; returns null when there is no heap.

struct ScrapHeap
{
	void* ScrapHeap_Allocate(uint64_t a_size, uint32_t a_alignment);
};

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	ScrapHeap* MemoryManager_GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void* NiBSScrapAdapter_AllocateFromBSScrap(uint32_t a_size)
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
	ScrapHeap* heap = DAT_1438cc980.MemoryManager_GetThreadScrapHeap();
	if (heap)
		return heap->ScrapHeap_Allocate(a_size, 8);
	return 0;
}
}   // namespace f4m_142971b60

// @f4 0x142971bb0
// NiBSScrapAdapter::DeallocateFromScrap   nitcollection.cpp:28
namespace f4m_142971bc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ScrapHeap_Deallocate(void*, void*);

void NiBSScrapAdapter_DeallocateFromScrap(void* object)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    if (object != 0) {
        if (result != 0) {
            ScrapHeap_Deallocate(result, object);
        }
    }
}
}   // namespace f4m_142971bc0
