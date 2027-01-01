#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141af5370
// BSNullImplGameSound::PlayImpl   bsnullimplgamesound.cpp:30
namespace f4m_141af5380 {
struct Cls_141af5380 {
    uint8_t unk00[0x98];
    uint32_t flags;
};

extern "C" void BSNullImplGameSound_PlayImpl(Cls_141af5380* self)
{
    uint32_t v = self->flags;
    v = v | 0x80U;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    v = v & ~0x200U;
    self->flags = v;
}
}   // namespace f4m_141af5380

// @f4 0x141af5390
// BSNullImplGameSound::PauseImpl   bsnullimplgamesound.cpp:37
namespace f4m_141af53a0 {
struct StateBits_141af53a0
{
    char reserved[0x98];
    unsigned int bits0to6 : 7;
    unsigned int bit7 : 1;
    unsigned int bit8 : 1;
    unsigned int bit9 : 1;
};

// src: reasoned name (bit 7 = 0, bit 9 = 1 in the flags dword at +0x98)
void ClearFlag7SetFlag9_141af53a0(StateBits_141af53a0* state)
{
    state->bit9 = 1;
    state->bit7 = 0;
}
}   // namespace f4m_141af53a0
