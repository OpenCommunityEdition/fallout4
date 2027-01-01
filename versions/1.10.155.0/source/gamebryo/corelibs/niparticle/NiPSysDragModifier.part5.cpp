#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include "NiObject.h"
#include <stddef.h>
#include "BSTArray.h"

// @f4 0x141c6f8a0
// NiPSysDragModifier::ProcessClone   nipsysdragmodifier.cpp:143
namespace f4m_141c6f8b0 {
// NiPSysDragModifier::ProcessClone (vtable slot 32): the clone takes the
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

struct NiPSysDragModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysDragModifier_ProcessClone(NiPSysDragModifier* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysDragModifier* dest = (NiPSysDragModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c6f8b0

// @f4 0x142af3210
// `dynamic initializer for 'NiPSysDragModifier::ms_RTTI''   nipsysdragmodifier.cpp:21
namespace f4m_142af3220 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysDragModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysDragModifier type by name.  src: STRING "NiPSysDragModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysDragModifier_ms_RTTI, "NiPSysDragModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af3220
