#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <cstdint>

// @f4 0x1407cd1a0
// BSTLocklessQueue::ObjMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSReso
namespace f4m_1407cd1b0 {
// The callee initializes the object in place; this wrapper forwards it and returns the same object.
void BSTLocklessQueue_ObjQueueBase_ctor(void* self);

// src: reasoned name — forwards initialization to the callee and returns the same object.
void* InitAndReturnSelf(void* self) {
    BSTLocklessQueue_ObjQueueBase_ctor(self);
    return self;
}
}   // namespace f4m_1407cd1b0
