#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "Setting.h"
#include <math.h>
#include <string.h>
#include <atomic>
#include "TESForm.h"
#include "BSSpinLock.h"

// @f4 0x140657370
// Sky::`scalar deleting destructor'
namespace f4m_140657380 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void Sky_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Sky_scalar_deleting_destructor(void* object, uint32_t flags)
{
    Sky_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140657380
