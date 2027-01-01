#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141c7f5f0
// NiPSysVolumeEmitter::CopyMembers   nipsysvolumeemitter.cpp:71
namespace f4m_141c7f600 {
void NiPSysEmitter_CopyMembers();

void NiPSysVolumeEmitter_CopyMembers(void)
{
    NiPSysEmitter_CopyMembers();
    return;
}
}   // namespace f4m_141c7f600

// @f4 0x141c7f600
// NiPSysVolumeEmitter::LoadBinary   nipsysvolumeemitter.cpp:105
namespace f4m_141c7f610 {
// NiPSysVolumeEmitter::LoadBinary (vtable slot 27): loads the base emitter data, then reads
// the link id of the emitter object.

struct NiPSysVolumeEmitter;
struct NiStream;

void NiPSysEmitter_LoadBinary(NiPSysVolumeEmitter* self, NiStream* stream);
void NiStream_ReadLinkID(NiStream* stream);

void NiPSysVolumeEmitter_LoadBinary(NiPSysVolumeEmitter* self, NiStream* stream)
{
	NiPSysEmitter_LoadBinary(self, stream);
	NiStream_ReadLinkID(stream);
}
}   // namespace f4m_141c7f610

// @f4 0x141c7f630
// NiPSysVolumeEmitter::LinkObject   nipsysvolumeemitter.cpp:112
namespace f4m_141c7f640 {
struct Object;

struct Object
{
	char pad00[0x70];
	unsigned __int64 u70;
};

unsigned __int64 NiPSysEmitter_LinkObject();
unsigned __int64 NiStream_GetObjectFromLinkID(unsigned __int64);

void NiPSysVolumeEmitter_LinkObject(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = NiPSysEmitter_LinkObject();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = NiStream_GetObjectFromLinkID(auiArg1);
	unsigned __int64 v1 = r1;
	apThis->u70 = v1;
}
}   // namespace f4m_141c7f640

// @f4 0x141c7f670
// NiPSysVolumeEmitter::RegisterStreamables   nipsysvolumeemitter.cpp:119
namespace f4m_141c7f680 {
void NiPSysEmitter_RegisterStreamables();

void NiPSysVolumeEmitter_RegisterStreamables(void)
{
    NiPSysEmitter_RegisterStreamables();
    return;
}
}   // namespace f4m_141c7f680

// @f4 0x141c7f680
// NiPSysVolumeEmitter::SaveBinary   nipsysvolumeemitter.cpp:124
namespace f4m_141c7f690 {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned __int64);
};

struct Object
{
	char pad00[0x70];
	unsigned __int64 u70;
};

void NiPSysEmitter_SaveBinary();

void NiPSysVolumeEmitter_SaveBinary(Object* apThis, Arg1* apArg1)
{
	NiPSysEmitter_SaveBinary();
	apArg1->V11(apThis->u70);
}
}   // namespace f4m_141c7f690

// @f4 0x141c7f6c0
// NiPSysVolumeEmitter::IsEqual   nipsysvolumeemitter.cpp:131
namespace f4m_141c7f6d0 {
// NiPSysVolumeEmitter::IsEqual (vtable slot 31): equal when the base emitter
// data matches and both either have or lack an emitter object.

struct NiPSysVolumeEmitter
{
	char pad00[0x70];
	void* emitterObj;  // +0x70
};

bool NiPSysEmitter_IsEqual(NiPSysVolumeEmitter* self, NiPSysVolumeEmitter* other);

bool NiPSysVolumeEmitter_IsEqual(NiPSysVolumeEmitter* self, NiPSysVolumeEmitter* other)
{
	if (!NiPSysEmitter_IsEqual(self, other))
		return false;
	if (self->emitterObj && !other->emitterObj || !self->emitterObj && other->emitterObj)
		return false;
	return true;
}
}   // namespace f4m_141c7f6d0

// @f4 0x141c7f720
// NiPSysVolumeEmitter::ProcessClone   nipsysvolumeemitter.cpp:76
namespace f4m_141c7f730 {
// ProcessClone (vtable slot 32): the clone takes the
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

struct Owner_141c7f730 {
    char pad00[0x70];
    NiObject* fieldObj; // +0x70
};

void NiPSysVolumeEmitter_ProcessClone(Owner_141c7f730* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner_141c7f730* dest = (Owner_141c7f730*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c7f730

// @f4 0x141c7f830
// NiPSysVolumeEmitter::NiPSysVolumeEmitter   nipsysvolumeemitter.cpp:33
namespace f4m_141c7f840 {
class NiColorA
{
public:
    float r, g, b, a;
};

class NiAVObject_141c7f840;

// src: RTTI
class NiPSysEmitter
{
public:
    virtual void Unk00();
    char pad[0x68];

protected:
    NiPSysEmitter(const char* name, uint32_t id, float f1, float f2, float f3, float f4, float f5, float f6,
                  NiColorA color, float g1, float g2, float g3, float g4);
};

// src: RTTI
class NiPSysVolumeEmitter : public NiPSysEmitter
{
public:
    NiPSysVolumeEmitter(const char* name, NiAVObject_141c7f840* emitterObject, float f1, float f2, float f3,
                        float f4, float f5, float f6, NiColorA color, float g1, float g2, float g3, float g4);
    virtual void Unk08();

    NiAVObject_141c7f840* emitterObject;    // 0x70
};

NiPSysVolumeEmitter::NiPSysVolumeEmitter(const char* name, NiAVObject_141c7f840* object, float f1, float f2,
                                         float f3, float f4, float f5, float f6, NiColorA color, float g1,
                                         float g2, float g3, float g4)
    : NiPSysEmitter(name, 1000, f1, f2, f3, f4, f5, f6, color, g1, g2, g3, g4)
{
    emitterObject = object;
}
}   // namespace f4m_141c7f840

// @f4 0x141c7f920
// NiPSysVolumeEmitter::NiPSysVolumeEmitter   nipsysvolumeemitter.cpp:37
namespace f4m_141c7f930 {
struct Object
{
	void** pVtable;
	char pad08[0x68];
	unsigned __int64 uiValue;
};
extern void* DAT_142e2d0a8[];
void NiPSysEmitter_ctor(Object* apThis);

Object* NiPSysVolumeEmitter_ctor(Object* apThis)
{
	NiPSysEmitter_ctor(apThis);
	apThis->pVtable = DAT_142e2d0a8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_141c7f930

// @f4 0x141c7fbf0
// NiPSysVolumeEmitter::`scalar deleting destructor'
namespace f4m_141c7fc00 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Particle-system volume emitter (NiPSysVolumeEmitter).
struct ParticleVolumeEmitter
{
    ParticleVolumeEmitter* NiPSysVolumeEmitter_scalar_deleting_destructor(uint32_t flags);
};

void NiPSysModifier_dtor(ParticleVolumeEmitter* controller);

// Deleting destructor: runs the base destructor and frees the object when asked to.
ParticleVolumeEmitter* ParticleVolumeEmitter::NiPSysVolumeEmitter_scalar_deleting_destructor(uint32_t flags)
{
    NiPSysModifier_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141c7fc00

// @f4 0x141c7fc50
// NiPSysVolumeEmitter::GetRTTI   nipsysvolumeemitter.h:25
namespace f4m_141c7fc60 {
struct NiRTTI;
extern const NiRTTI NiPSysVolumeEmitter_ms_RTTI;

class NiPSysVolumeEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysVolumeEmitter::GetRTTI() const
{
    return &NiPSysVolumeEmitter_ms_RTTI;
}
}   // namespace f4m_141c7fc60

// @f4 0x142af3ff0
// `dynamic initializer for 'NiPSysVolumeEmitter::ms_RTTI''   nipsysvolumeemitter.cpp:21
namespace f4m_142af4000 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysVolumeEmitter_ms_RTTI;
extern TypeInfo NiPSysEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysVolumeEmitter type by name.  src: STRING "NiPSysVolumeEmitter"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysVolumeEmitter_ms_RTTI, "NiPSysVolumeEmitter", &NiPSysEmitter_ms_RTTI);
}
}   // namespace f4m_142af4000
