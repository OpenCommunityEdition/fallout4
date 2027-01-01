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
