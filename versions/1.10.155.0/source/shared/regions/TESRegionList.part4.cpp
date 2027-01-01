#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <new>
#include "TESForm.h"
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>

// @f4 0x140292fb0
// TESRegionList::`scalar deleting destructor'
namespace f4m_140292fc0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESRegionList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESRegionList_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESRegionList_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140292fc0
