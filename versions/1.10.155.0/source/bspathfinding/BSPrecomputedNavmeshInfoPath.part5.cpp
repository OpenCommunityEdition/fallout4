#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x1425171c0
// BSPrecomputedNavmeshInfoPathMap::INavmeshInfoVisitor::`scalar deleting destructor'
namespace f4m_1425171d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030e08[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSPrecomputedNavmeshInfoPathMap_INavmeshInfoVisitor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143030e08;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425171d0
