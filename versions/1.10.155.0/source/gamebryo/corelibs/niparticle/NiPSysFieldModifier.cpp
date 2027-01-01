#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c802e0
// NiPSysFieldModifier::CopyMembers   nipsysfieldmodifier.cpp:47
namespace f4m_141c802f0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned int u38;
	unsigned int u3c;
	unsigned char u40;
	char pad41[0x3];
	unsigned int u44;
	unsigned int u48;
};

struct Arg1
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned int u38;
	unsigned int u3c;
	unsigned char u40;
	char pad41[0x3];
	unsigned int u44;
	unsigned int u48;
};

void NiPSysModifier_CopyMembers();

void NiPSysFieldModifier_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysModifier_CopyMembers();
	apArg1->u30 = apThis->u30;
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = (unsigned char)apThis->u40;
	apArg1->u44 = apThis->u44;
	unsigned int v0 = apThis->u48;
	apArg1->u48 = v0;
}
}   // namespace f4m_141c802f0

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

// @f4 0x141c80400
// NiPSysFieldModifier::LinkObject   nipsysfieldmodifier.cpp:103
namespace f4m_141c80410 {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
};

unsigned __int64 NiPSysModifier_LinkObject();
unsigned __int64 NiStream_GetObjectFromLinkID(unsigned __int64);

void NiPSysFieldModifier_LinkObject(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = NiPSysModifier_LinkObject();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = NiStream_GetObjectFromLinkID(auiArg1);
	unsigned __int64 v1 = r1;
	apThis->u30 = v1;
}
}   // namespace f4m_141c80410

// @f4 0x141c80440
// NiPSysFieldModifier::RegisterStreamables   nipsysfieldmodifier.cpp:110
namespace f4m_141c80450 {
void NiPSysModifier_RegisterStreamables();

void NiPSysFieldModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace f4m_141c80450

// @f4 0x141c80450
// NiPSysFieldModifier::SaveBinary   nipsysfieldmodifier.cpp:115
namespace f4m_141c80460 {
// src: modding community (NiBinaryStream: Write in slot 6, absolute position at 0x08)
class NiBinaryStream
{
public:
    virtual void     Unk00();
    virtual void     Unk01();
    virtual void     Unk02();
    virtual void     Unk03();
    virtual void     Unk04();
    virtual void     Unk05();
    virtual uint64_t Write(const void* buffer, uint32_t bytes); // slot 6

    uint64_t absolutePosition; // 0x08
};

// Writes one value and advances the stream's position.
template <class T>
inline void SaveBinary(NiBinaryStream* stream, const T& value)
{
    stream->absolutePosition += stream->Write(&value, sizeof(T));
}

// src: modding community (NiStream: SaveLinkID in slot 11, the output stream at 0x3A0)
class NiStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void SaveLinkID(void* object); // slot 11

    uint8_t         unk008[0x398];
    NiBinaryStream* output; // 0x3A0
};

// src: RTTI
class NiPSysFieldModifier
{
public:
    void SaveBinary_141c80460(NiStream* stream);

    uint8_t unk00[0x30];
    void*   fieldObject;  // 0x30
    float   magnitude;    // 0x38
    float   attenuation;  // 0x3C
    bool    useMaxDistance; // 0x40
    uint8_t unk41[3];
    float   maxDistance;  // 0x44
};

void NiPSysModifier_SaveBinary(NiPSysFieldModifier* modifier, NiStream* stream); // NiPSysModifier::SaveBinary

// Virtual slot 30 (SaveBinary): the base part, the field object link, then the field settings.
void NiPSysFieldModifier::SaveBinary_141c80460(NiStream* stream)
{
    NiPSysModifier_SaveBinary(this, stream);
    stream->SaveLinkID(fieldObject);
    SaveBinary(stream->output, magnitude);
    SaveBinary(stream->output, attenuation);
    uint8_t useMax = useMaxDistance;
    SaveBinary(stream->output, useMax);
    SaveBinary(stream->output, maxDistance);
}
}   // namespace f4m_141c80460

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

// @f4 0x141c80750
// NiPSysFieldModifier::NiPSysFieldModifier   nipsysfieldmodifier.cpp:37
namespace f4m_141c80760 {
#pragma pack(push, 1)
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned char u40;
	char pad41[0x3];
	unsigned __int64 u44;
};
#pragma pack(pop)
void NiPSysModifier_ctor_2(Object* apThis);
extern void* DAT_142e2d4e8[];

Object* NiPSysFieldModifier_ctor_2(Object* apThis)
{
	NiPSysModifier_ctor_2(apThis);
	apThis->pVtable = DAT_142e2d4e8;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u44 = 0;
	return apThis;
}
}   // namespace f4m_141c80760

// @f4 0x141c80790
// NiPSysFieldModifier::`scalar deleting destructor'
namespace f4m_141c807a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysFieldModifier_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c807a0

// @f4 0x141c807f0
// NiPSysFieldModifier::GetRTTI   nipsysfieldmodifier.h:28
namespace f4m_141c80800 {
struct NiRTTI;
extern const NiRTTI NiPSysFieldModifier_ms_RTTI;

class NiPSysFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysFieldModifier::GetRTTI() const
{
    return &NiPSysFieldModifier_ms_RTTI;
}
}   // namespace f4m_141c80800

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
