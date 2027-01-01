#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x140c84260
// StaggerEffect::CheckTarget   staggereffect.cpp:49
namespace f4m_140c84270 {
// StaggerEffect_CheckTarget: tests a holder's object for a blocking state.

struct Vtbl_140c84270
{
    uint8_t pad[0x600];
    bool (__fastcall *fn)(void *self, int arg);
};

struct Inner_140c84270
{
    Vtbl_140c84270 *table;
    uint8_t pad[0x130 - 8];
    uint32_t flags;
};

struct Holder_140c84270
{
    Inner_140c84270 *first;
};

extern Inner_140c84270 *MagicTarget_GetTargetAsActor(Inner_140c84270 *a);

bool StaggerEffect_CheckTarget(Holder_140c84270 *h)
{
    Inner_140c84270 *a = h->first;
    Inner_140c84270 *b = a ? MagicTarget_GetTargetAsActor(a) : nullptr;
    return b && !b->table->fn(b, 0) && (b->flags & 0x1e0000) != 0x20000;
}
}   // namespace f4m_140c84270
