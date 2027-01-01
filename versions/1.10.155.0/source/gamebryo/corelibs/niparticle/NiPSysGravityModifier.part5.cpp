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

// @f4 0x141c5eea0
// NiPSysGravityModifier::CreateClone   nipsysgravitymodifier.cpp:309
namespace f4m_141c5eeb0 {
// NiPSysGravityModifier::CreateClone (vtable slot 26): makes a new modifier on
// the game heap (memory context 0x3E), copies the base modifier members, then
// copies the gravity axis, decay, strength, force type, turbulence, scale and world-aligned flag.

extern __declspec(thread) uint32_t etMemContextS;

struct Point3_FUN_141c5eeb0
{
	float x;
	float y;
	float z;
};

struct NiObject;
struct NiCloningProcess;

struct NiPSysGravityModifier
{
	void* vtbl;
	char pad08[0x30];
	Point3_FUN_141c5eeb0 gravityAxis;  // +0x38
	float decay;                       // +0x44
	float strength;                    // +0x48
	uint32_t forceType;                // +0x4C
	float turbulence;                  // +0x50
	float scale;                       // +0x54
	bool worldAligned;                 // +0x58
};

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
NiPSysGravityModifier* NiPSysGravityModifier_ctor(void* memory);
void NiPSysModifier_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_141c5eeb0
{
	explicit ContextSave_FUN_141c5eeb0(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

NiObject* NiPSysGravityModifier_CreateClone(NiPSysGravityModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c5eeb0 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysGravityModifier), 0, false);
	NiPSysGravityModifier* clone;
	if (memory)
		clone = NiPSysGravityModifier_ctor(memory);
	else
		clone = 0;
	NiPSysModifier_CopyMembers(self, clone, cloning);
	clone->gravityAxis = self->gravityAxis;
	clone->decay = self->decay;
	clone->strength = self->strength;
	clone->forceType = self->forceType;
	clone->turbulence = self->turbulence;
	clone->scale = self->scale;
	clone->worldAligned = self->worldAligned;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c5eeb0

// @f4 0x141c5f000
// NiPSysGravityModifier::LoadBinary   nipsysgravitymodifier.cpp:356
namespace f4m_141c5f010 {
// NiPSysGravityModifier::LoadBinary (vtable slot 27): loads the base
// modifier data, the gravity object link, axis, decay, strength, force type,
// turbulence (10.0.1.14 and up) and the world-aligned flag.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiPSysGravityModifier
{
	char pad00[0x38];
	NiPoint3 gravityAxis;   // +0x38
	float decay;            // +0x44
	float strength;         // +0x48
	uint32_t forceType;     // +0x4C
	float turbulence;       // +0x50
	float turbulenceScale;  // +0x54
	bool worldAligned;      // +0x58
};

void NiPSysModifier_LoadBinary(NiPSysGravityModifier* self, NiStream* stream);

void NiPSysGravityModifier_LoadBinary(NiPSysGravityModifier* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	NiStream_ReadLinkID(stream);
	NiPoint3_LoadBinary(&self->gravityAxis, stream);
	StreamRead(stream, &self->decay, 4);
	StreamRead(stream, &self->strength, 4);
	StreamRead(stream, &self->forceType, 4);
	if (stream->fileVersion >= 0x0A00010E) {
		StreamRead(stream, &self->turbulence, 4);
		StreamRead(stream, &self->turbulenceScale, 4);
	}
	StreamRead(stream, &self->worldAligned, 1);
}
}   // namespace f4m_141c5f010

// @f4 0x141c5f160
// NiPSysGravityModifier::SaveBinary   nipsysgravitymodifier.cpp:386
namespace f4m_141c5f170 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback6)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback7)(uint64_t, uint64_t, uint64_t);
void NiPSysModifier_SaveBinary();
void NiPoint3_SaveBinary(uint64_t, uint64_t);

void NiPSysGravityModifier_SaveBinary(int64_t argument1,int64_t *argument2)



{

  int64_t *value1;

  int64_t value2;

  

  NiPSysModifier_SaveBinary();

  (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x58)))((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x30)));

  NiPoint3_SaveBinary((uint64_t)(argument1 + 0x38),(uint64_t)(argument2));

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x44), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x48), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback4*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x4c), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x50), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback6*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x54), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback7*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x58), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  return;

}
}   // namespace f4m_141c5f170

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

// @f4 0x141c60480
// NiExp   nimath.inl:70
namespace f4m_141c60490 {
void expf();

void NiExp_f(void)
{
    expf();
    return;
}
}   // namespace f4m_141c60490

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
