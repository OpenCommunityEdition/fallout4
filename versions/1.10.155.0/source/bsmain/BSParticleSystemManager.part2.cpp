#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>
#include "BSTArray.h"
#include "NiObject.h"

// @f4 0x141cd5a60
// BSParticleSystemManager::BSParticleSystemManager   bsparticlesystemmanager.cpp:34
namespace f4m_141cd5a70 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A scene graph node with children.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiNode {
public:
    NiNode(uint32_t childCount);
    virtual ~NiNode();

    uint8_t unknown08[0x138];
};

// Keeps the particle systems drawn together.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSParticleSystemManager : public NiNode {
public:
    BSParticleSystemManager();

    ~BSParticleSystemManager();
    BSTArray systems;
};

// src: modding community (Buffout 4 PDB)
BSParticleSystemManager::BSParticleSystemManager() : NiNode(0)
{
}
}   // namespace f4m_141cd5a70

// @f4 0x141cd6450
// BSParticleSystemManager::MakeMasterParticleSystem   bsparticlesystemmanager.cpp:758
namespace f4m_141cd6460 {
class NiAVObject
{
public:
    virtual ~NiAVObject();
};

class NiNode : public NiAVObject
{
};

extern char DAT_1438cc980[1];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* apBuffer, unsigned int* apInitFence);

class BSMasterParticleSystem : public NiNode
{
public:
    uint8_t pad08[0x178];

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
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void AttachEmitter(NiNode* apBaseNode, bool abFlag);

    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0x10, true);
    }

    BSMasterParticleSystem();
    void UpdateParticleSystemList();
};

extern bool BSParticleSystemManager_CheckEmitterRecurse(NiAVObject* apBaseNode, BSMasterParticleSystem* apMaster);
extern bool BSParticleSystemManager_ReplaceEmitterRecurse(NiAVObject* apBaseNode, BSMasterParticleSystem* apMaster);

class BSParticleSystemManager : public NiNode
{
public:
    static BSMasterParticleSystem* MakeMasterParticleSystem(NiNode* apBaseNode);
};

// src: PC_PDB_2019 0x141cd6460
BSMasterParticleSystem* BSParticleSystemManager::MakeMasterParticleSystem(NiNode* apBaseNode)
{
    BSMasterParticleSystem* pMaster = nullptr;

    if (BSParticleSystemManager_CheckEmitterRecurse(apBaseNode, nullptr))
    {
        pMaster = new BSMasterParticleSystem();
        BSParticleSystemManager_ReplaceEmitterRecurse(apBaseNode, pMaster);
        pMaster->AttachEmitter(apBaseNode, true);
        pMaster->UpdateParticleSystemList();
    }

    return pMaster;
}
}   // namespace f4m_141cd6460
