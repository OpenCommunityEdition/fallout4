#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include <new>

// @f4 0x141c493f0
// BSRotAccumTransfInterpolator::CreateClone   bsrotaccumtransfinterpolator.cpp:120
namespace f4m_141c49400 {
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

class NiObject : public NiRefObject
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
};

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

extern const NiQuaternion NiQuaternion_IDENTITY;   // NiQuaternion::IDENTITY

// the transform data a NiTransformInterpolator starts from (named as in the shared symbol map)
struct NiRefData_141c200d0;

class NiTransformInterpolator : public NiObject
{
public:
    NiTransformInterpolator(NiRefData_141c200d0* apData);
    void CopyMembers(NiTransformInterpolator* apDest, NiCloningProcess& arCloning);
    char cUnk10[0x38];
};

class BSRotAccumTransfInterpolator : public NiTransformInterpolator
{
public:
    BSRotAccumTransfInterpolator() : NiTransformInterpolator(0), m_kRotation(NiQuaternion_IDENTITY) {}
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    void CopyMembers(BSRotAccumTransfInterpolator* apDest, NiCloningProcess& arCloning)
    {
        NiTransformInterpolator::CopyMembers(apDest, arCloning);
        apDest->m_kRotation = m_kRotation;
    }
    NiQuaternion m_kRotation;
};

// src: PC_PDB_2019 0x141c49400
NiObject* BSRotAccumTransfInterpolator::CreateClone(NiCloningProcess& arCloning)
{
    MemoryContextScope kContext(0x74);
    BSRotAccumTransfInterpolator* pkClone = new BSRotAccumTransfInterpolator;
    CopyMembers(pkClone, arCloning);
    return pkClone;
}
}   // namespace f4m_141c49400
