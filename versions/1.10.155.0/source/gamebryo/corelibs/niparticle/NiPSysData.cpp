#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <atomic>
#include <intrin.h>
#include "NiRefObject.h"
#include <stddef.h>
#include <new>

// @f4 0x141c637c0
// NiPSysData::CreateClone   nipsysdata.cpp:133
namespace f4m_141c637d0 {
// NiPSysData::CreateClone (vtable slot 26): makes a new particle-system data
// object on the game heap (memory context 0x3E) and copies the members into it.

extern __declspec(thread) uint32_t etMemContextS;

struct NiObject;
struct NiCloningProcess;

struct NiPSysData
{
	void* vtbl;
	char pad08[0x88];
	void* particleInfo;     // +0x90
	void* rotationSpeeds;   // +0x98
	uint32_t addedCount;    // +0xA0
	char padA4[0xC];
};

extern void* DAT_142e27528;  // NiPSysData vtable

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiParticlesData_ctor(void* memory);
void NiPSysData_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_141c637d0
{
	explicit ContextSave_FUN_141c637d0(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

NiObject* NiPSysData_CreateClone(NiPSysData* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c637d0 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysData), 0, false);
	NiPSysData* clone;
	if (memory) {
		NiParticlesData_ctor(memory);
		clone = (NiPSysData*)memory;
		clone->vtbl = &DAT_142e27528;
		clone->particleInfo = 0;
		clone->rotationSpeeds = 0;
		clone->addedCount = 0;
	} else
		clone = 0;
	NiPSysData_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c637d0

// @f4 0x141c63f30
// NiPSysData::LinkObject   nipsysdata.cpp:319
namespace f4m_141c63f40 {
void NiParticlesData_LinkObject();

void NiPSysData_LinkObject(void)
{
    NiParticlesData_LinkObject();
    return;
}
}   // namespace f4m_141c63f40

// @f4 0x141c63f40
// NiPSysData::RegisterStreamables   nipsysdata.cpp:324
namespace f4m_141c63f50 {
void NiParticlesData_RegisterStreamables();

void NiPSysData_RegisterStreamables(void)
{
    NiParticlesData_RegisterStreamables();
    return;
}
}   // namespace f4m_141c63f50

// @f4 0x141c63f50
// NiPSysData::SaveBinary   nipsysdata.cpp:329
namespace f4m_141c63f60 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
void NiParticlesData_SaveBinary();

void NiPSysData_SaveBinary(int64_t argument1,int64_t argument2)



{

  int64_t *value1;

  int64_t value2;

  uint8_t auStackX_8 [8];

  

  NiParticlesData_SaveBinary();

  auStackX_8[0] = *(int64_t *)(argument1 + 0x98) != 0;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(auStackX_8), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  return;

}
}   // namespace f4m_141c63f60

// @f4 0x141c640a0
// NiPSysData::CreateObject   nipsysdata.cpp:266
namespace f4m_141c640b0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class NiObject_FUN_141bd3000 {
public:
    NiObject_FUN_141bd3000() throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
};

struct DataTail {
    void* first;
    void* second;
    uint32_t count;
    DataTail() : first(0), second(0), count(0) {}
};

class NiPSysData : public NiObject_FUN_141bd3000 {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    NiPSysData() {}
    virtual ~NiPSysData() {}
    DataTail tail; // +0x90
    uint32_t pad;
};

NiPSysData* NiPSysData_CreateObject()
{
    ContextSave context(0x3e);
    NiPSysData* data = new NiPSysData();
    context.Restore();
    return data;
}
}   // namespace f4m_141c640b0

// @f4 0x141c642a0
// NiPSysData::~NiPSysData   nipsysdata.cpp:49
namespace f4m_141c642b0 {
extern uint8_t DAT_142e27528[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void NiFree(uint64_t);
extern void NiParticlesData_dtor(uint64_t);

void NiPSysData_dtor(uint64_t *argument1)
{
  uint64_t value1;

  value1 = argument1[0x12];
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e27528);
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
  NiFree((uint64_t)(argument1[0x13]));
  NiParticlesData_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_141c642b0

// @f4 0x141c64310
// NiPSysData::Replace   nipsysdata.cpp:59
namespace f4m_141c64320 {
struct Object;

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void NiPSysData_Replace(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u90;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u90 = auiArg1;
}
}   // namespace f4m_141c64320

// @f4 0x141c64380
// NiPSysData::ReplaceRotationSpeeds   nipsysdata.cpp:69
namespace f4m_141c64390 {
uint64_t NiFree(uint64_t);

uint64_t NiPSysData_ReplaceRotationSpeeds(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    const uint64_t callResult1 = NiFree(value1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = arg2;
    return callResult1;
}
}   // namespace f4m_141c64390

// @f4 0x141c643c0
// NiPSysData::RemoveParticle   nipsysdata.cpp:75
namespace f4m_141c643d0 {
// src: modding community (Gamebryo NiParticleInfo: velocity, age, life span, last update, generation, code; 32 bytes)
struct NiParticleInfo {
    NiParticleInfo& operator=(const NiParticleInfo& other)
    {
        velocity[0] = other.velocity[0];
        velocity[1] = other.velocity[1];
        velocity[2] = other.velocity[2];
        age = other.age;
        lifeSpan = other.lifeSpan;
        lastUpdate = other.lastUpdate;
        generation = other.generation;
        code = other.code;
        unk1C = other.unk1C;
        unk1E = other.unk1E;
        return *this;
    }

    float velocity[3];    // 00
    float age;            // 0C
    float lifeSpan;       // 10
    float lastUpdate;     // 14
    uint16_t generation;  // 18
    uint16_t code;        // 1A
    uint16_t unk1C;
    uint16_t unk1E;
};

// src: RTTI (.?AVNiPSysData@@); fields from this function, names from the modding community (Gamebryo)
class NiPSysData {
public:
    virtual ~NiPSysData();

    void* unk08;
    uint32_t unk10;
    uint16_t activeCount;              // 14
    uint16_t unk16;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    NiParticleInfo* particleInfo;      // 90
    float* rotationSpeeds;             // 98
};

void NiParticlesData_RemoveParticle(NiPSysData* data, uint16_t index);  // NiParticlesData::RemoveParticle

// src: modding community (NiParticlesData::RemoveParticle, slot 42, overridden by NiPSysData) and RTTI. Removes the
// particle at index by moving the last particle's data into its place.
void RemoveParticle(NiPSysData* data, uint16_t index)
{
    uint16_t last = data->activeCount - 1;
    NiParticlesData_RemoveParticle(data, index);
    if (index != last) {
        data->particleInfo[index] = data->particleInfo[last];
        if (data->rotationSpeeds) {
            data->rotationSpeeds[index] = data->rotationSpeeds[last];
        }
    }
}
}   // namespace f4m_141c643d0

// @f4 0x141c64490
// NiPSysData::ResolveAddedParticles   nipsysdata.cpp:93
namespace f4m_141c644a0 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern "C" const NiPoint3 NiPoint3_ZERO;  // Zero position.

class NiParticlesData {
public:
    virtual ~NiParticlesData();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void RemoveParticle(unsigned short index);

private:
    char m_objectAndVertexCounts[0xC];

protected:
    unsigned short m_usActive;

private:
    char m_geometryState[0x22];

protected:
    NiPoint3* m_pkVertex;

private:
    char m_vertexAndParticleArrays[0x50];
};

class NiPSysData : public NiParticlesData {
public:
    virtual void ResolveAddedParticles();

private:
    void* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

// src: PC_PDB_2019 0x141c644a0
void NiPSysData::ResolveAddedParticles() {
    if (m_usActive < m_usAddedParticlesBase) {
        unsigned short index = m_usActive;
        m_usActive = m_usAddedParticlesBase + m_usNumAddedParticles;
        for (; index < m_usAddedParticlesBase; ++index) {
            if (m_usActive <= m_usAddedParticlesBase)
                break;
            RemoveParticle(index);
        }
        if (index < m_usAddedParticlesBase)
            m_usActive = index;

        for (unsigned int position = m_usAddedParticlesBase; position < m_usActive; ++position)
            m_pkVertex[position] = NiPoint3_ZERO;
    } else {
        m_usActive += m_usNumAddedParticles;
    }
    m_usNumAddedParticles = 0;
    m_usAddedParticlesBase = m_usActive;
}
}   // namespace f4m_141c644a0

// @f4 0x141c64590
// NiPSysData::NiPSysData   nipsysdata.cpp:45
namespace f4m_141c645a0 {
struct Object
{
	void** pVtable;
	char pad08[0x88];
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned int ua0;
};
extern void* DAT_142e27528[];
void NiParticlesData_ctor(Object* apThis);

Object* NiPSysData_ctor(Object* apThis)
{
	NiParticlesData_ctor(apThis);
	apThis->pVtable = DAT_142e27528;
	apThis->u90 = 0;
	apThis->u98 = 0;
	apThis->ua0 = 0;
	return apThis;
}
}   // namespace f4m_141c645a0

// @f4 0x141c645d0
// CreateNS_NiPSysData::Create   nipsysdata.cpp:266
namespace f4m_141c645e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysData_CreateObject();

void CreateNS_NiPSysData_Create(void)
{
    NiPSysData_CreateObject();
    return;
}
}   // namespace f4m_141c645e0

// @f4 0x141c64630
// NiPSysData::`scalar deleting destructor'
namespace f4m_141c64640 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct NiPSysData;  // src: PDB 1.10.155

void NiPSysData_dtor(NiPSysData* obj);                    // NiPSysData::~NiPSysData
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool shouldFree);  // MemoryManager::Deallocate
void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);     // MemoryManager::UpdateInitState

// NiPSysData::`scalar deleting destructor' (virtual slot 0)  // src: PDB 1.10.155
NiPSysData* NiPSysData_scalar_deleting_destructor(NiPSysData* self, int flags)
{
    NiPSysData_dtor(self);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141c64640

// @f4 0x141c64690
// NiPSysData::AddParticle   nipsysdata.inl:38
namespace f4m_141c646a0 {
class NiParticlesData {
public:
    virtual ~NiParticlesData();

    uint8_t pad08[0x0A];
    unsigned short m_usVertices;
    unsigned short m_usActiveVertices;
    uint8_t pad16[0x7A];
};

class NiPSysData : public NiParticlesData {
public:
    virtual unsigned short AddParticle();

    void* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

// src: PC_PDB_2019 0x141c646a0
unsigned short NiPSysData::AddParticle() {
    if (m_usNumAddedParticles == 0) {
        m_usAddedParticlesBase = m_usActiveVertices;
        if (m_usAddedParticlesBase < m_usVertices) {
            m_usNumAddedParticles = 1;
            return m_usAddedParticlesBase;
        }
    } else if (m_usAddedParticlesBase + m_usNumAddedParticles < m_usVertices) {
        return static_cast<unsigned short>(m_usAddedParticlesBase + m_usNumAddedParticles++);
    }

    return 0xFFFF;
}
}   // namespace f4m_141c646a0

// @f4 0x141c646f0
// NiPSysData::GetRTTI   nipsysdata.h:29
namespace f4m_141c64700 {
struct NiRTTI;
extern const NiRTTI NiPSysData_ms_RTTI;

class NiPSysData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysData::GetRTTI() const
{
    return &NiPSysData_ms_RTTI;
}
}   // namespace f4m_141c64700

// @f4 0x141c64700
// NiParticlesData::QInitialRotationFromVelocity   niparticlesdata.h:110
namespace f4m_141c64710 {
struct Object;

struct Object
{
	char pad00[0x8c];
	unsigned short u8c;
};



unsigned int NiParticlesData_QInitialRotationFromVelocity(Object* apThis)
{

	return (apThis->u8c >> 1) & 1;
}
}   // namespace f4m_141c64710

// @f4 0x141c64710
// NiParticlesData::QSpeedToAspectEnabled   niparticlesdata.h:121
namespace f4m_141c64720 {
struct Object;

struct Object
{
	char pad00[0x8c];
	unsigned short u8c;
};



unsigned int NiParticlesData_QSpeedToAspectEnabled(Object* apThis)
{

	return (apThis->u8c >> 8) & 1;
}
}   // namespace f4m_141c64720

// @f4 0x141c64720
// NiParticlesData::QVelocityOrientation   niparticlesdata.h:99
namespace f4m_141c64730 {
struct Object;

struct Object
{
	char pad00[0x8c];
	unsigned short u8c;
};



unsigned int NiParticlesData_QVelocityOrientation(Object* apThis)
{

	return apThis->u8c & 1;
}
}   // namespace f4m_141c64730

// @f4 0x141c64730
// NiParticlesData::SetAspectRatio   niparticlesdata.h:95
namespace f4m_141c64740 {
struct Self141c64740 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; int f078;
    float value;
};

// src: reasoned - float accessor at offset 0x7c
void NiParticlesData_SetAspectRatio(Self141c64740* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141c64740

// @f4 0x141c64740
// NiParticlesData::SetInitialRotationFromVelocity   niparticlesdata.h:114
namespace f4m_141c64750 {
// NiParticlesData_SetInitialRotationFromVelocity: sets or clears flag 0x2 of the 16-bit flags at +0x8C.
// src: reasoned (name unknown)
struct Object_141c64750 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint32_t unk88;  // 88
    uint16_t flags;  // 8C

    void NiParticlesData_SetInitialRotationFromVelocity(bool a_set);
};

void Object_141c64750::NiParticlesData_SetInitialRotationFromVelocity(bool a_set)
{
    if (a_set) {
        flags |= 0x2;
    } else {
        flags &= ~0x2;
    }
}
}   // namespace f4m_141c64750

// @f4 0x141c64760
// NiParticlesData::SetSpeedToAspectAspect2   niparticlesdata.h:136
namespace f4m_141c64770 {
// NiParticlesData_SetSpeedToAspectAspect2: sets the float at +0x80.
// src: reasoned (name unknown)
struct Object_141c64770 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    float    value;  // 80

    void NiParticlesData_SetSpeedToAspectAspect2(float a_value);
};

void Object_141c64770::NiParticlesData_SetSpeedToAspectAspect2(float a_value)
{
    value = a_value;
}
}   // namespace f4m_141c64770

// @f4 0x141c64770
// NiParticlesData::SetSpeedToAspectEnabled   niparticlesdata.h:125
namespace f4m_141c64780 {
// NiParticlesData_SetSpeedToAspectEnabled: sets or clears flag 0x100 of the 16-bit flags at +0x8C.
// src: reasoned (name unknown)
struct Object_141c64780 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint32_t unk88;  // 88
    uint16_t flags;  // 8C

    void NiParticlesData_SetSpeedToAspectEnabled(bool a_set);
};

void Object_141c64780::NiParticlesData_SetSpeedToAspectEnabled(bool a_set)
{
    if (a_set) {
        flags |= 0x100;
    } else {
        flags &= ~0x100;
    }
}
}   // namespace f4m_141c64780

// @f4 0x141c64790
// NiParticlesData::SetSpeedToAspectSpeed1   niparticlesdata.h:144
namespace f4m_141c647a0 {
// NiParticlesData_SetSpeedToAspectSpeed1: sets the float at +0x84.
// src: reasoned (name unknown)
struct Object_141c647a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint32_t unk80;  // 80
    float    value;  // 84

    void NiParticlesData_SetSpeedToAspectSpeed1(float a_value);
};

void Object_141c647a0::NiParticlesData_SetSpeedToAspectSpeed1(float a_value)
{
    value = a_value;
}
}   // namespace f4m_141c647a0

// @f4 0x141c647a0
// NiParticlesData::SetSpeedToAspectSpeed2   niparticlesdata.h:152
namespace f4m_141c647b0 {
// NiParticlesData_SetSpeedToAspectSpeed2: sets the float at +0x88.
// src: reasoned (name unknown)
struct Object_141c647b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    float    value;  // 88

    void NiParticlesData_SetSpeedToAspectSpeed2(float a_value);
};

void Object_141c647b0::NiParticlesData_SetSpeedToAspectSpeed2(float a_value)
{
    value = a_value;
}
}   // namespace f4m_141c647b0

// @f4 0x141c647b0
// NiParticlesData::SetVelocityOrientation   niparticlesdata.h:103
namespace f4m_141c647c0 {
// NiParticlesData_SetVelocityOrientation: sets or clears flag bit 0 of the 16-bit flags at +0x8c.

struct FlaggedNode
{
    void NiParticlesData_SetVelocityOrientation(bool a_set);

    unsigned char pad00[0x8c];
    uint16_t flags;
};

void FlaggedNode::NiParticlesData_SetVelocityOrientation(bool a_set)
{
    if (a_set) {
        flags |= 1;
    } else {
        flags &= 0xfffe;
    }
}
}   // namespace f4m_141c647c0

// @f4 0x142af2aa0
// `dynamic initializer for 'NiPSysData::ms_RTTI''   nipsysdata.cpp:20
namespace f4m_142af2ab0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysData_ms_RTTI;
extern TypeInfo NiParticlesData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysData type by name.  src: STRING "NiPSysData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysData_ms_RTTI, "NiPSysData", &NiParticlesData_ms_RTTI);
}
}   // namespace f4m_142af2ab0
