#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include <new>
#include "BSFixedString.h"

// @f4 0x141c69ed0
// NiPSysAgeDeathModifier::CreateClone   nipsysagedeathmodifier.cpp:104
namespace f4m_141c69ee0 {
// NiPSysAgeDeathModifier::CreateClone (vtable slot 26): makes a new modifier on
// the game heap (memory context 0x3E), copies the base modifier members, then
// copies the spawn-on-death flag.

extern __declspec(thread) uint32_t etMemContextS;

struct NiCloningProcess;

struct NiPSysAgeDeathModifier
{
	void* vtbl;
	char pad08[0x28];
	bool spawnOnDeath;      // +0x30
	char pad31[7];
	void* spawnModifier;    // +0x38
};

extern void* DAT_142e28818;  // NiPSysAgeDeathModifier vtable

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifier_ctor(void* memory);
void NiPSysModifier_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_141c69ee0
{
	explicit ContextSave_FUN_141c69ee0(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

NiObject* NiPSysAgeDeathModifier_CreateClone(NiPSysAgeDeathModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c69ee0 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysAgeDeathModifier), 0, false);
	NiPSysAgeDeathModifier* clone;
	if (memory) {
		NiPSysModifier_ctor(memory);
		clone = (NiPSysAgeDeathModifier*)memory;
		clone->spawnOnDeath = false;
		clone->vtbl = &DAT_142e28818;
		clone->spawnModifier = 0;
	} else
		clone = 0;
	NiPSysModifier_CopyMembers(self, clone, cloning);
	clone->spawnOnDeath = self->spawnOnDeath;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c69ee0

// @f4 0x141c69fb0
// NiPSysAgeDeathModifier::CopyMembers   nipsysagedeathmodifier.cpp:108
namespace f4m_141c69fc0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned char u30;
};

struct Arg1
{
	char pad00[0x30];
	unsigned char u30;
};

void NiPSysModifier_CopyMembers();

void NiPSysAgeDeathModifier_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysModifier_CopyMembers();
	unsigned char v0 = apThis->u30;
	apArg1->u30 = (unsigned char)v0;
}
}   // namespace f4m_141c69fc0

// @f4 0x141c69fe0
// NiPSysAgeDeathModifier::LoadBinary   nipsysagedeathmodifier.cpp:144
namespace f4m_141c69ff0 {
// NiPSysAgeDeathModifier::LoadBinary (vtable slot 27): loads the base
// modifier data, the spawn-on-death flag and the spawn modifier link.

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
struct NiPSysAgeDeathModifier
{
	char pad00[0x18];
	uint32_t order;           // +0x18
	char pad1C[0x30 - 0x1C];
	bool spawnOnDeath;        // +0x30
};

void NiPSysModifier_LoadBinary(NiPSysAgeDeathModifier* self, NiStream* stream);

void NiPSysAgeDeathModifier_LoadBinary(NiPSysAgeDeathModifier* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	char value;
	StreamRead(stream, &value, 1);
	self->spawnOnDeath = value != 0;
	NiStream_ReadLinkID(stream);
	self->order = 0;
}
}   // namespace f4m_141c69ff0

// @f4 0x141c6a050
// NiPSysAgeDeathModifier::LinkObject   nipsysagedeathmodifier.cpp:155
namespace f4m_141c6a060 {
struct ObjectStream;
struct ParticleSystem;
struct NiPSysSpawnModifier;

struct ParticleModifier
{
    void* dispatch;
    uint32_t references;
    const char* name;
    uint32_t order;
    ParticleSystem* target;
    bool active;
};

struct AgeDeathModifier : ParticleModifier
{
    bool spawnOnDeath;
    NiPSysSpawnModifier* spawnModifier;
};

void NiPSysModifier_LinkObject(ParticleModifier* modifier, ObjectStream* stream);
NiPSysSpawnModifier* NiStream_GetObjectFromLinkID(ObjectStream* stream);

void NiPSysAgeDeathModifier_LinkObject(AgeDeathModifier* modifier, ObjectStream* stream)
{
    NiPSysModifier_LinkObject(modifier, stream);
    modifier->spawnModifier = NiStream_GetObjectFromLinkID(stream);
}
}   // namespace f4m_141c6a060

// @f4 0x141c6a090
// NiPSysAgeDeathModifier::RegisterStreamables   nipsysagedeathmodifier.cpp:162
namespace f4m_141c6a0a0 {
void NiPSysModifier_RegisterStreamables();

void NiPSysAgeDeathModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace f4m_141c6a0a0

// @f4 0x141c6a0a0
// NiPSysAgeDeathModifier::SaveBinary   nipsysagedeathmodifier.cpp:167
namespace f4m_141c6a0b0 {
class OutputStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t Write(const void* data, uint64_t size);

    uint64_t position;
};

class SaveContext {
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
    virtual void Unk0a();
    virtual void WriteObject(void* object);

    uint8_t unk008[0x398];
    OutputStream* stream;
};

struct SavedNode;
void NiPSysModifier_SaveBinary(SavedNode* node, SaveContext* context);

struct SavedNode {
    void NiPSysAgeDeathModifier_SaveBinary(SaveContext* context);

    uint8_t unk00[0x30];
    uint8_t mode;
    uint8_t unk31[7];
    void* child;
};

// Saves the node: base data, the mode byte, then the child link.
void SavedNode::NiPSysAgeDeathModifier_SaveBinary(SaveContext* context) {
    NiPSysModifier_SaveBinary(this, context);
    {
        uint8_t value = mode;
        OutputStream* stream = context->stream;
        stream->position += stream->Write(&value, 1);
    }
    context->WriteObject(child);
}
}   // namespace f4m_141c6a0b0

// @f4 0x141c6a110
// NiPSysAgeDeathModifier::IsEqual   nipsysagedeathmodifier.cpp:175
namespace f4m_141c6a120 {
// NiPSysAgeDeathModifier::IsEqual (vtable slot 31): equal when the base
// modifier data matches, the spawn-on-death flag is the same and both spawn
// modifiers are equal (or both missing).
struct NiPSysAgeDeathModifier
{
	char pad00[0x30];
	bool spawnOnDeath;        // +0x30
	char pad31[7];
	NiObject* spawnModifier;  // +0x38
};

bool NiPSysModifier_IsEqual(NiPSysAgeDeathModifier* self, NiPSysAgeDeathModifier* other);

bool NiPSysAgeDeathModifier_IsEqual(NiPSysAgeDeathModifier* self, NiPSysAgeDeathModifier* other)
{
	if (!NiPSysModifier_IsEqual(self, other))
		return false;
	if (other->spawnOnDeath != self->spawnOnDeath)
		return false;
	if (other->spawnModifier && !self->spawnModifier || !other->spawnModifier && self->spawnModifier)
		return false;
	if (other->spawnModifier && self->spawnModifier && !other->spawnModifier->IsEqual(self->spawnModifier))
		return false;
	return true;
}
}   // namespace f4m_141c6a120

// @f4 0x141c6a190
// NiPSysAgeDeathModifier::CreateObject   nipsysagedeathmodifier.cpp:141
namespace f4m_141c6a1a0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_141c6a1a0
{
    explicit ScopedMemoryContext_141c6a1a0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141c6a1a0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

// Stand-in for NiPSysCollider base (src: RTTI); its constructor is NiPSysModifier_ctor.
class NiPSysModifier_FUN_141c65180
{
public:
    NiPSysModifier_FUN_141c65180() throw();
    virtual ~NiPSysModifier_FUN_141c65180();

    char pad08[0x30 - 0x8];
};

struct Ptr_141c6a1a0 { Ptr_141c6a1a0() throw() : p(0) {} void* p; };

// src: RTTI (class name)
class NiPSysAgeDeathModifier : public NiPSysModifier_FUN_141c65180
{
public:
    NiPSysAgeDeathModifier() throw() : spawnOnDeath(false), spawnModifier(0) {}
    virtual ~NiPSysAgeDeathModifier();

    bool spawnOnDeath;      // 0x30
    void* spawnModifier; // 0x38
};

NiPSysAgeDeathModifier* NiPSysAgeDeathModifier_CreateObject()
{
    ScopedMemoryContext_141c6a1a0 scope(0x3e);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x40, 0, false);
    return memory ? new (memory) NiPSysAgeDeathModifier() : 0;
}
}   // namespace f4m_141c6a1a0

// @f4 0x141c6a250
// NiPSysAgeDeathModifier::NiPSysAgeDeathModifier   nipsysagedeathmodifier.cpp:29
namespace f4m_141c6a260 {
extern uint8_t DAT_142e28818[];
uint64_t BSFixedString_ctor(uint64_t);
void NiPSysModifier_ctor_2(uint64_t, uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

uint64_t *
NiPSysAgeDeathModifier_ctor(uint64_t *argument1,uint64_t argument2,uint8_t argument3,uint64_t argument4)

{
  uint64_t value1;
  uint8_t auStackX_8 [8];
  
  value1 = BSFixedString_ctor((uint64_t)(auStackX_8));
  NiPSysModifier_ctor_2((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(0));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  *(uint8_t *)(argument1 + 6) = argument3;
  *argument1 = (uint64_t)DAT_142e28818;
  argument1[7] = argument4;
  return argument1;
}
}   // namespace f4m_141c6a260

// @f4 0x141c6a450
// NiPSysAgeDeathModifier::ProcessClone   nipsysagedeathmodifier.cpp:115
namespace f4m_141c6a460 {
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

struct Owner_141c6a460 {
    char pad00[0x38];
    NiObject* field;   // +0x38
};

void NiPSysAgeDeathModifier_ProcessClone(Owner_141c6a460* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner_141c6a460* dest = (Owner_141c6a460*)clone;
    if (self->field) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->field, fieldClone);
        dest->field = cloned ? fieldClone : self->field;
    }
}
}   // namespace f4m_141c6a460

// @f4 0x141c6a560
// NiPSysAgeDeathModifier::NiPSysAgeDeathModifier   nipsysagedeathmodifier.cpp:34
namespace f4m_141c6a570 {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned char u30;
	char pad31[0x7];
	unsigned __int64 u38;
};
extern void* DAT_142e28818[];
void NiPSysModifier_ctor(Object* apThis);

Object* NiPSysAgeDeathModifier_ctor_2(Object* apThis)
{
	NiPSysModifier_ctor(apThis);
	apThis->pVtable = DAT_142e28818;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_141c6a570

// @f4 0x141c6a5a0
// CreateNS_NiPSysAgeDeathModifier::Create   nipsysagedeathmodifier.cpp:141
namespace f4m_141c6a5b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysAgeDeathModifier_CreateObject();

void CreateNS_NiPSysAgeDeathModifier_Create(void)
{
    NiPSysAgeDeathModifier_CreateObject();
    return;
}
}   // namespace f4m_141c6a5b0

// @f4 0x141c6a5c0
// NiPSysAgeDeathModifier::`scalar deleting destructor'
namespace f4m_141c6a5d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysAgeDeathModifier_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c6a5d0

// @f4 0x141c6a630
// NiPSysAgeDeathModifier::GetRTTI   nipsysagedeathmodifier.h:25
namespace f4m_141c6a640 {
struct NiRTTI;
extern const NiRTTI NiPSysAgeDeathModifier_ms_RTTI;

class NiPSysAgeDeathModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysAgeDeathModifier::GetRTTI() const
{
    return &NiPSysAgeDeathModifier_ms_RTTI;
}
}   // namespace f4m_141c6a640

// @f4 0x141c6a640
// NiParticleInfo::QLifeSpan   niparticleinfo.h:66
namespace f4m_141c6a650 {
struct Self141c6a650 {
    void* f000; void* f008;
    float value;
};

// src: reasoned - float accessor at offset 0x10
float NiParticleInfo_QLifeSpan(Self141c6a650* self)
{
    return self->value;
}
}   // namespace f4m_141c6a650

// @f4 0x142af2f00
// `dynamic initializer for 'NiPSysAgeDeathModifier::ms_RTTI''   nipsysagedeathmodifier.cpp:22
namespace f4m_142af2f10 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysAgeDeathModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysAgeDeathModifier type by name.  src: STRING "NiPSysAgeDeathModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysAgeDeathModifier_ms_RTTI, "NiPSysAgeDeathModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af2f10
