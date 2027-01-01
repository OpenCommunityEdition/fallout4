#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x141c3e0a0
// NiLookAtInterpolator::CopyMembers   nilookatinterpolator.cpp:315
namespace f4m_141c3e0b0 {
// src: PC_PDB_2019 0x141c3e0b0
// NiLookAtInterpolator::CopyMembers(NiLookAtInterpolator* pkDest, NiCloningProcess& kCloning)

class String {
public:
    const char* value;
    void BSFixedString_ctor(const char* text);
    void BSFixedString_op_assign(const String& other);
};
extern "C" String DAT_1458d4170;
extern "C" unsigned int DAT_1458d4178;
extern "C" const char DAT_142c4bb83[];
extern "C" void QEmptyString_2_destroy_empty();
extern "C" int atexit(void (*)());

struct Ref {
    virtual void v0();
    virtual void DeleteThis();
    long count;
    Ref* NiObject_Clone();
};
struct Ptr {
    Ref* value;
    Ptr& operator=(Ref* p) {
        Ref* old = value;
        if (old != p) {
            if (p) _InterlockedIncrement(&p->count);
            value = p;
            if (old) {
                uint32_t newRefCount = _InterlockedDecrement(&old->count);
                if (newRefCount == 0) old->DeleteThis();
            }
        }
        return *this;
    }
};

union Flags {
    unsigned short w;
    struct {
        unsigned short bit0 : 1;
        unsigned short mid : 2;
        unsigned short rest : 13;
    } f;
    void SetBit(bool b, unsigned short m) { if (b) w |= m; else w &= ~m; }
};
struct Transform {
    unsigned field00, field04, field08, field0c, field10, field14, field18, field1c;
};
class NiCloningProcess {};
class NiLookAtInterpolator {
public:
    void* field00;
    void* field08;
    void* field10;
    Flags flags;
    unsigned short field1a;
    unsigned field1c;
    void* field20;
    String name;
    Transform transform;
    Ptr refs[3];
    void NiInterpolator_CopyMembers(NiLookAtInterpolator* dest, NiCloningProcess& clone);
    void CopyMembers(NiLookAtInterpolator* dest, NiCloningProcess& clone); // src: PC_PDB_2019 0x141c3e0b0
};

void NiLookAtInterpolator::CopyMembers(NiLookAtInterpolator* dest, NiCloningProcess& clone)
{
    NiInterpolator_CopyMembers(dest, clone);
    dest->flags.w = flags.w;
    dest->flags.SetBit((flags.w & 1) != 0, 1);
    dest->flags.f.mid = flags.f.mid;
    dest->field20 = field20;
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString_ctor(DAT_142c4bb83);
        atexit(&QEmptyString_2_destroy_empty);
    }
    dest->name.BSFixedString_op_assign(DAT_1458d4170);
    dest->transform = transform;
    for (int i = 0; i < 3; ++i)
        if (refs[i].value)
            dest->refs[i] = refs[i].value->NiObject_Clone();
}
}   // namespace f4m_141c3e0b0

// @f4 0x141c3f070
// NiLookAtInterpolator::ProcessClone   nilookatinterpolator.cpp:335
namespace f4m_141c3f080 {
// NiLookAtInterpolator::ProcessClone (vtable slot 32): the clone takes the
// cloned field object (no null test here), else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
void NiObject_ProcessClone(NiObject* self, void* cloning);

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

struct NiLookAtInterpolator {
    char pad00[0x20];
    NiObject* lookAt;   // +0x20
};

void NiLookAtInterpolator_ProcessClone(NiLookAtInterpolator* self, NiCloningProcess* cloning)
{
    NiObject_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiLookAtInterpolator* dest = (NiLookAtInterpolator*)clone;
    NiObject* lookAtClone;
    bool cloned = cloning->cloneMap.Lookup(self->lookAt, lookAtClone);
    dest->lookAt = cloned ? lookAtClone : self->lookAt;
}
}   // namespace f4m_141c3f080

// @f4 0x142af1a30
// `dynamic initializer for 'NiLookAtInterpolator::ms_RTTI''   nilookatinterpolator.cpp:23
namespace f4m_142af1a40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLookAtInterpolator_ms_RTTI;
extern TypeInfo NiInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLookAtInterpolator type by name.  src: STRING "NiLookAtInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiLookAtInterpolator_ms_RTTI, "NiLookAtInterpolator", &NiInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1a40
