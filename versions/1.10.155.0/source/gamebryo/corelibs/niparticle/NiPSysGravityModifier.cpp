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

// @f4 0x141c5efa0
// NiPSysGravityModifier::CopyMembers   nipsysgravitymodifier.cpp:313
namespace f4m_141c5efb0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned char u58;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned char u58;
};

void NiPSysModifier_CopyMembers();

void NiPSysGravityModifier_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysModifier_CopyMembers();
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = apThis->u40;
	apArg1->u44 = apThis->u44;
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	apArg1->u50 = apThis->u50;
	apArg1->u54 = apThis->u54;
	unsigned char v0 = apThis->u58;
	apArg1->u58 = (unsigned char)v0;
}
}   // namespace f4m_141c5efb0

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

// @f4 0x141c5f110
// NiPSysGravityModifier::LinkObject   nipsysgravitymodifier.cpp:374
namespace f4m_141c5f120 {
// Links a particle gravity modifier after loading: its base class's links, then its gravity object.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    NiObject* NiStream_GetObjectFromLinkID();   // the next linked object of the stream being loaded

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiPSysModifier)
class NiPSysModifier : public NiObject
{
public:
    void NiPSysModifier_LinkObject(NiStream& stream);   // NiPSysModifier::LinkObject, the base class's own
};

// src: RTTI (NiPSysGravityModifier); the field as the NIF format names it (NifTools nif.xml).
class NiPSysGravityModifier : public NiPSysModifier
{
public:
    void NiPSysGravityModifier_LinkObject(NiStream& stream);

    unsigned char unknown010[0x20];
    NiAVObject* gravityObject;
};

void NiPSysGravityModifier::NiPSysGravityModifier_LinkObject(NiStream& stream)
{
    NiPSysModifier::NiPSysModifier_LinkObject(stream);
    gravityObject = static_cast<NiAVObject*>(stream.NiStream_GetObjectFromLinkID());
}
}   // namespace f4m_141c5f120

// @f4 0x141c5f150
// NiPSysGravityModifier::RegisterStreamables   nipsysgravitymodifier.cpp:381
namespace f4m_141c5f160 {
void NiPSysModifier_RegisterStreamables();

void NiPSysGravityModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace f4m_141c5f160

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

// @f4 0x141c602d0
// NiPSysGravityModifier::NiPSysGravityModifier   nipsysgravitymodifier.cpp:41
namespace f4m_141c602e0 {
// src: PC_PDB_2019 0x141c602e0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class NiAVObject;

class NiPSysModifier
{
protected:
    NiPSysModifier();
    virtual ~NiPSysModifier();
    uint8_t pad08[0x28];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

struct NiPSysGravityModifier_ForceType
{
    NiPSysGravityModifier_ForceType() : unk00(0) {}

    uint32_t unk00;   // 00
};

extern NiPoint3 NiPoint3_UNIT_X;

class NiPSysGravityModifier : public NiPSysModifier
{
public:
protected:
    NiPSysGravityModifier();

public:
    NiAVObject* m_pkGravityObj;   // 30
    NiPoint3 m_kGravityAxis;   // 38 NiPoint3
    float m_fDecay;   // 44
    float m_fStrength;   // 48
    NiPSysGravityModifier_ForceType m_eType;   // 4C NiPSysGravityModifier::ForceType
    float m_fTurbulence;   // 50
    float m_fScale;   // 54
    bool m_bWorldAligned;   // 58
};

NiPSysGravityModifier::NiPSysGravityModifier()
    : NiPSysModifier(), m_pkGravityObj(0), m_kGravityAxis(NiPoint3_UNIT_X), m_fDecay(0.0f), m_fStrength(1.0f), m_eType(), m_fTurbulence(0.0f), m_fScale(1.0f), m_bWorldAligned(false)
{
}
}   // namespace f4m_141c602e0

// @f4 0x141c60340
// CreateNS_NiPSysGravityModifier::Create   nipsysgravitymodifier.cpp:353
namespace f4m_141c60350 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysGravityModifier_CreateObject();

void CreateNS_NiPSysGravityModifier_Create(void)
{
    NiPSysGravityModifier_CreateObject();
    return;
}
}   // namespace f4m_141c60350

// @f4 0x141c60350
// NiBinaryStreamLoadEnum<enum NiPSysGravityModifier::ForceType>   nibinaryloadsave.h:77
namespace f4m_141c60360 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoadEnum_f(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_141c60360

// @f4 0x141c60370
// NiBinaryStreamSaveEnum<enum NiPSysGravityModifier::ForceType>   nibinaryloadsave.h:130
namespace f4m_141c60380 {
struct PositionTrackingStream141c60380 {
    typedef size_t (*Transfer)(PositionTrackingStream141c60380*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c60380(PositionTrackingStream141c60380* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141c60380

// @f4 0x141c60390
// NiStreamLoadEnum<enum NiPSysGravityModifier::ForceType>   nistream.inl:42
namespace f4m_141c603a0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadEnum_f(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c603a0

// @f4 0x141c603c0
// NiStreamSaveEnum<enum NiPSysGravityModifier::ForceType>   nistream.inl:69
namespace f4m_141c603d0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiStreamSaveEnum_f(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c603d0

// @f4 0x141c60400
// NiPSysGravityModifier::`scalar deleting destructor'
namespace f4m_141c60410 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysGravityModifier_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c60410

// @f4 0x141c60460
// NiPSysGravityModifier::GetRTTI   nipsysgravitymodifier.h:28
namespace f4m_141c60470 {
struct NiRTTI;
extern const NiRTTI NiPSysGravityModifier_ms_RTTI;

class NiPSysGravityModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysGravityModifier::GetRTTI() const
{
    return &NiPSysGravityModifier_ms_RTTI;
}
}   // namespace f4m_141c60470

// @f4 0x141c60470
// NiPSysGravityModifier::GetWorldAligned   nipsysgravitymodifier.h:73
namespace f4m_141c60480 {
struct C {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    unsigned char unk58;
};

unsigned char NiPSysGravityModifier_GetWorldAligned(C* self)
{
    return self->unk58;
}
}   // namespace f4m_141c60480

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

// @f4 0x141c60490
// NiParticleInfo::QLastUpdate   niparticleinfo.h:73
namespace f4m_141c604a0 {
struct C {
    long long unk00;
    long long unk08;
    unsigned char pad10;
    unsigned char pad11;
    unsigned char pad12;
    unsigned char pad13;
    float unk14;
};

float NiParticleInfo_QLastUpdate(C* self)
{
    return self->unk14;
}
}   // namespace f4m_141c604a0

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
