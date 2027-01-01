#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141c7ab00
// NiPSysSphericalCollider::ProcessClone   nipsyssphericalcollider.cpp:189
namespace f4m_141c7ab10 {
// ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysCollider_ProcessClone(NiObject* self, void* cloning);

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

struct Owner_141c7ab10 {
    char pad00[0x40];
    NiObject* field;   // +0x40
};

void NiPSysSphericalCollider_ProcessClone(Owner_141c7ab10* self, NiCloningProcess* cloning)
{
    NiPSysCollider_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner_141c7ab10* dest = (Owner_141c7ab10*)clone;
    if (self->field) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->field, fieldClone);
        dest->field = cloned ? fieldClone : self->field;
    }
}
}   // namespace f4m_141c7ab10

// @f4 0x142af3d90
// `dynamic initializer for 'NiPSysSphericalCollider::ms_RTTI''   nipsyssphericalcollider.cpp:23
namespace f4m_142af3da0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysSphericalCollider_ms_RTTI;
extern TypeInfo NiPSysCollider_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysSphericalCollider type by name.  src: STRING "NiPSysSphericalCollider"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysSphericalCollider_ms_RTTI, "NiPSysSphericalCollider", &NiPSysCollider_ms_RTTI);
}
}   // namespace f4m_142af3da0
