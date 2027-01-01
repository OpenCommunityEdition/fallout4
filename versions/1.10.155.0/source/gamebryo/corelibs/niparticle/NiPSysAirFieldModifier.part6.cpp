#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x141c68f70
// NiPSysAirFieldModifier::ProcessClone   nipsysairfieldmodifier.cpp:321
namespace f4m_141c68f80 {
// NiPSysAirFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.


void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysModifier_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysAirFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysAirFieldModifier_ProcessClone(NiPSysAirFieldModifier* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysAirFieldModifier* dest = (NiPSysAirFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c68f80

// @f4 0x142af2e20
// `dynamic initializer for 'NiPSysAirFieldModifier::ms_RTTI''   nipsysairfieldmodifier.cpp:21
namespace f4m_142af2e30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysAirFieldModifier_ms_RTTI;
extern TypeInfo NiPSysFieldModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysAirFieldModifier type by name.  src: STRING "NiPSysAirFieldModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysAirFieldModifier_ms_RTTI, "NiPSysAirFieldModifier", &NiPSysFieldModifier_ms_RTTI);
}
}   // namespace f4m_142af2e30
