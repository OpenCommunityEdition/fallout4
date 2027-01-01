#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x142a96970
// `anonymous namespace'::`dynamic initializer for 'lockRegistrar''   lockeffect.cpp:41
namespace f4m_142a96980 {
extern unsigned char DAT_145a6a4e8[];

void LockEffect_Instantiate();
void CheckLockEffectTarget_f();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_lockRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a4e8, 15, LockEffect_Instantiate, 0, CheckLockEffectTarget_f);
}
}   // namespace f4m_142a96980
