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

// @f4 0x142bf1b00
// `anonymous namespace'::`dynamic atexit destructor for 'HealthMeterFunc''
namespace f4m_142bf1b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HealthMeterFunc_f;
void BSFixedString_dtor(void *object);

void destroy_HealthMeterFunc() { BSFixedString_dtor(&HealthMeterFunc_f); }
}   // namespace f4m_142bf1b10

// @f4 0x142bf1b10
// `anonymous namespace'::`dynamic atexit destructor for 'MagickaFlashFunc''
namespace f4m_142bf1b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagickaFlashFunc_f;
void BSFixedString_dtor(void *object);

void destroy_MagickaFlashFunc() { BSFixedString_dtor(&MagickaFlashFunc_f); }
}   // namespace f4m_142bf1b20

// @f4 0x142bf1b20
// `anonymous namespace'::`dynamic atexit destructor for 'MagickaMeterFunc''
namespace f4m_142bf1b30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagickaMeterFunc_f;
void BSFixedString_dtor(void *object);

void destroy_MagickaMeterFunc() { BSFixedString_dtor(&MagickaMeterFunc_f); }
}   // namespace f4m_142bf1b30

// @f4 0x142bf1b40
// `anonymous namespace'::`dynamic atexit destructor for 'StaminaFlashFunc''
namespace f4m_142bf1b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StaminaFlashFunc_f;
void BSFixedString_dtor(void *object);

void destroy_StaminaFlashFunc() { BSFixedString_dtor(&StaminaFlashFunc_f); }
}   // namespace f4m_142bf1b50

// @f4 0x142bf1b50
// `anonymous namespace'::`dynamic atexit destructor for 'StaminaHideFunc''
namespace f4m_142bf1b60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StaminaHideFunc_f;
void BSFixedString_dtor(void *object);

void destroy_StaminaHideFunc() { BSFixedString_dtor(&StaminaHideFunc_f); }
}   // namespace f4m_142bf1b60

// @f4 0x142bf1b60
// `anonymous namespace'::`dynamic atexit destructor for 'StaminaMeterFunc''
namespace f4m_142bf1b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StaminaMeterFunc_f;
void BSFixedString_dtor(void *object);

void destroy_StaminaMeterFunc() { BSFixedString_dtor(&StaminaMeterFunc_f); }
}   // namespace f4m_142bf1b70
