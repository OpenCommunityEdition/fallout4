#include "f4_common.h"
#include "MemoryManager.h"
#include <utility>
#include <windows.h>
#include <intrin.h>

// @f4 0x141b47fa0
// BSStreamer::ScrapAllocator::Free   bsbasicstreamer.cpp:43
namespace f4m_141b47fb0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* self, void* ptr);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_141b47fb0 {
    void* ptr;
};

extern "C" void BSStreamer_ScrapAllocator_Free(Cls_141b47fb0* self)
{
    if (self->ptr == nullptr) {
        return;
    }
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* p = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(p, self->ptr);
}
}   // namespace f4m_141b47fb0
