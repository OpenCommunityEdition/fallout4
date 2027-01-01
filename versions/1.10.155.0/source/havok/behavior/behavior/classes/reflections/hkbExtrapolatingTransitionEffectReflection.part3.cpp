#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3580
// finishLoadedObjecthkbExtrapolatingTransitionEffect   hkbextrapolatingtransitioneffectreflection.cpp:81
namespace f4m_141de3590 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbExtrapolatingTransitionEffect_ctor(void* apThis);

void finishLoadedObjecthkbExtrapolatingTransitionEffect_f(void* apThis)
{
	if (apThis)
		hkbExtrapolatingTransitionEffect_ctor(apThis);
}
}   // namespace f4m_141de3590

// @f4 0x141de35b0
// getVtablehkbExtrapolatingTransitionEffect   hkbextrapolatingtransitioneffectreflection.cpp:91
namespace f4m_141de35c0 {
void hkbExtrapolatingTransitionEffect_ctor(void* pObject, int flag);

void* getVtablehkbExtrapolatingTransitionEffect_f()
{
    char object[0x2b0];
    hkbExtrapolatingTransitionEffect_ctor(object, 0);
    return *(void**)object;
}
}   // namespace f4m_141de35c0

// @f4 0x141de35d0
// hkbExtrapolatingTransitionEffect::hkbExtrapolatingTransitionEffect   hkbextrapolatingtransitioneffect.h:147
namespace f4m_141de35e0 {
extern uint8_t DAT_142e51418[];
extern void hkbGeneratorPartitionInfo_ctor(uint64_t);
extern void hkbGeneratorSyncInfo_ctor(uint64_t);
extern void hkbBlendingTransitionEffect_ctor(void);

uint64_t * hkbExtrapolatingTransitionEffect_ctor(uint64_t *argument1)
{
  hkbBlendingTransitionEffect_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e51418);
  hkbGeneratorSyncInfo_ctor((uint64_t)(argument1 + 0x28));
  hkbGeneratorPartitionInfo_ctor((uint64_t)(argument1 + 0x3d));
  *(uint32_t *)((int64_t)argument1 + 0x27c) = 0x80000000;
  argument1[0x4e] = 0;
  *(uint32_t *)(argument1 + 0x4f) = 0;
  argument1[0x50] = 0;
  *(uint32_t *)(argument1 + 0x51) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x28c) = 0x80000000;
  argument1[0x52] = 0;
  *(uint32_t *)(argument1 + 0x53) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x29c) = 0x80000000;
  return argument1;
}
}   // namespace f4m_141de35e0
