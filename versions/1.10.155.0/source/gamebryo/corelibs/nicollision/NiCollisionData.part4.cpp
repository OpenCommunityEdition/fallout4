#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "NiObject.h"

// @f4 0x141be04c0
// NiCollisionData::DestroyWorldVertices   nicollisiondata.cpp:462
namespace f4m_141be04d0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141be04d0 {
    uint8_t unk00[0x60];
    void* ptr60;
    uint8_t unk68[8];
    uint8_t b70;
};

extern "C" void NiCollisionData_DestroyWorldVertices(Cls_141be04d0* self)
{
    void* p = self->ptr60;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, p, false);
    self->ptr60 = nullptr;
    self->b70 = 0;
}
}   // namespace f4m_141be04d0
