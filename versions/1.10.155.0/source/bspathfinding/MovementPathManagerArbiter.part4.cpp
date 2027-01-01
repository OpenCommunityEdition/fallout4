#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <cstdint>
#include <new>
#include "BSSpinLock.h"
#include <atomic>
#include "MemoryManager.h"
#include "BSScrapArray.h"

// @f4 0x142501b30
// IMovementPathManagerDataTracker::`scalar deleting destructor'
namespace f4m_142501b40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030128[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* IMovementPathManagerDataTracker_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143030128;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142501b40

// @f4 0x142501e40
// MovementPathManagerNullTracker::`scalar deleting destructor'
namespace f4m_142501e50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030128[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MovementPathManagerNullTracker_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143030128;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142501e50

// @f4 0x142c02770
// `BSTSingletonImplicit<MovementPathManagerNullTracker>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142c02780 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_143030128;
extern void* DAT_146594860;

void QInstance_10_destroy_instance_2()
{
    DAT_146594860 = &DAT_143030128;
}
}   // namespace f4m_142c02780
