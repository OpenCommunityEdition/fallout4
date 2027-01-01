#include "f4_common.h"
#include <string.h>

// @f4 0x1420502d0
// UIMessage::`scalar deleting destructor'
namespace f4m_1420502e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142eaeea0[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* UIMessage_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142eaeea0;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 8);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1420502e0
