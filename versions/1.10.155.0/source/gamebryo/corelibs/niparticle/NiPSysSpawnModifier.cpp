#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <float.h>

// @f4 0x141c78de0
// NiPSysSpawnModifier::CopyMembers   nipsysspawnmodifier.cpp:253
namespace f4m_141c78df0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned short u30;
	char pad32[0x2];
	unsigned int u34;
	unsigned short u38;
	unsigned short u3a;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

struct Arg1
{
	char pad00[0x30];
	unsigned short u30;
	char pad32[0x2];
	unsigned int u34;
	unsigned short u38;
	unsigned short u3a;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

void NiPSysModifier_CopyMembers();

void NiPSysSpawnModifier_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysModifier_CopyMembers();
	apArg1->u30 = (unsigned short)apThis->u30;
	apArg1->u34 = apThis->u34;
	apArg1->u38 = (unsigned short)apThis->u38;
	apArg1->u3a = (unsigned short)apThis->u3a;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = apThis->u40;
	apArg1->u44 = apThis->u44;
	unsigned int v0 = apThis->u48;
	apArg1->u48 = v0;
}
}   // namespace f4m_141c78df0

// @f4 0x141c78e40
// NiPSysSpawnModifier::LoadBinary   nipsysspawnmodifier.cpp:273
namespace f4m_141c78e50 {
// NiPSysSpawnModifier::LoadBinary (vtable slot 27): loads the base modifier
// data, then the spawn generations, percentage, counts, speed and life values.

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
struct NiPSysSpawnModifier
{
	char pad00[0x30];
	uint16_t numSpawnGenerations;  // +0x30
	char pad32[2];
	float percentageSpawned;       // +0x34
	uint16_t minNumToSpawn;        // +0x38
	uint16_t maxNumToSpawn;        // +0x3A
	float spawnSpeedChaos;         // +0x3C
	float spawnDirChaos;           // +0x40
	float lifeSpan;                // +0x44
	float lifeSpanVar;             // +0x48
};

void NiPSysModifier_LoadBinary(NiPSysSpawnModifier* self, NiStream* stream);

void NiPSysSpawnModifier_LoadBinary(NiPSysSpawnModifier* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	StreamRead(stream, &self->numSpawnGenerations, 2);
	StreamRead(stream, &self->percentageSpawned, 4);
	StreamRead(stream, &self->minNumToSpawn, 2);
	StreamRead(stream, &self->maxNumToSpawn, 2);
	StreamRead(stream, &self->spawnSpeedChaos, 4);
	StreamRead(stream, &self->spawnDirChaos, 4);
	StreamRead(stream, &self->lifeSpan, 4);
	StreamRead(stream, &self->lifeSpanVar, 4);
}
}   // namespace f4m_141c78e50

// @f4 0x141c78f60
// NiPSysSpawnModifier::LinkObject   nipsysspawnmodifier.cpp:287
namespace f4m_141c78f70 {
void NiPSysModifier_LinkObject();

void NiPSysSpawnModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}
}   // namespace f4m_141c78f70

// @f4 0x141c78f70
// NiPSysSpawnModifier::RegisterStreamables   nipsysspawnmodifier.cpp:292
namespace f4m_141c78f80 {
void NiPSysModifier_RegisterStreamables();

void NiPSysSpawnModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace f4m_141c78f80

// @f4 0x141c78f80
// NiPSysSpawnModifier::SaveBinary   nipsysspawnmodifier.cpp:297
namespace f4m_141c78f90 {
uint64_t NiPSysModifier_SaveBinary();
class DispatchInterface141c78f90_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c78f90_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c78f90_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c78f90_8b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c78f90_a9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c78f90_c7 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c78f90_e5 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c78f90_103 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiPSysSpawnModifier_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiPSysModifier_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c78f90_31*>(value2)->Invoke(arg1 + 0x30, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c78f90_4f*>(value6)->Invoke(arg1 + 0x34, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c78f90_6d*>(value10)->Invoke(arg1 + 0x38, 2);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c78f90_8b*>(value14)->Invoke(arg1 + 0x3a, 2);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141c78f90_a9*>(value18)->Invoke(arg1 + 0x3c, 4);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult6);
    const uint64_t value22 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface141c78f90_c7*>(value22)->Invoke(arg1 + 0x40, 4);
    *reinterpret_cast<uint64_t*>(value22 + 0x8) = (*reinterpret_cast<const uint64_t*>(value22 + 0x8) + callResult7);
    const uint64_t value26 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult8 = reinterpret_cast<DispatchInterface141c78f90_e5*>(value26)->Invoke(arg1 + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value26 + 0x8) = (*reinterpret_cast<const uint64_t*>(value26 + 0x8) + callResult8);
    const uint64_t value30 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult9 = reinterpret_cast<DispatchInterface141c78f90_103*>(value30)->Invoke(arg1 + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value30 + 0x8) = (*reinterpret_cast<const uint64_t*>(value30 + 0x8) + callResult9);
    return callResult9;
}
}   // namespace f4m_141c78f90

// @f4 0x141c79130
// NiPSysSpawnModifier::CreateObject   nipsysspawnmodifier.cpp:270
namespace f4m_141c79140 {
// The shared scrap heap and its one-time setup state.
extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;
// Vtable stamped on a freshly created object.  src: RTTI (??_7NiPSysSpawnModifier@@6B@)
extern "C" char DAT_142e2c568;
// Thread-local allocation-context marker at offset 0x9c0.  src: engine TLS slot
extern __declspec(thread) uint32_t etMemContextS;

// Saves and restores the thread-local allocation context around an allocation.
struct AllocationContext {
    uint32_t previous;

    void Enter(uint32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void NiPSysModifier_ctor(void* object);

// NiPSysSpawnModifier stand-in: named fields at their offsets.
struct NiPSysSpawnModifier {
    void* vtable;      // 0x00
    uint64_t unk08;    // 0x08
    uint64_t unk10;    // 0x10
    uint64_t unk18;    // 0x18
    uint64_t unk20;    // 0x20
    uint64_t unk28;    // 0x28
    uint16_t unk30;    // 0x30
    float unk34;       // 0x34
    uint64_t unk38;    // 0x38
    uint64_t unk40;    // 0x40
    uint32_t unk48;    // 0x48
    uint32_t unk4C;    // 0x4C
};

void* NiPSysSpawnModifier_CreateObject()
{
    AllocationContext context;
    context.Enter(0x3e);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x50, 0, false);
    if (memory) {
        NiPSysModifier_ctor(memory);
        NiPSysSpawnModifier* object = (NiPSysSpawnModifier*)memory;
        object->unk34 = 1.0f;
        object->vtable = &DAT_142e2c568;
        object->unk38 = 0x10001;
        object->unk30 = 1;
        object->unk40 = 0;
        object->unk48 = 0;
    }
    context.Leave();
    return memory;
}
}   // namespace f4m_141c79140

// @f4 0x141c79200
// NiPSysSpawnModifier::NiPSysSpawnModifier   nipsysspawnmodifier.cpp:33
namespace f4m_141c79210 {
// src: PC_PDB_2019 0x141c79210
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    void* pData;
};

class NiPSysModifier
{
public:
    virtual ~NiPSysModifier();
    char pad08[0x28];
protected:
    NiPSysModifier(const BSFixedString& kName, unsigned int uiOrder) throw();
};

class NiPSysSpawnModifier : public NiPSysModifier
{
public:
    NiPSysSpawnModifier(const char* pcName, unsigned short usNumSpawnGenerations, float fPercentageSpawned,
        unsigned short usMinNumToSpawn, unsigned short usMaxNumToSpawn, float fSpawnSpeedChaos, float fSpawnDirChaos,
        float fLifeSpan, float fLifeSpanVar);
    virtual ~NiPSysSpawnModifier();

    unsigned short m_usNumSpawnGenerations; // +0x30
    float m_fPercentageSpawned;             // +0x34
    unsigned short m_usMinNumToSpawn;       // +0x38
    unsigned short m_usMaxNumToSpawn;       // +0x3a
    float m_fSpawnSpeedChaos;               // +0x3c
    float m_fSpawnDirChaos;                 // +0x40
    float m_fLifeSpan;                      // +0x44
    float m_fLifeSpanVar;                   // +0x48
};

NiPSysSpawnModifier::NiPSysSpawnModifier(const char* pcName, unsigned short usNumSpawnGenerations, float fPercentageSpawned,
    unsigned short usMinNumToSpawn, unsigned short usMaxNumToSpawn, float fSpawnSpeedChaos, float fSpawnDirChaos,
    float fLifeSpan, float fLifeSpanVar)
    : NiPSysModifier(BSFixedString(pcName), 1000), m_usNumSpawnGenerations(usNumSpawnGenerations), m_fPercentageSpawned(fPercentageSpawned),
      m_usMinNumToSpawn(usMinNumToSpawn), m_usMaxNumToSpawn(usMaxNumToSpawn), m_fSpawnSpeedChaos(fSpawnSpeedChaos),
      m_fSpawnDirChaos(fSpawnDirChaos), m_fLifeSpan(fLifeSpan), m_fLifeSpanVar(fLifeSpanVar)
{
}
}   // namespace f4m_141c79210

// @f4 0x141c792b0
// NiPSysSpawnModifier::Update   nipsysspawnmodifier.cpp:50
namespace f4m_141c792c0 {
class NiPSysSpawnModifier;

bool NiPSysSpawnModifier_Update(const NiPSysSpawnModifier*)
{
    return true;
}
}   // namespace f4m_141c792c0

// @f4 0x141c79320
// NiPSysSpawnModifier::NiPSysSpawnModifier   nipsysspawnmodifier.cpp:40
namespace f4m_141c79330 {
extern "C" void NiPSysModifier_ctor(void* self);
extern "C" void* DAT_142e2c568;

struct NiPSysSpawnModifier_141c79330 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint16_t unk32;
    float unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint64_t unk40;
    uint32_t unk48;
};

extern "C" NiPSysSpawnModifier_141c79330* NiPSysSpawnModifier_ctor(NiPSysSpawnModifier_141c79330* self)
{
    NiPSysModifier_ctor(self);
    self->vtable = &DAT_142e2c568;
    self->unk30 = 1;
    self->unk34 = 1.0f;
    self->unk38 = 0x00010001;
    self->unk3c = 0;
    self->unk40 = 0;
    self->unk48 = 0;
    return self;
}
}   // namespace f4m_141c79330

// @f4 0x141c79370
// CreateNS_NiPSysSpawnModifier::Create   nipsysspawnmodifier.cpp:270
namespace f4m_141c79380 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysSpawnModifier_CreateObject();

void CreateNS_NiPSysSpawnModifier_Create(void)
{
    NiPSysSpawnModifier_CreateObject();
    return;
}
}   // namespace f4m_141c79380

// @f4 0x141c79390
// NiPSysSpawnModifier::`scalar deleting destructor'
namespace f4m_141c793a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysSpawnModifier_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c793a0

// @f4 0x141c793f0
// NiPSysSpawnModifier::GetRTTI   nipsysspawnmodifier.h:23
namespace f4m_141c79400 {
struct NiRTTI;
extern const NiRTTI NiPSysSpawnModifier_ms_RTTI;

class NiPSysSpawnModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysSpawnModifier::GetRTTI() const
{
    return &NiPSysSpawnModifier_ms_RTTI;
}
}   // namespace f4m_141c79400

// @f4 0x142af3cb0
// `dynamic initializer for 'NiPSysSpawnModifier::ms_RTTI''   nipsysspawnmodifier.cpp:20
namespace f4m_142af3cc0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysSpawnModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysSpawnModifier type by name.  src: STRING "NiPSysSpawnModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysSpawnModifier_ms_RTTI, "NiPSysSpawnModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af3cc0
