#include "f4_common.h"
#include "BSTArray.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x14005c1d0
// CellHfCollision::Kill   cellhfcollision.cpp:78
#pragma push_macro("NIOBJ_VSLOT")
namespace f4m_14005c1d0 {
class NiAVObject;
class bhkWorld;

template <class T>
class NiPointer
{
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

#define NIOBJ_VSLOT(n) virtual void VirtualSlot##n();

// NiObject: slots 2..39 (0x10..0x138) are not modelled by name here.
class NiCollisionObject : public NiObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)
    NIOBJ_VSLOT(41) NIOBJ_VSLOT(42) NIOBJ_VSLOT(43) NIOBJ_VSLOT(44) NIOBJ_VSLOT(45)

    NiAVObject* pSceneObject;   // 10
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    virtual void AddToWorld(bhkWorld& arWorld);   // slot 46 (+0x170)
    virtual void RemoveFromWorld();               // slot 47 (+0x178)
};

extern __declspec(thread) int etMemContextS;

struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };

    template <class Container, class Functor>
    ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
    {
        ForEachResult eResult = kContinue;
        typename Container::iterator itBegin = arContainer.begin();
        typename Container::iterator& it = itBegin;
        for (typename Container::iterator itEnd = arContainer.end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != kContinue)
                break;
        }
        return eResult;
    }
}

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }

    T* pItem;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
    void clear()
    {
        if (this->data)
        {
            T* p = (T*)this->data;
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i, ++p)
                p->~T();
            size = 0;
        }
    }
};

typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionArray_14005c1d0;

struct RemoveFunctor_14005c1d0
{
    BSContainer::ForEachResult operator()(NiPointer<bhkNPCollisionObject>& arspObject) const
    {
        arspObject->RemoveFromWorld();
        return BSContainer::kContinue;
    }
};

// the second per-element lambda (detaches the scene object); its ForEach instance is out of line
struct DetachFunctor_14005c1d0
{
};

BSContainer::ForEachResult BSTArray_ForEach(CollisionArray_14005c1d0& arArray, DetachFunctor_14005c1d0& arFunctor);

class CellHfCollision : public NiRefObject
{
public:
    void Kill();

    CollisionArray_14005c1d0 CollisionA;   // 10
};

// src: PC_PDB_2019 0x14005c1d0
void CellHfCollision::Kill()
{
    RemoveFunctor_14005c1d0 kRemove;
    BSContainer::ForEach(CollisionA, kRemove);
    AutoMemContext kMemContext(0x36);
    DetachFunctor_14005c1d0 kDetach;
    BSTArray_ForEach(CollisionA, kDetach);
    CollisionA.clear();
}
}   // namespace f4m_14005c1d0
#pragma pop_macro("NIOBJ_VSLOT")

// @f4 0x14005d190
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::ForEach<<lambda_99ec5571844cefe39206f0680e2ecd46> >   bstarray.h:700
#pragma push_macro("NIOBJ_VSLOT")
namespace f4m_14005d190 {
class bhkWorld;

template <class T>
class NiPointer
{
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

#define NIOBJ_VSLOT(n) virtual void VirtualSlot##n();

// NiObject: slots 2..39 (0x10..0x138) are not modelled by name here.
class NiAVObject;
class NiCollisionObject : public NiObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)
    NIOBJ_VSLOT(41) NIOBJ_VSLOT(42) NIOBJ_VSLOT(43) NIOBJ_VSLOT(44) NIOBJ_VSLOT(45)

    NiAVObject* pSceneObject;   // 10
};

class NiAVObject : public NiObject
{
public:
    void SetCollisionObject(NiCollisionObject* apCollisionObject)
    {
        spCollisionObject = apCollisionObject;
        if (spCollisionObject && spCollisionObject->pSceneObject != this)
            spCollisionObject->SetSceneGraphObject(this);
    }

    char pad010[0x100 - 0x10];
    NiPointer<NiCollisionObject> spCollisionObject;   // 100
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    virtual void AddToWorld(bhkWorld& arWorld);   // slot 46 (+0x170)
    virtual void RemoveFromWorld();               // slot 47 (+0x178)
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };

    template <class Container, class Functor>
    ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
    {
        ForEachResult eResult = kContinue;
        typename Container::iterator itBegin = arContainer.begin();
        typename Container::iterator& it = itBegin;
        for (typename Container::iterator itEnd = arContainer.end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != kContinue)
                break;
        }
        return eResult;
    }
}

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }

    T* pItem;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
    void clear()
    {
        if (this->data)
        {
            T* p = (T*)this->data;
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i, ++p)
                p->~T();
            size = 0;
        }
    }
};

typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionArray_14005d190;

// <lambda_99ec5571844cefe39206f0680e2ecd46> (CellHfCollision::Kill's second pass): unlink each scene object from its
// collision object
struct Lambda_14005d190
{
    BSContainer::ForEachResult operator()(NiPointer<bhkNPCollisionObject>& arspObject) const
    {
        NiAVObject* pSceneObject = arspObject->pSceneObject;
        if (pSceneObject)
            pSceneObject->SetCollisionObject(0);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x14005d190
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::ForEach<<lambda_99ec5571844cefe39206f0680e2ecd46> >
BSContainer::ForEachResult BSTArray_ForEach(CollisionArray_14005d190& arArray, const Lambda_14005d190& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    CollisionArray_14005d190::iterator itBegin = arArray.begin();
    CollisionArray_14005d190::iterator& it = itBegin;
    for (CollisionArray_14005d190::iterator itEnd = arArray.end(); it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_14005d190
#pragma pop_macro("NIOBJ_VSLOT")
