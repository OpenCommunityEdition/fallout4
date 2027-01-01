#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <Windows.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <string.h>

// @f4 0x1402b9fb0
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<NiPointe   bstbtree.h:461
namespace f4m_1402b9fc0 {
// src: PC_PDB_2019 0x1402b9fc0

// The engine's reference-counted base: vtable first, the count at +8, and
// DeleteThis on vtable slot 1 (the destructor holds slot 0).
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) {}
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    unsigned int DecRefCount() { return (unsigned int)_InterlockedDecrement((long*)&m_uiRefCount); }
private:
    unsigned int m_uiRefCount;
};

class bhkNPCollisionObject : public NiRefObject
{
};

// A pointer that keeps the object alive (the shape the PDB calls NiPointer).
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& arRHS) : m_pObject(arRHS.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer& operator=(const NiPointer& arRHS)
    {
        m_pObject = arRHS.m_pObject;
        T* pObject = arRHS.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
        return *this;
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject && pObject->DecRefCount() == 0)
            pObject->DeleteThis();
    }
    T* m_pObject;
};

// The scrap arena allocator the policy is built on.
struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int auiSize) const;

    void* m_pArena;
};

// src: RTTI (class key); the set the collision objects are kept in.
template <class T>
struct BSTScrapSet
{
    struct Entry
    {
        T m_Value;
    };
};

template <class T_Key, class T_Value, class T_Entry, class T_Allocator, unsigned int N, bool B>
class BSTBTreePolicy : public T_Allocator
{
public:
    struct Node
    {
        T_Entry Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    // The entry handed up to a parent after an insert, plus the node that was
    // split off to the right of it.
    struct EntryAccum
    {
        EntryAccum() : m_pNode(NULL) {}
        T_Entry m_Entry;
        Node* m_pNode;
    };

    struct NoOpFunctor
    {
    };

    // Wraps the caller's previous-value functor and counts the entries the
    // insert really added (cleared when a duplicate was found).
    template <class T_Functor>
    struct PreviousValueInvokedDetect
    {
        PreviousValueInvokedDetect(T_Functor& arFunctor) : pFunctor(&arFunctor), uiNewEntries(1) {}
        T_Functor* pFunctor;
        unsigned int uiNewEntries;
    };

private:
    template <class T_Functor>
    bool InsertEntry(Node*& arpNode, const T_Key& arKey, const T_Value& arValue, T_Functor& arFunctor, bool abRequireUnique);

    // The walk itself, which reports through aruiheightModified whether the tree
    // grew and hands any split-off entry up through arAccum.
    template <class T_Functor>
    bool InsertEntry(Node* apNode, unsigned int& aruiheightModified, EntryAccum& arAccum, const T_Key& arKey, const T_Value& arValue, T_Functor& arFunctor, bool abRequireUnique);

public:
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};


// The insert that grows the tree: a fresh root above the old one, holding one
// entry, the old root on its left and the node split off on its right.
template <class T_Key, class T_Value, class T_Entry, class T_Allocator, unsigned int N, bool B>
template <class T_Functor>
bool BSTBTreePolicy<T_Key, T_Value, T_Entry, T_Allocator, N, B>::InsertEntry(Node*& arpNode, const T_Key& arKey, const T_Value& arValue, T_Functor& arFunctor, bool abRequireUnique)
{
    EntryAccum accum;
    unsigned int uiheightModified = 0;
    PreviousValueInvokedDetect<T_Functor> pvhid(arFunctor);

    Node* pOldRoot = arpNode;
    bool bInserted = this->template InsertEntry<PreviousValueInvokedDetect<T_Functor> >(pOldRoot, uiheightModified, accum, arKey, arValue, pvhid, abRequireUnique);
    if (uiheightModified)
    {
        Node* pNewRoot = pAvailNodes;
        if (pNewRoot)
        {
            pAvailNodes = pNewRoot->pNodes[0];
        }
        else
        {
            pNewRoot = (Node*)Allocate(128);
            uiAllocatedSize += 6;
        }
        pNewRoot->uiUsedEntries = 1;
        pNewRoot->pNodes[0] = pOldRoot;
        pNewRoot->Entries[0] = accum.m_Entry;
        pNewRoot->pNodes[1] = accum.m_pNode;
        arpNode = pNewRoot;
    }
    uiActiveEntry += pvhid.uiNewEntries;
    return bInserted;
}

template bool BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry, BSTObjectArenaScrapAlloc, 128, false>::InsertEntry<BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry, BSTObjectArenaScrapAlloc, 128, false>::NoOpFunctor>(Node*& arpNode, const NiPointer<bhkNPCollisionObject>& arKey, const NiPointer<bhkNPCollisionObject>& arValue, NoOpFunctor& arFunctor, bool abRequireUnique);
}   // namespace f4m_1402b9fc0
