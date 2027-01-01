#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141764df0
// hkThreadLocalBlockStreamAllocator::blockFree   hkthreadlocalblockstreamallocator.cpp:41
namespace f4m_141764e00 {
struct CallbackOwner_141764e00 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* items, uint32_t count);
};

struct ItemBatch_141764e00 {
    uint64_t unk00;                          
    CallbackOwner_141764e00* owner;          
    int32_t count;                           
    uint32_t unk14;                          
    void* items[8];                          
};

void hkThreadLocalBlockStreamAllocator_blockFree(ItemBatch_141764e00* batch, void* value)
{
    batch->items[batch->count++] = value;
    int32_t count = batch->count;
    if (count < 8)
        return;
    CallbackOwner_141764e00* owner = batch->owner;
    int32_t remaining = count - 6;
    owner->unk28(&batch->items[remaining], 6);
    batch->count = remaining;
}
}   // namespace f4m_141764e00
