#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c80330
// NiPSysFieldModifier::LoadBinary   nipsysfieldmodifier.cpp:87
namespace f4m_141c80340 {
// NiPSysFieldModifier::LoadBinary (vtable slot 27): loads the base modifier
// data, the field object link, magnitude, attenuation and max distance, and
// keeps the squared max distance.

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
struct NiPSysFieldModifier
{
	char pad00[0x38];
	float magnitude;        // +0x38
	float attenuation;      // +0x3C
	bool useMaxDistance;    // +0x40
	char pad41[3];
	float maxDistance;      // +0x44
	float maxDistanceSqr;   // +0x48
};

void NiPSysModifier_LoadBinary(NiPSysFieldModifier* self, NiStream* stream);

void NiPSysFieldModifier_LoadBinary(NiPSysFieldModifier* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	NiStream_ReadLinkID(stream);
	StreamRead(stream, &self->magnitude, 4);
	StreamRead(stream, &self->attenuation, 4);
	char value;
	StreamRead(stream, &value, 1);
	self->useMaxDistance = value != 0;
	StreamRead(stream, &self->maxDistance, 4);
	self->maxDistanceSqr = self->maxDistance * self->maxDistance;
}
}   // namespace f4m_141c80340

// @f4 0x141c805b0
// NiPSysFieldModifier::NiPSysFieldModifier   nipsysfieldmodifier.cpp:30
namespace f4m_141c805c0 {
struct FixedString
{
    const char* text;
};

struct SceneObject;
class NiPSysFieldModifier;

FixedString* BSFixedString_ctor(FixedString* string, const char* text);
void BSFixedString_dtor(FixedString* string);
void NiPSysModifier_ctor(NiPSysFieldModifier* modifier, const FixedString* name, uint32_t order);

class NiPSysFieldModifier
{
public:
    virtual ~NiPSysFieldModifier();

    NiPSysFieldModifier(SceneObject* object, float strength, float falloff, bool limited, float radius)
        : fieldObject(object), magnitude(strength), attenuation(falloff),
          useMaxDistance(limited), maxDistance(radius), maxDistanceSquared(radius * radius)
    {
    }

    NiPSysFieldModifier* NiPSysFieldModifier_ctor(const char* name, SceneObject* object, float strength,
                                     float falloff, bool limited, float radius);

private:
    FixedString name;
    uint32_t order;
    void* particleSystem;
    bool active;
    void* modifierState;
    SceneObject* fieldObject;
    float magnitude;
    float attenuation;
    bool useMaxDistance;
    float maxDistance;
    float maxDistanceSquared;
};

NiPSysFieldModifier* NiPSysFieldModifier::NiPSysFieldModifier_ctor(
    const char* name, SceneObject* object, float strength, float falloff, bool limited, float radius)
{
    FixedString fieldName;
    NiPSysModifier_ctor(this, BSFixedString_ctor(&fieldName, name), 4000);
    BSFixedString_dtor(&fieldName);
    this->NiPSysFieldModifier::NiPSysFieldModifier(object, strength, falloff, limited, radius);
    return this;
}
}   // namespace f4m_141c805c0

// @f4 0x141c80640
// NiPSysFieldModifier::ProcessClone   nipsysfieldmodifier.cpp:59
namespace f4m_141c80650 {
// NiPSysFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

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

struct NiPSysFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysFieldModifier_ProcessClone(NiPSysFieldModifier* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysFieldModifier* dest = (NiPSysFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c80650

// @f4 0x142af40d0
// `dynamic initializer for 'NiPSysFieldModifier::ms_RTTI''   nipsysfieldmodifier.cpp:21
namespace f4m_142af40e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysFieldModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysFieldModifier type by name.  src: STRING "NiPSysFieldModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysFieldModifier_ms_RTTI, "NiPSysFieldModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af40e0
