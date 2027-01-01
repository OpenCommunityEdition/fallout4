#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "TESForm.h"
#include "BSExtraData.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <pshpack1.h>
#include <poppack.h>
#include <float.h>
#include <stddef.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include <cstdint>
#include <xmmintrin.h>
#include <atomic>
#include <math.h>
#include "NiObject.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include "BSScrapArray.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <new>
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BaseFormComponent.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <utility>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x14042b550
// TESActorBaseData::GetRespawn   tesactorbasedata.h:270
namespace f4m_14042b560 {
struct Record_14042b560
{
    unsigned __int64 unk00;
    unsigned int flags;
};
unsigned char TESActorBaseData_GetRespawn(const Record_14042b560* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 3);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14042b560

// @f4 0x14042e820
// bhkPhysicsSystem::SetActivateOnAdd   bhkphysicssystem.h:93
namespace f4m_14042e830 {
// Stand-in for the owner class until include/ defines it.
struct Owner_14042e830 {
    uint8_t unknown0[32];
    bool value;
};

// Stores the incoming value into the object's field.
void bhkPhysicsSystem_SetActivateOnAdd(Owner_14042e830* p, bool value) { p->value = value; }
}   // namespace f4m_14042e830
