#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141c79e40
// NiPSysSphericalCollider::NiPSysSphericalCollider   nipsyssphericalcollider.cpp:39
namespace f4m_141c79e50 {
struct ColliderPoint {
  float x, y, z;
  ColliderPoint &operator=(const ColliderPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct ColliderRow {
  float x, y, z, w;
  void set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  ColliderRow &operator=(const ColliderRow &p) {
    set(p.x, p.y, p.z, p.w);
    return *this;
  }
};
struct ColliderRotation {
  ColliderRow rows[3];
};
struct ColliderTransform {
  ColliderRotation rotation;
  ColliderPoint translation;
  float scale;
};
struct NiAVObject;
struct NiPSysSpawnModifier;
struct ColliderRefObject {
  const void *methods;
  unsigned refCount;
};
struct NiPSysCollider : ColliderRefObject {
  float restitution;
  bool spawnOnCollide, dieOnCollide;
  NiPSysSpawnModifier *spawnModifier;
  ColliderPoint previousPosition;
  float collisionTime;
  void *manager;
  NiPSysCollider *next;
};
struct NiPSysSphericalCollider : NiPSysCollider {
  NiAVObject *colliderObject;
  float radius, radiusSquared, worldRadius;
  ColliderPoint center;
  ColliderTransform previous, current;
};
extern const ColliderPoint NiPoint3_ZERO;
extern const ColliderRotation NiMatrix3_ZERO;
extern const void *const DAT_142e2c8d8[];
extern void NiPSysCollider_ctor(NiPSysCollider *, float, bool, bool,
                          NiPSysSpawnModifier *);
// src: RTTI identifies the spherical particle collider vtable.
NiPSysSphericalCollider *
InitializeSphericalCollider(NiPSysSphericalCollider *sphere, float bounce,
                            bool spawn, bool die, NiPSysSpawnModifier *modifier,
                            NiAVObject *object, float radius) {
  NiPSysCollider_ctor(sphere, bounce, spawn, die, modifier);
  sphere->methods = DAT_142e2c8d8;
  sphere->colliderObject = object;
  sphere->radius = 1.0f;
  sphere->radiusSquared = 0.0f;
  sphere->worldRadius = 1.0f;
  sphere->center = NiPoint3_ZERO;
  sphere->previous.scale = 1.0f;
  sphere->current.scale = 1.0f;
  if (radius >= 0.0f)
    sphere->radius = radius;
  ColliderPoint invalid = {-FLT_MAX, -FLT_MAX, -FLT_MAX};
  sphere->previous.translation = sphere->current.translation = invalid;
  sphere->previous.rotation = sphere->current.rotation = NiMatrix3_ZERO;
  sphere->previous.scale = sphere->current.scale = -FLT_MAX;
  return sphere;
}
}   // namespace f4m_141c79e50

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

// @f4 0x141c7ac60
// NiPSysSphericalCollider::`scalar deleting destructor'
namespace f4m_141c7ac70 {
// Base of the reference-counted Gamebryo objects: slot 0 destructor, slot 1 DeleteThis.
struct NiRefCountedTarget
{
    virtual ~NiRefCountedTarget();
    virtual void DeleteThis();
    long refCount;
};

class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

extern const void* DAT_142c4cc38[];
extern long NiRefObject_ms_uiObjects;

// NiPSysSphericalCollider  // src: RTTI
struct NiPSysSphericalCollider
{
    const void* const* vtable;
    long refCount;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiRefCountedTarget* unk38;

    NiPSysSphericalCollider* NiPSysSphericalCollider_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: drops the held object, falls back to the NiRefObject state, then frees the block when asked.
NiPSysSphericalCollider* NiPSysSphericalCollider::NiPSysSphericalCollider_scalar_deleting_destructor(uint32_t flags)
{
    NiRefCountedTarget* held = unk38;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        held->DeleteThis();
    vtable = DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141c7ac70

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
