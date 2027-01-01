#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cf8cc0
// BSBoneLODExtraData::CopyMembers   bsbonelodextradata.cpp:68
namespace f4m_141cf8cd0 {
struct BSFixedString;
extern void BSFixedString_ctor(BSFixedString* name, const BSFixedString* other);
extern void BSFixedString_dtor(BSFixedString* name);

struct BSFixedString {
    const char* data;

    BSFixedString(const BSFixedString& other) { BSFixedString_ctor(this, &other); }
    ~BSFixedString() { BSFixedString_dtor(this); }
};

struct Entry141cf8cd0 {
    uint32_t id;
    BSFixedString name;
};

struct EntryList141cf8cd0 {
    char header[0x18];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void NiExtraData_CopyMembers(EntryList141cf8cd0* list, EntryList141cf8cd0* target);
extern void BSBoneLODExtraData_AddBoneLODData(EntryList141cf8cd0* target, uint32_t id, BSFixedString* name) throw();

// src: reasoned name (copies the base data, then adds every entry to the target)
void EntryList141cf8cd0_CopyTo(EntryList141cf8cd0* list, EntryList141cf8cd0* target)
{
    NiExtraData_CopyMembers(list, target);
    for (uint32_t i = 0; i < list->base.size; ++i) {
        Entry141cf8cd0 entry = static_cast<Entry141cf8cd0*>(list->allocator.data)[i];
        BSBoneLODExtraData_AddBoneLODData(target, entry.id, &entry.name);
    }
}
}   // namespace f4m_141cf8cd0

// @f4 0x141cf94f0
// BSBoneLODTuple::BSBoneLODTuple   bsbonelodextradata.h:44
namespace f4m_141cf9500 {
void* BSFixedString_ctor(void* self, const void* src) throw();

struct Obj_FUN_141cf9500
{
    uint32_t id;
    void* sub;
};

Obj_FUN_141cf9500* BSBoneLODTuple_ctor_2(Obj_FUN_141cf9500* self, uint32_t newId, const void* src) throw()
{
    self->id = newId;
    BSFixedString_ctor(&self->sub, src);
    return self;
}
}   // namespace f4m_141cf9500

// @f4 0x142af5520
// `dynamic initializer for 'BSBoneLODExtraData::ms_RTTI''   bsbonelodextradata.cpp:24
namespace f4m_142af5530 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBoneLODExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBoneLODExtraData type by name.  src: STRING "BSBoneLODExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSBoneLODExtraData_ms_RTTI, "BSBoneLODExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af5530
