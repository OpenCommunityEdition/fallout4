#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <cstdint>
#include <string.h>

// @f4 0x140ba7c60
// BSTSmartPointer<ExtraDataList const ,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140ba7c70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void ExtraDataList_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void** BSTSmartPointer_op_assign(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            ExtraDataList_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_140ba7c70
