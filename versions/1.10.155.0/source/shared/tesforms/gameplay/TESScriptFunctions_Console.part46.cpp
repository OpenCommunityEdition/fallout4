#include "f4_common.h"
#include <new>
#include "Actor.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "BSFixedString.h"
#include <type_traits>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <intrin.h>
#include "Setting.h"
#include "BSExtraData.h"
#include <float.h>
#include "BSTArray.h"
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <functional>
#include <memory>
#include "BSScrapArray.h"
#include <atomic>
#include <xutility>
#include "NiObject.h"
#include <stdarg.h>
#include <stddef.h>
#include <emmintrin.h>
#include <algorithm>
#include <vector>

// @f4 0x14054b2d0
// SettingT<INIPrefSettingCollection>::operator=   setting.h:1052
namespace f4m_14054b2e0 {
struct Object_14054b2e0
{
    uint64_t pad;
    uint32_t value;         // 0x08
};

void SettingHandlerMap_SettingUpdated(Object_14054b2e0* self, uint32_t value) throw();

Object_14054b2e0* SettingT_op_assign(Object_14054b2e0* self, uint32_t value)
{
    self->value = value;
    SettingHandlerMap_SettingUpdated(self, value);
    return self;
}
}   // namespace f4m_14054b2e0

// @f4 0x14054b2f0
// SettingT<INIPrefSettingCollection>::operator=   setting.h:1058
namespace f4m_14054b300 {
struct FloatHolder_14054b300 {
    void* unk00;   
    float value;   
};

void SettingHandlerMap_SettingUpdated(FloatHolder_14054b300* self);

FloatHolder_14054b300* SettingT_op_assign_2(FloatHolder_14054b300* self, float value)
{
    self->value = value;
    SettingHandlerMap_SettingUpdated(self);
    return self;
}
}   // namespace f4m_14054b300

// @f4 0x14054b310
// SettingT<INIPrefSettingCollection>::operator=   setting.h:1061
namespace f4m_14054b320 {
struct FloatHolder_14054b300;

struct FlaggedObject {
    void* unk00;
    uint8_t flag;
};
void SettingHandlerMap_SettingUpdated(FloatHolder_14054b300*);

FlaggedObject* SettingT_op_assign_3(FlaggedObject* self, bool value)
{
    self->flag = (uint8_t)value;
    SettingHandlerMap_SettingUpdated((FloatHolder_14054b300*)self);
    return self;
}
}   // namespace f4m_14054b320

// @f4 0x14054f740
// SettingCollection<Setting>::Open   setting.h:387
namespace f4m_14054f750 {
extern "C" __declspec(dllimport) int __stdcall strcpy_s(char* dest, size_t destSize, const char* src);
extern "C" void* imp_strcpy_s;

struct Cls_14054f750 {
    void* vtable;
    char buf[0x104];
};

extern "C" void SettingCollection_Open(Cls_14054f750* self, const char* src, uint8_t flag)
{
    if (src != nullptr) {
        if (src != self->buf) {
            strcpy_s(self->buf, 0x104, src);
        }
    } else {
        self->buf[0] = 0;
    }
    void** vt = *reinterpret_cast<void***>(self);
    typedef void (*Fn)(Cls_14054f750*, uint8_t);
    Fn fn = reinterpret_cast<Fn>(vt[5]);
    fn(self, flag);
}
}   // namespace f4m_14054f750

// @f4 0x140551680
// SettingCollection<Setting>::SettingFile   setting.h:366
namespace f4m_140551690 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* SettingCollection_SettingFile(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140551690

// @f4 0x140551a30
// SettingCollection<Setting>::WriteSettingsToFile   setting.h:448
namespace f4m_140551a40 {
struct NamedObject {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool Begin(bool flag);
    virtual void End();
    virtual void Slot7();
    virtual bool Run();

    char name[0x104];
};

bool SettingCollection_WriteSettingsToFile(NamedObject* self, const char* text) {
    if (text) {
        if (text != self->name)
            strcpy_s(self->name, 0x104, text);
    } else {
        self->name[0] = 0;
    }
    bool ok = self->Begin(true);
    if (ok) {
        ok = self->Run();
        self->End();
    }
    return ok;
}
}   // namespace f4m_140551a40
