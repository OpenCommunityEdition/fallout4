#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x141c3dc10
// NiLookAtController::ProcessClone   nilookatcontroller.cpp:140
namespace f4m_141c3dc20 {
// NiLookAtController::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
void NiTimeController_ProcessClone(NiObject* self, void* cloning);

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

struct NiLookAtController {
    char pad00[0x50];
    NiObject* lookAt;   // +0x50
};

void NiLookAtController_ProcessClone(NiLookAtController* self, NiCloningProcess* cloning)
{
    NiTimeController_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiLookAtController* dest = (NiLookAtController*)clone;
    if (self->lookAt) {
        NiObject* lookAtClone;
        bool cloned = cloning->cloneMap.Lookup(self->lookAt, lookAtClone);
        dest->lookAt = cloned ? lookAtClone : self->lookAt;
    }
}
}   // namespace f4m_141c3dc20

// @f4 0x142af19c0
// `dynamic initializer for 'NiLookAtController::ms_RTTI''   nilookatcontroller.cpp:23
namespace f4m_142af19d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLookAtController_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLookAtController type by name.  src: STRING "NiLookAtController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiLookAtController_ms_RTTI, "NiLookAtController", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_142af19d0
