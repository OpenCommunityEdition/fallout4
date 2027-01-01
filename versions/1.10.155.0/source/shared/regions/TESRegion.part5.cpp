#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14028c1c0
// TESDataHandler::GetRegionDataManager   tesdatahandler.h:666
namespace f4m_14028c1d0 {
struct Obj {
    char m_pad_0x0[0x1018];
    void* m_value;
};

void* TESDataHandler_GetRegionDataManager(Obj* self) { return self->m_value; }
}   // namespace f4m_14028c1d0
