#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "BSPointerHandle.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSExtraData.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"

// @f4 0x142a97390
// `anonymous namespace'::`dynamic initializer for 'nighteyeRegistrar''   nighteyeeffect.cpp:30
namespace f4m_142a973a0 {
void ActiveEffectFactory_AutoAERegistrar_ctor(void* table, uint32_t id, void* first, void* unused, void* second);
void NightEyeEffect_Instantiate();
void ActiveEffect_CheckTargetActorsOnly();
extern char DAT_145a6ab08[];

// Registers entry 14 of the table at 0x145a6ab08 with its two handlers; runs once at startup.
void init_nighteyeRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6ab08, 14, NightEyeEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a973a0
