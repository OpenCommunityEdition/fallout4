#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1419d2810
// hknpMxJacobianSorter::getJacobianLocation   hknpmxjacobiansorter.cpp:13
namespace f4m_1419d2820 {
struct ArenaBlock_1419d2820 {
    uint64_t unk00;      
    char* data;          
    int32_t offset;      
    int32_t count;       
};

struct ArenaOwner_1419d2820 {
    uint8_t unk000[0x810];
    ArenaBlock_1419d2820* block;  
};

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(ArenaBlock_1419d2820* block);

int hknpMxJacobianSorter_getJacobianLocation(ArenaOwner_1419d2820* owner, int unused, void** out1, void** out2)
{
    ArenaBlock_1419d2820* block = owner->block;
    int32_t offset = block->offset;
    void* result;
    if (offset + 0x150 <= 0xfe0)
        result = block->data + 0x20 + offset;
    else
        result = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(block);

    *out1 = result;
    *out2 = result;

    ArenaBlock_1419d2820* block2 = owner->block;
    block2->offset += 0x150;
    ++block2->count;
    return 0;
}
}   // namespace f4m_1419d2820
