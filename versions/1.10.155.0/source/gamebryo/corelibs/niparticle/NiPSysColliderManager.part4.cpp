#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x141c6d3c0
// NiPSysColliderManager::CreateObject   nipsyscollidermanager.cpp:131
namespace f4m_141c6d3d0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_141c6d3d0
{
    explicit ScopedMemoryContext_141c6d3d0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141c6d3d0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

// Stand-in for NiPSysCollider base (src: RTTI); its constructor is NiPSysModifier_ctor.
class NiPSysColliderManager_Base_FUN_141c65180
{
public:
    NiPSysColliderManager_Base_FUN_141c65180() throw();
    virtual ~NiPSysColliderManager_Base_FUN_141c65180();

    char pad08[0x30 - 0x8];
};

struct Ptr_141c6d3d0 { Ptr_141c6d3d0() throw() : p(0) {} void* p; };

// src: RTTI (class name)
class NiPSysColliderManager : public NiPSysColliderManager_Base_FUN_141c65180
{
public:
    NiPSysColliderManager() throw();
    virtual ~NiPSysColliderManager();

    Ptr_141c6d3d0 collider;     // 0x30
};

NiPSysColliderManager::NiPSysColliderManager() throw()
    : NiPSysColliderManager_Base_FUN_141c65180()
{
}

NiPSysColliderManager* NiPSysColliderManager_CreateObject()
{
    ScopedMemoryContext_141c6d3d0 scope(0x3e);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x38, 0, false);
    return memory ? new (memory) NiPSysColliderManager() : 0;
}
}   // namespace f4m_141c6d3d0

// @f4 0x141c6d480
// NiPSysColliderManager::NiPSysColliderManager   nipsyscollidermanager.cpp:27
namespace f4m_141c6d490 {
extern uint8_t DAT_142e28e88[];
uint64_t BSFixedString_ctor(uint64_t);
void NiPSysModifier_ctor_2(uint64_t, uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

uint64_t * NiPSysColliderManager_ctor(uint64_t *argument1,uint64_t argument2,int64_t argument3)

{
  uint64_t value1;
  uint8_t auStackX_8 [8];
  
  value1 = BSFixedString_ctor((uint64_t)(auStackX_8));
  NiPSysModifier_ctor_2((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(5000));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  *argument1 = (uint64_t)DAT_142e28e88;
  argument1[6] = argument3;
  if (argument3 != 0) {
        _InterlockedIncrement((long *)((int *)(argument3 + 8)));
  }
  return argument1;
}
}   // namespace f4m_141c6d490

// @f4 0x141c6d4e0
// NiPSysColliderManager::Update   nipsyscollidermanager.cpp:41
namespace f4m_141c6d4f0 {
class NiAVObject;
class NiNode;
class NiStream;
class NiCloningProcess;
class NiColorA;
class NiPSysData;
class NiPSysModifier;
class NiPSysSpawnModifier;
struct NiRTTI;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiObject* AsSwitchNode();
    virtual NiObject* AsFadeNode();
    virtual NiObject* AsMultiBoundNode();
    virtual NiObject* AsGeometry();
    virtual NiObject* AsTriStrips();
    virtual NiObject* AsTriShape();
    virtual NiObject* AsDynamicTriShape();
    virtual NiObject* AsMeshLODTriShape();
    virtual NiObject* QueryType13();
    virtual NiObject* AsSubIndexTriShape();
    virtual NiObject* QueryType15();
    virtual NiObject* QueryType16();
    virtual NiObject* QueryType17();
    virtual NiObject* QueryType18();
    virtual NiObject* QueryType19();
    virtual NiObject* QueryType20();
    virtual NiObject* QueryType21();
    virtual NiObject* QueryType22();
    virtual NiObject* QueryType23();
    virtual NiObject* QueryType24();
    virtual NiObject* QueryType25();
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void* GetControllerManager();
    virtual void* GetStreamableBlock();
    virtual void LinkStreamableBlock(NiStream& stream);
    virtual void* GetGroup() const;
};

template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiParticleInfo
{
public:
    NiPoint3 m_kVelocity;
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
    unsigned short m_usGeneration;
    unsigned short m_usCode;
    short m_sSubtextureStep;
    unsigned short m_usSubtextureSteps;
};

class __declspec(align(16)) NiParticlesData : public NiObject
{
public:
    unsigned short GetActiveVertexCount() const { return m_usActive; }

private:
    unsigned char m_particleCounts[4];
    unsigned short m_usActive;
    unsigned char m_particleData[0x7a];
};

class NiPSysData : public NiParticlesData
{
public:
    NiParticleInfo* GetParticleInfo() const { return m_pkParticleInfo; }

private:
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

class NiParticles : public NiObject
{
    unsigned char m_particleGeometry[0x160];
};

class NiParticleSystem : public NiParticles
{
public:
    float GetLastTime() const { return m_fLastTime; }

private:
    struct ModifierList
    {
        struct Link;
        Link* head;
        Link* tail;
        unsigned int count;
    } m_kModifierList;

    float fLODEmitScale;
    float fLODLastEmitScale;
    float fLODSizeScale;
    float fEmitScale;
    float m_fLastTime;
};

class NiPSysModifier : public NiObject
{
public:
    virtual bool Update(float time, NiPSysData* data, NiPoint3* positions, NiPoint3* velocities,
                        NiColorA* colors) = 0;

protected:
    const char* m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiPSysCollider : public NiObject
{
public:
    virtual NiPSysCollider* Resolve(float lastTime, float& collisionTime, NiPSysData* data,
                                    unsigned short index, const NiPoint3& position) = 0;
    virtual void Update(float time, NiPSysData* data, unsigned short index, NiPoint3* positions,
                        NiPoint3* velocities, NiColorA* colors);
    virtual void SetResolveConstants() = 0;
};

class NiPSysColliderManager : public NiPSysModifier
{
public:
    virtual bool Update(float time, NiPSysData* data, NiPoint3* positions, NiPoint3* velocities,
                        NiColorA* colors);

private:
    NiPointer<NiPSysCollider> m_spColliders;
};

// src: PC_PDB_2019 0x141c6d4f0
bool NiPSysColliderManager::Update(float time, NiPSysData* data, NiPoint3* positions,
                                   NiPoint3* velocities, NiColorA* colors)
{
    if (m_spColliders && data->GetActiveVertexCount() > 0)
        m_spColliders->SetResolveConstants();

    for (unsigned short index = 0; index < data->GetActiveVertexCount(); ++index) {
        const float lastTime = m_pkTarget->GetLastTime();
        float collisionTime = time;
        NiPSysCollider* collider;
        if (m_spColliders &&
            (collider = m_spColliders->Resolve(lastTime, collisionTime, data, index, positions[index])))
            collider->Update(time, data, index, positions, velocities, colors);
        else
            collisionTime = lastTime;
        data->GetParticleInfo()[index].m_fLastUpdate = collisionTime;
    }
    return true;
}
}   // namespace f4m_141c6d4f0

// @f4 0x142af30c0
// `dynamic initializer for 'NiPSysColliderManager::ms_RTTI''   nipsyscollidermanager.cpp:21
namespace f4m_142af30d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysColliderManager_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysColliderManager type by name.  src: STRING "NiPSysColliderManager"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysColliderManager_ms_RTTI, "NiPSysColliderManager", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af30d0
