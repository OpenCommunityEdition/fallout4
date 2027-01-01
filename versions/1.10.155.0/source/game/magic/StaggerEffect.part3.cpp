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

// @f4 0x142a98a00
// `anonymous namespace'::`dynamic initializer for 'staggerRegistrar''   staggereffect.cpp:34
namespace f4m_142a98a10 {
extern unsigned char DAT_145a6ae90[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void StaggerEffect_Instantiate();
void StaggerEffect_CheckTarget();

void init_staggerRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6ae90, 33, StaggerEffect_Instantiate, 0, StaggerEffect_CheckTarget);
}
}   // namespace f4m_142a98a10
