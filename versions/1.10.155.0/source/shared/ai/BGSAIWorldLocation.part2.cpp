#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include <atomic>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x140002b00
// BShkbHkxDB::DBTraits::ArgsType::ArgsType   bshkbhkxdb.h:137
namespace f4m_140002b00 {
// Slot filled from a shared text body.
struct TextSlotBody
{
    void* data;   // +0x00
};

// Object whose text slot sits at +0x08.
struct TextSlotOwner
{
    void*       unk00;   // +0x00
    TextSlotBody text;   // +0x08
};

void* BShkbHkxDBUtils_QhkxDBDataName();
void BSFixedString_ctor(TextSlotBody* slot, void* source);

// Points the object's text slot at the shared body and hands the object back.
TextSlotOwner* DBTraits_ArgsType_ctor(TextSlotOwner* self)
{
    self->unk00 = 0;
    BSFixedString_ctor(&self->text, BShkbHkxDBUtils_QhkxDBDataName());
    return self;
}
}   // namespace f4m_140002b00

// @f4 0x140002b70
// BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_140002b70 {
extern "C" {
void* BShkbHkxDBUtils_QhkxDBDataName(void* self);
void BSFixedString_ctor(void* member, void* value);
void BSFixedString_ctor_2(void* member);
}

void* FUN_Unknown(void* self)
{
    uint8_t* object = static_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(object) = 0;
    void* value = BShkbHkxDBUtils_QhkxDBDataName(self);
    BSFixedString_ctor(object + 8, value);
    BSFixedString_ctor_2(object + 0x10);
    return self;
}
}   // namespace f4m_140002b70

// @f4 0x1400041b0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::ForceLoadEntry   bsresourceentrydb.h:754
namespace f4m_1400041b0 {
extern "C" {
void* BShkbHkxDBUtils_QhkxDBDataName();
void BSFixedString_ctor(uint64_t* state, void* context);
void BSFixedString_ctor_2(uint64_t* state);
void* BSResource_Streamer_PopMatchingEntry_2(void* table, const void* key, void** result);
void BSResource_EntryDBBase_LoadEntryFromQueue_2(void* self, const void* key, void** result, uint32_t flags);
void BSFixedString_dtor(uint64_t* state);
}

void BSResource_EntryDBBase_ForceLoadEntry(void* self, const void* key)
{
    struct {
        void* result;
        uint64_t contextState;
        uint64_t state;
    } locals;

    locals.result = 0;
    BSFixedString_ctor(&locals.contextState, BShkbHkxDBUtils_QhkxDBDataName());
    BSFixedString_ctor_2(&locals.state);

    if (BSResource_Streamer_PopMatchingEntry_2(static_cast<uint8_t*>(self) + 0x100, key, &locals.result)) {
        BSResource_EntryDBBase_LoadEntryFromQueue_2(self, key, &locals.result, 0);
    }

    BSFixedString_dtor(&locals.state);
    BSFixedString_dtor(&locals.contextState);
}
}   // namespace f4m_1400041b0
