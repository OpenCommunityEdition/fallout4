#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiAVObject.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <atomic>
#include <new>

// @f4 0x141c5f3d0
// NiPSysGravityModifier::NiPSysGravityModifier   nipsysgravitymodifier.cpp:33
namespace f4m_141c5f3e0 {
struct FixedString {
    const char* text;
};
struct SceneObject;
struct Point3 {
    float x;
    float y;
    float z;

    Point3(const Point3& point) : x(point.x), y(point.y), z(point.z) {}
};
enum GravityForceType {
    PlanarForce,
    SphericalForce
};
class NiPSysGravityModifier;
FixedString* BSFixedString_ctor(FixedString*, const char*);
void BSFixedString_dtor(FixedString*);
void NiPSysModifier_ctor(NiPSysGravityModifier*, const FixedString*, uint32_t);

class NiPSysGravityModifier {
public:
    virtual ~NiPSysGravityModifier();

    NiPSysGravityModifier(SceneObject* object, const Point3& axis, float decay,
                          float strength, GravityForceType force, float turbulence, float scale)
        : gravityObject(object), gravityAxis(axis), decay(decay), strength(strength),
          force(force), turbulence(turbulence), scale(scale), worldAligned(false)
    {
    }

    NiPSysGravityModifier* NiPSysGravityModifier_ctor_2(const char* name, SceneObject* object,
                                       const Point3& axis, float decay, float strength,
                                       GravityForceType force, float turbulence, float scale);

private:
    FixedString name;
    uint32_t order;
    void* particleSystem;
    bool active;
    void* modifierState;
    SceneObject* gravityObject;
    Point3 gravityAxis;
    float decay;
    float strength;
    GravityForceType force;
    float turbulence;
    float scale;
    bool worldAligned;
};

NiPSysGravityModifier* NiPSysGravityModifier::NiPSysGravityModifier_ctor_2(
    const char* name, SceneObject* object, const Point3& axis, float decay,
    float strength, GravityForceType force, float turbulence, float scale)
{
    FixedString modifierName;
    NiPSysModifier_ctor(this, BSFixedString_ctor(&modifierName, name), 4000);
    BSFixedString_dtor(&modifierName);
    this->NiPSysGravityModifier::NiPSysGravityModifier(object, axis, decay, strength, force,
                                                      turbulence, scale);
    return this;
}
}   // namespace f4m_141c5f3e0

// @f4 0x141c601c0
// NiPSysGravityModifier::ProcessClone   nipsysgravitymodifier.cpp:326
namespace f4m_141c601d0 {
// NiPSysGravityModifier::ProcessClone (vtable slot 32): the clone takes the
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

struct NiPSysGravityModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysGravityModifier_ProcessClone(NiPSysGravityModifier* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysGravityModifier* dest = (NiPSysGravityModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c601d0

// @f4 0x142af2540
// `dynamic initializer for 'NiPSysGravityModifier::ms_RTTI''   nipsysgravitymodifier.cpp:21
namespace f4m_142af2550 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysGravityModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysGravityModifier type by name.  src: STRING "NiPSysGravityModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysGravityModifier_ms_RTTI, "NiPSysGravityModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af2550
