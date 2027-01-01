#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x141c3d1c0
// NiLookAtController::CreateClone   nilookatcontroller.cpp:125
namespace f4m_141c3d1d0 {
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

class NiAVObject;

// A pointer member whose default constructor clears it.
struct ObjectPointer
{
    ObjectPointer() : pObject(0) {}
    NiAVObject* pObject;
};

class NiTimeController : public NiObject
{
public:
    NiTimeController();
    void CopyMembers(NiTimeController* apDest, NiCloningProcess& arCloning);
    void SetComputeScaledTime(bool abCompute)
    {
        if (abCompute)
            m_uFlags |= 0x40;
        else
            m_uFlags &= ~0x40;
    }
    unsigned short m_uFlags;
    char cUnk12[0x36];
};

class NiLookAtController : public NiTimeController
{
public:
    NiLookAtController() : m_uLookAtFlags(0)
    {
        SetFlip(false);
        SetAxis(0);
        SetComputeScaledTime(false);
    }
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    bool GetFlip() const { return (m_uLookAtFlags & 1) != 0; }
    void SetFlip(bool abFlip)
    {
        if (abFlip)
            m_uLookAtFlags |= 1;
        else
            m_uLookAtFlags &= ~1;
    }
    unsigned short GetAxis() const { return (m_uLookAtFlags & 6) >> 1; }
    void SetAxis(unsigned short ausAxis) { m_uLookAtFlags = (m_uLookAtFlags & ~6) | (ausAxis << 1); }
    void CopyMembers(NiLookAtController* apDest, NiCloningProcess& arCloning)
    {
        NiTimeController::CopyMembers(apDest, arCloning);
        apDest->m_uLookAtFlags = m_uLookAtFlags;
        apDest->SetFlip(GetFlip());
        apDest->SetAxis(GetAxis());
        apDest->m_pkLookAt = m_pkLookAt;
    }
    unsigned short m_uLookAtFlags;
    ObjectPointer m_pkLookAt;
};

// src: PC_PDB_2019 0x141c3d1d0
NiObject* NiLookAtController::CreateClone(NiCloningProcess& arCloning)
{
    MemoryContextScope kContext(0x74);
    NiLookAtController* pkClone = new NiLookAtController;
    CopyMembers(pkClone, arCloning);
    return pkClone;
}
}   // namespace f4m_141c3d1d0
