#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141c6e090
// NiPSysDragFieldModifier::CreateClone   nipsysdragfieldmodifier.cpp:219
namespace f4m_141c6e0a0 {
// NiPSysDragFieldModifier::CreateClone (vtable slot 26): makes a new
// modifier on the game heap (memory context 0x3E), copies the base members,
// then copies the use-direction flag and the direction.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysFieldModifier_ctor(void* self);
void NiPSysFieldModifier_CopyMembers(void* self, void* clone, void* cloning);

struct Point3_FUN_141c6e0a0
{
	float x;
	float y;
	float z;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern const Point3_FUN_141c6e0a0 NiPoint3_ZERO;  // default direction
extern void* DAT_142e291a8;  // NiPSysDragFieldModifier vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c6e0a0
{
	explicit ContextSave_FUN_141c6e0a0(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysDragFieldModifier
{
	void* vtbl;
	char pad08[0x48];
	bool useDirection;                // +0x50
	Point3_FUN_141c6e0a0 direction;   // +0x54
};

NiObject* NiPSysDragFieldModifier_CreateClone(NiPSysDragFieldModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c6e0a0 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysDragFieldModifier), 0, false);
	NiPSysDragFieldModifier* clone;
	if (memory) {
		NiPSysFieldModifier_ctor(memory);
		clone = (NiPSysDragFieldModifier*)memory;
		clone->useDirection = false;
		clone->vtbl = &DAT_142e291a8;
		clone->direction.x = NiPoint3_ZERO.x;
		clone->direction.y = NiPoint3_ZERO.y;
		clone->direction.z = NiPoint3_ZERO.z;
	} else
		clone = 0;
	NiPSysFieldModifier_CopyMembers(self, clone, cloning);
	clone->useDirection = self->useDirection;
	clone->direction = self->direction;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c6e0a0

// @f4 0x141c6e1a0
// NiPSysDragFieldModifier::CopyMembers   nipsysdragfieldmodifier.cpp:223
namespace f4m_141c6e1b0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x3];
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x3];
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};

void NiPSysFieldModifier_CopyMembers();

void NiPSysDragFieldModifier_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysFieldModifier_CopyMembers();
	apArg1->u50 = (unsigned char)apThis->u50;
	apArg1->u54 = apThis->u54;
	apArg1->u58 = apThis->u58;
	unsigned int v0 = apThis->u5c;
	apArg1->u5c = v0;
}
}   // namespace f4m_141c6e1b0

// @f4 0x141c6e1e0
// NiPSysDragFieldModifier::LoadBinary   nipsysdragfieldmodifier.cpp:261
namespace f4m_141c6e1f0 {
// NiPSysDragFieldModifier::LoadBinary (vtable slot 27): loads the base
// field-modifier data, the use-direction flag and the direction.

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
struct NiPSysDragFieldModifier
{
	char pad00[0x50];
	bool useDirection;   // +0x50
	char pad51[3];
	NiPoint3 direction;  // +0x54
};

void NiPSysFieldModifier_LoadBinary(NiPSysDragFieldModifier* self, NiStream* stream);

void NiPSysDragFieldModifier_LoadBinary(NiPSysDragFieldModifier* self, NiStream* stream)
{
	NiPSysFieldModifier_LoadBinary(self, stream);
	char value;
	StreamRead(stream, &value, 1);
	self->useDirection = value != 0;
	NiPoint3_LoadBinary(&self->direction, stream);
}
}   // namespace f4m_141c6e1f0

// @f4 0x141c6e250
// NiPSysDragFieldModifier::LinkObject   nipsysdragfieldmodifier.cpp:274
namespace f4m_141c6e260 {
// src: PC_PDB_2019 0x141c6e260
class NiStream;

// src: PC_PDB_2019 0x141c80410
class NiPSysFieldModifier
{
public:
    virtual void LinkObject(NiStream& kStream);
};

class NiPSysDragFieldModifier : public NiPSysFieldModifier
{
public:
    virtual void LinkObject(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c6e260
void NiPSysDragFieldModifier::LinkObject(NiStream& kStream)
{
    NiPSysFieldModifier::LinkObject(kStream);
}
}   // namespace f4m_141c6e260

// @f4 0x141c6e260
// NiPSysDragFieldModifier::RegisterStreamables   nipsysdragfieldmodifier.cpp:279
namespace f4m_141c6e270 {
void NiPSysFieldModifier_RegisterStreamables();

void NiPSysDragFieldModifier_RegisterStreamables(void)
{
    NiPSysFieldModifier_RegisterStreamables();
    return;
}
}   // namespace f4m_141c6e270

// @f4 0x141c6e270
// NiPSysDragFieldModifier::SaveBinary   nipsysdragfieldmodifier.cpp:284
namespace f4m_141c6e280 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
void NiPSysFieldModifier_SaveBinary();
void NiPoint3_SaveBinary(uint64_t, uint64_t);

void NiPSysDragFieldModifier_SaveBinary(int64_t argument1,int64_t argument2)



{

  int64_t *value1;

  int64_t value2;

  uint8_t auStackX_8 [8];

  

  NiPSysFieldModifier_SaveBinary();

  auStackX_8[0] = *(uint8_t *)(argument1 + 0x50);

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(auStackX_8), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  NiPoint3_SaveBinary((uint64_t)(argument1 + 0x54),(uint64_t)(argument2));

  return;

}
}   // namespace f4m_141c6e280

// @f4 0x141c6e350
// NiPSysDragFieldModifier::CreateObject   nipsysdragfieldmodifier.cpp:258
namespace f4m_141c6e360 {
struct SavedState_141c6e360
{
    unsigned int value;
};

struct Object_141c6e360
{
    const void* vtable;      // 0x00
    uint8_t unk08[0x48];
    uint8_t unk50;
    uint8_t unk51[3];
    float unk54;
    float unk58;
    float unk5c;
};

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern const char DAT_142e291a8;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern __declspec(thread) unsigned int etMemContextS;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
void NiPSysFieldModifier_ctor(Object_141c6e360* object);

Object_141c6e360* NiPSysDragFieldModifier_CreateObject()
{
    SavedState_141c6e360 saved;
    saved.value = etMemContextS;
    etMemContextS = 0x3e;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Object_141c6e360* object = (Object_141c6e360*)MemoryManager_Allocate(&DAT_1438cc980, 0x60, 0, false);
    if (object)
    {
        NiPSysFieldModifier_ctor(object);
        object->unk50 = 0;
        object->vtable = &DAT_142e291a8;
        object->unk54 = NiPoint3_ZERO;
        object->unk58 = DAT_145c08da4;
        object->unk5c = DAT_145c08da8;
    }
    etMemContextS = saved.value;
    return object;
}
}   // namespace f4m_141c6e360

// @f4 0x141c6e420
// NiPSysDragFieldModifier::NiPSysDragFieldModifier   nipsysdragfieldmodifier.cpp:30
namespace f4m_141c6e430 {
uint64_t NiPSysFieldModifier_ctor_2(float, uint64_t, uint64_t, uint64_t, float, uint8_t, float);

extern unsigned char DAT_142e291a8[];

uint64_t NiPSysDragFieldModifier_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, float arg5, uint64_t arg6, float arg7, uint64_t arg8, uint64_t arg9)
{
    NiPSysFieldModifier_ctor_2(arg5, arg2, arg3, arg4, arg5, static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg6))), arg7);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e291a8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x50) = static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg8)));
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg9);
    *reinterpret_cast<uint32_t*>(arg1 + 0x54) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg9 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg9 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x5c) = value8;
    return arg1;
}
}   // namespace f4m_141c6e430

// @f4 0x141c6e950
// NiPSysDragFieldModifier::ProcessClone   nipsysdragfieldmodifier.cpp:231
namespace f4m_141c6e960 {
// NiPSysDragFieldModifier::ProcessClone (vtable slot 32): the clone takes the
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

struct NiPSysDragFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysDragFieldModifier_ProcessClone(NiPSysDragFieldModifier* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysDragFieldModifier* dest = (NiPSysDragFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c6e960

// @f4 0x141c6ea60
// NiPSysDragFieldModifier::NiPSysDragFieldModifier   nipsysdragfieldmodifier.cpp:35
namespace f4m_141c6ea70 {
extern const void* const DAT_142e291a8[];
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct FieldModifier
{
    const void* dispatch;
    uint8_t modifierState[0x28];
    void* fieldName;
    void* fieldObject;
    bool useMaximumDistance;
    float magnitude;
    float attenuation;
    float maximumDistance;
};

void NiPSysFieldModifier_ctor(FieldModifier* modifier);

struct DragFieldModifier : FieldModifier
{
    bool useDirection;
    float directionX;
    float directionY;
    float directionZ;

    DragFieldModifier* NiPSysDragFieldModifier_ctor_2();
};

DragFieldModifier* DragFieldModifier::NiPSysDragFieldModifier_ctor_2()
{
    NiPSysFieldModifier_ctor(this);
    useDirection = false;
    dispatch = DAT_142e291a8;
    directionX = NiPoint3_ZERO;
    directionY = DAT_145c08da4;
    directionZ = DAT_145c08da8;
    return this;
}
}   // namespace f4m_141c6ea70

// @f4 0x141c6eac0
// NiPSysDragFieldModifier::UpdateNoAttenuationNoDirNoDist   nipsysdragfieldmodifier.cpp:141
namespace f4m_141c6ead0 {
// The unit scalar used by the clamp.  src: reasoned name
extern "C" const float DAT_142c48d60;

// The fill vector used when the weight reaches one.  src: reasoned name
extern "C" const float NiPoint3_ZERO;
extern "C" const float DAT_145c08da4;
extern "C" const float DAT_145c08da8;

// A three-component vector.  src: reasoned name
struct Vec3 {
    float x;
    float y;
    float z;
};

// Scales the vector.  src: reasoned name
inline Vec3 operator*(const Vec3& value, float scale)
{
    Vec3 result;
    result.x = value.x * scale;
    result.y = value.y * scale;
    result.z = value.z * scale;
    return result;
}

// One particle: its position at 0, and the time offset at 0x14.
// src: reasoned name
struct Particle {
    Vec3 position;  // 0x00
    float pad0c;    // 0x0c
    float pad10;    // 0x10
    float offset;   // 0x14
    float pad18;    // 0x18
    float pad1c;    // 0x1c
};

// The particle array: a 16-bit count at 0x14 and the data pointer at 0x90.
// src: reasoned name
struct ParticleArray {
    uint8_t pad00[0x14];
    uint16_t count;        // 0x14
    uint8_t pad16[0x90 - 0x16];
    Particle* particles;   // 0x90
};

// The effect that scales the particle positions.  src: reasoned name
struct Effect {
    uint8_t pad00[0x38];
    float scale;   // 0x38
};

// Fades the particle positions towards the array origin.
// src: reasoned name
void Effect_FadeParticles(Effect* self, float value, ParticleArray* array)
{
    uint16_t i = 0;
    if (i >= array->count)
        return;

    const float limit = DAT_142c48d60;

    do {
        Particle* particle = &array->particles[i];

        float weight = value - particle->offset;
        if (!(weight >= 0.0f))
            weight = 0.0f;
        weight = weight * self->scale;

        if (!(weight >= limit)) {
            float scale = limit - weight;
            particle->position = particle->position * scale;
        } else {
            particle->position.x = NiPoint3_ZERO;
            particle->position.y = DAT_145c08da4;
            particle->position.z = DAT_145c08da8;
        }

        ++i;
    } while (i < array->count);
}
}   // namespace f4m_141c6ead0

// @f4 0x141c6eeb0
// CreateNS_NiPSysDragFieldModifier::Create   nipsysdragfieldmodifier.cpp:258
namespace f4m_141c6eec0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysDragFieldModifier_CreateObject();

void CreateNS_NiPSysDragFieldModifier_Create(void)
{
    NiPSysDragFieldModifier_CreateObject();
    return;
}
}   // namespace f4m_141c6eec0

// @f4 0x141c6eed0
// NiPSysDragFieldModifier::`scalar deleting destructor'
namespace f4m_141c6eee0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysDragFieldModifier_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c6eee0

// @f4 0x141c6ef30
// NiPSysDragFieldModifier::GetRTTI   nipsysdragfieldmodifier.h:28
namespace f4m_141c6ef40 {
struct NiRTTI;
extern const NiRTTI NiPSysDragFieldModifier_ms_RTTI;

class NiPSysDragFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysDragFieldModifier::GetRTTI() const
{
    return &NiPSysDragFieldModifier_ms_RTTI;
}
}   // namespace f4m_141c6ef40

// @f4 0x142af31a0
// `dynamic initializer for 'NiPSysDragFieldModifier::ms_RTTI''   nipsysdragfieldmodifier.cpp:21
namespace f4m_142af31b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysDragFieldModifier_ms_RTTI;
extern TypeInfo NiPSysFieldModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysDragFieldModifier type by name.  src: STRING "NiPSysDragFieldModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysDragFieldModifier_ms_RTTI, "NiPSysDragFieldModifier", &NiPSysFieldModifier_ms_RTTI);
}
}   // namespace f4m_142af31b0
