#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPoint3A.h"
#include <stdint.h>

// @f4 0x140fc2f00
// ActorValue::QREFLECT_DAMAGE   actorvalue.h:253
namespace f4m_140fc2f10 {
extern const uint64_t* BSTSingletonImplicit_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot1E8() {
    return BSTSingletonImplicit_QInstance()[61];
}
}   // namespace f4m_140fc2f10

// @f4 0x140fc2f20
// ActorValue::QSHIELD_PERKS   actorvalue.h:259
namespace f4m_140fc2f30 {
extern const uint64_t* BSTSingletonImplicit_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot218() {
    return BSTSingletonImplicit_QInstance()[67];
}
}   // namespace f4m_140fc2f30
