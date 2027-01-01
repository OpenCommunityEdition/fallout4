#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <type_traits>

// @f4 0x141c6ab50
// NiPSysBombModifier::NiPSysBombModifier   nipsysbombmodifier.cpp:30
namespace f4m_141c6ab60 {
class NiAVObject;
class NiPSysModifier;

BSFixedString* BSFixedString_ctor(BSFixedString* str, const char* text);
void BSFixedString_dtor(BSFixedString* str) throw();
void NiPSysModifier_ctor(NiPSysModifier* modifier, const BSFixedString& name, uint32_t order) throw();

struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

// The abstract particle-system modifier base; its constructor is out of line.
class __declspec(novtable) NiPSysModifier
{
public:
    NiPSysModifier(const char* name, uint32_t order)
    {
        BSFixedString fixedName;
        NiPSysModifier_ctor(this, *BSFixedString_ctor(&fixedName, name), order);
        BSFixedString_dtor(&fixedName);
    }
    virtual ~NiPSysModifier();
    char modifierData[0x28];
};

class NiPSysBombModifier : public NiPSysModifier
{
public:
    enum DecayType {
        NONE,
        LINEAR,
        EXPONENTIAL
    };
    enum SymmType {
        SPHERICAL,
        CYLINDRICAL,
        PLANAR
    };

    NiPSysBombModifier(const char* name, NiAVObject* bombObject, NiPoint3 bombAxis, float decay, float deltaV,
                       DecayType decayType, SymmType symmType);
    virtual ~NiPSysBombModifier();

    NiAVObject* bombObject;
    NiPoint3 bombAxis;
    float decay;
    float deltaV;
    DecayType decayType;
    SymmType symmType;
};

// src: RTTI (NiPSysBombModifier vtable); Gamebryo's ORDER_FORCE is 4000
NiPSysBombModifier::NiPSysBombModifier(const char* name, NiAVObject* bombObject, NiPoint3 bombAxis, float decay,
                                       float deltaV, DecayType decayType, SymmType symmType)
    : NiPSysModifier(name, 4000), bombObject(bombObject), bombAxis(bombAxis), decay(decay), deltaV(deltaV),
      decayType(decayType), symmType(symmType)
{
}
}   // namespace f4m_141c6ab60

// @f4 0x141c6b200
// NiPSysBombModifier::ProcessClone   nipsysbombmodifier.cpp:163
namespace f4m_141c6b210 {
// ProcessClone (vtable slot 32): the clone takes the
// cloned field object (no null test here), else keeps the original one.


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

struct Owner_141c6b210 {
    char pad00[0x30];
    NiObject* field;   // +0x30
};

void NiPSysBombModifier_ProcessClone(Owner_141c6b210* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner_141c6b210* dest = (Owner_141c6b210*)clone;
    NiObject* fieldClone;
    bool cloned = cloning->cloneMap.Lookup(self->field, fieldClone);
    dest->field = cloned ? fieldClone : self->field;
}
}   // namespace f4m_141c6b210

// @f4 0x142af2f70
// `dynamic initializer for 'NiPSysBombModifier::ms_RTTI''   nipsysbombmodifier.cpp:21
namespace f4m_142af2f80 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysBombModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysBombModifier type by name.  src: STRING "NiPSysBombModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysBombModifier_ms_RTTI, "NiPSysBombModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af2f80
