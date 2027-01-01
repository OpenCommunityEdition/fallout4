#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140108e70
// TESDataHandler::`scalar deleting destructor'
namespace f4m_140108e80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void TESDataHandler_dtor(void* object);

void* TESDataHandler_scalar_deleting_destructor(void* object, unsigned int flags)
{
    TESDataHandler_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108e80
