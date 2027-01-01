#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiObject.h"
#include <stdlib.h>
#include <type_traits>
#include "Actor.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <memory>
#include <atomic>

// @f4 0x141282a20
// BSTValueEventSink<DirectionalHitIndicatorResultEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_141282a30 {
extern "C" void BSTArray_ctor_7(void* self, void* other);

struct Obj_141282a30 {
    uint8_t unk00[0x18];
    uint8_t flag18;
    uint8_t unk19[0x7];
    uint8_t flag20;
};

extern "C" Obj_141282a30* BSTValueEventSink_BSTEventValueData_ctor(Obj_141282a30* self, Obj_141282a30* other)
{
    self->flag18 = 0;
    if (other->flag18 != 0) {
        BSTArray_ctor_7(self, other);
        self->flag18 = 1;
    }
    self->flag20 = other->flag20;
    return self;
}
}   // namespace f4m_141282a30

// @f4 0x141282a70
// BSTValueEventSink<ExplosiveIndicatorResultEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_141282a80 {
extern "C" void BSTArray_ctor_8(void* self, void* other);

struct Obj_141282a30 {
    uint8_t unk00[0x18];
    uint8_t flag18;
    uint8_t unk19[0x7];
    uint8_t flag20;
};

extern "C" Obj_141282a30* BSTValueEventSink_BSTEventValueData_ctor_2(Obj_141282a30* self, Obj_141282a30* other)
{
    self->flag18 = 0;
    if (other->flag18 != 0) {
        BSTArray_ctor_8(self, other);
        self->flag18 = 1;
    }
    self->flag20 = other->flag20;
    return self;
}
}   // namespace f4m_141282a80
