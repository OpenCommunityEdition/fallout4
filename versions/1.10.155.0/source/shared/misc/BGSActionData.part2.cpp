#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include "BSTArray.h"

// @f4 0x14016a9d0
// ActionInput::CopyTo   bgsactiondata.cpp:53
namespace f4m_14016a9e0 {
struct BSHandleRefObject; // src: PDB 1.10.155

struct RefCountVtbl // src: PDB 1.10.155
{
    void (*dtr)(BSHandleRefObject* self);        // +0 dtr_NiRefObject
    void (*deleteThis)(BSHandleRefObject* self); // +8 DeleteThis
};

struct BSHandleRefObject // src: PDB 1.10.155
{
    RefCountVtbl* vftable;      // +0x00
    volatile long m_uiRefCount; // +0x08
};

struct TESObjectREFR // src: PDB 1.10.155
{
    char pad_0[0x20];
    BSHandleRefObject handleRef; // +0x20
};

struct NiPointerRef // src: PDB 1.10.155
{
    TESObjectREFR* object; // +0
};

struct ActionInput // src: PDB 1.10.155
{
    void* vftable;            // +0x00
    NiPointerRef spRef;       // +0x08
    NiPointerRef spTargetRef; // +0x10
    void* pAction;            // +0x18
    int ePriority;            // +0x20

    // Copy one action input into another, sharing the referenced objects. // src: PDB 1.10.155
    void CopyTo(ActionInput* arDest);
};

void ActionInput::CopyTo(ActionInput* arDest)
{
    TESObjectREFR* newRef = this->spRef.object;
    TESObjectREFR* oldRef = arDest->spRef.object;
    if (oldRef != newRef)
    {
        if (newRef)
            _InterlockedIncrement(&newRef->handleRef.m_uiRefCount);
        arDest->spRef.object = newRef;
        if (oldRef)
        {
            BSHandleRefObject* handle = &oldRef->handleRef;
            if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3FF) == 0)
                handle->vftable->deleteThis(handle);
        }
    }

    TESObjectREFR* newTarget = this->spTargetRef.object;
    TESObjectREFR* oldTarget = arDest->spTargetRef.object;
    if (oldTarget != newTarget)
    {
        if (newTarget)
            _InterlockedIncrement(&newTarget->handleRef.m_uiRefCount);
        arDest->spTargetRef.object = newTarget;
        if (oldTarget)
        {
            BSHandleRefObject* handle = &oldTarget->handleRef;
            if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3FF) == 0)
                handle->vftable->deleteThis(handle);
        }
    }

    arDest->pAction = this->pAction;
    arDest->ePriority = this->ePriority;
}
}   // namespace f4m_14016a9e0
