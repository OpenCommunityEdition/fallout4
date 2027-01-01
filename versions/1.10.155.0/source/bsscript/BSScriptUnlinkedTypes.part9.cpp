#include "f4_common.h"
#include <algorithm>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1427929f0
// BSScript::UnlinkedTypes::InstructionStream::InstructionFunctor::`scalar deleting destructor'
namespace f4m_142792a00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430820e8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* InstructionStream_InstructionFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_1430820e8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142792a00
