#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <new>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>

// @f4 0x140630a70
// hknpMotion::getLinearVelocity   hknpmotion.inl:157
namespace f4m_140630a80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* hknpMotion_getLinearVelocity(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_140630a80
