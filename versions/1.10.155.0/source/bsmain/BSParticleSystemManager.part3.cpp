#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "NiObject.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141cd5960
// BSParticleSystemManager::CreateClone   bsparticlesystemmanager.cpp:781
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141cd5970 {
#define BSTARRAY_SPECIAL_MEMBERS

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// Sets the thread's memory context for the allocations made while it is in scope.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class NiCloningProcess;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class __declspec(align(16)) NiAVObject : public NiObject
{
public:
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0x10, true); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, true); }
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int auiNumChildren);
    void CopyMembers(NiNode* apDest, NiCloningProcess& arCloning);
    char cUnk10[0x130];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class BSParticleSystem;

class BSParticleSystemManager : public NiNode
{
public:
    BSParticleSystemManager() : NiNode(0) {}
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    BSTArray<BSParticleSystem*, BSTArrayHeapAllocator> kParticleSystems;   // +0x140
};

// src: PC_PDB_2019 0x141cd5970
NiObject* BSParticleSystemManager::CreateClone(NiCloningProcess& arCloning)
{
    MemoryContextScope kContext(0x3B);
    BSParticleSystemManager* pkClone = new BSParticleSystemManager;
    NiNode::CopyMembers(pkClone, arCloning);
    return pkClone;
}
}   // namespace f4m_141cd5970
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
