#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include <string.h>
#include <new>

// @f4 0x14016d150
// <lambda_0761635c854b0bda2f30403de9e3d05c>::operator()   bgsanimaudiostatemanager.cpp:126
namespace f4m_14016d160 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// The captures of the lambda that drops the sounds the reference no longer plays: the reference, by reference.
struct Unknown14016def0Lambda {
    explicit Unknown14016def0Lambda(NiPointer<TESObjectREFR>& arspRef) : rspRef(arspRef) {}

    NiPointer<TESObjectREFR>& rspRef;
};

// The sounds of one reference by animation event name.  src: PC_PDB_2019 (BSTScatterTable<BSFixedString,BSTSmartPointer<AnimSoundEntry> >), modding community (layout)
class Unknown14016d160SoundTable {
public:
    // src: PC_PDB_2019 0x14016def0 (BSTScatterTableBase<...>::ConditionalRemoveImpl<lambda>)
    void BSTScatterTableBase_ConditionalRemoveImpl(const Unknown14016def0Lambda& aFunctor);

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    void* sentinel;
    void* unk20;
    void* entries;
};

// The animation sounds of one reference.  src: PC_PDB_2019 (RefAnimSounds, in an anonymous namespace)
class Unknown14016d160RefAnimSounds {
public:
    // src: PC_PDB_2019 0x1401710c0 (RefAnimSounds::StopAllSounds)
    void RefAnimSounds_StopAllSounds();

    uint32_t uiRefCount;
    Unknown14016d160SoundTable kSounds;
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<RefAnimSounds,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// The lambda that updates the sounds of each reference; it has no captures.
struct Unknown14016d160Lambda {
    // Drops the sounds a live reference no longer plays, or stops all of them and removes a reference that is gone.
    BSContainer::ForEachResult lambda_0761635c_op_call(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, BSTSmartPointer<Unknown14016d160RefAnimSounds>& arspSounds, bool& arRemoveRef) const;
};

// src: PC_PDB_2019 0x14016d160 (a lambda's operator())
BSContainer::ForEachResult Unknown14016d160Lambda::lambda_0761635c_op_call(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, BSTSmartPointer<Unknown14016d160RefAnimSounds>& arspSounds, bool& arRemoveRef) const
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref) {
        arspSounds->kSounds.BSTScatterTableBase_ConditionalRemoveImpl(Unknown14016def0Lambda(spref));
    } else {
        arspSounds->RefAnimSounds_StopAllSounds();
        arRemoveRef = true;
    }
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace f4m_14016d160

// @f4 0x14016d480
// `anonymous namespace'::GetDescriptorForTag   bgsanimaudiostatemanager.cpp:195
namespace f4m_14016d490 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class BGSSoundDescriptorForm;
class TESActorBase;
class EquippedItem;

// src: PC_PDB_2019 (TESBoundObject: GetSoundForTag in vtable slot 93)
class TESBoundObject : public TESForm
{
public:
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual BGSSoundDescriptorForm* GetSoundForTag(const BSFixedString& arTag) const;   // slot 93 (+0x2e8)
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TESActorBase* GetLevCreaTemplate(unsigned int auiIndex) const;
};

// src: PC_PDB_2019 (TESActorBase)
class TESActorBase : public TESBoundObject
{
};

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(const char* apName);
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: data.objectReference at 0xe0, spExtraList at 0x100)
class TESObjectREFR : public TESForm
{
public:
    char cBases[0xe0 - sizeof(TESForm)];
    TESBoundObject* pObjectReference;
    char cData[0x18];
    ExtraDataList* spExtraList;
};

class AIProcess;

// src: PC_PDB_2019 (Actor: pCurrentProcess at 0x300)
class Actor : public TESObjectREFR
{
public:
    char cActor[0x300 - sizeof(TESObjectREFR)];
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

    AIProcess* pCurrentProcess;
};

namespace
{
    // The sound lookup run on each equipped weapon.
    struct SoundForTagFunctor
    {
        BGSSoundDescriptorForm*& rpSound;
        const BSFixedString& rTag;
    };

}

// Passes the equipped items of one form type to the functor.
template <class F>
struct EquippedTypeFilter
{
    const unsigned char& rcType;
    const F* const& rpFunctor;
};

void BSTArray_ForEach(BSTArray<EquippedItem>* apItems, const EquippedTypeFilter<SoundForTagFunctor>& arFilter);   // BSTArray<EquippedItem>::ForEach<lambda>

// src: PC_PDB_2019 (AIProcess, 232 bytes)
class AIProcess
{
public:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock();                  // AIProcess::GetEquippedItemArray (its lock)
    BSTArray<EquippedItem>* AIProcess_GetEquippedItemArray();      // AIProcess::GetEquippedItemArray

    // Runs the functor on the equipped items of a form type, under the equipped items' lock.
    template <class F>
    void ForEachEquippedItemOfType(unsigned char acType, const F& arFunctor)
    {
        const F* const pFunctor = &arFunctor;
        BSAutoLock<BSSpinLock> kLock(AIProcess_GetEquippedItemArrayLock());
        BSTArray<EquippedItem>* pItems = AIProcess_GetEquippedItemArray();
        if (pItems)
        {
            const EquippedTypeFilter<F> kFilter = { acType, pFunctor };
            BSTArray_ForEach(pItems, kFilter);
        }
    }
};

namespace
{
    // The sound for the tag: from the actor's equipped weapon, else from its base object, else the sound named by the tag.
    // src: PC_PDB_2019 0x14016d490
    BGSSoundDescriptorForm* GetDescriptorForTag(TESObjectREFR& arRef, const BSFixedString& arTag)
    {
        BGSSoundDescriptorForm* psound = 0;
        Actor* pActor = arRef.cFormType == 0x41 ? static_cast<Actor*>(&arRef) : 0;
        AIProcess* pProcess = pActor ? pActor->GetCurrentProcess() : 0;
        if (pProcess)
        {
            const SoundForTagFunctor kFunctor = { psound, arTag };
            pProcess->ForEachEquippedItemOfType(0x2b, kFunctor);
        }
        if (!psound)
        {
            TESBoundObject* pObject = arRef.spExtraList->GetLevCreaTemplate(0);
            if (!pObject)
                pObject = arRef.pObjectReference;
            psound = pObject ? pObject->GetSoundForTag(arTag) : 0;
            if (!psound)
                psound = BGSAudio::GetSoundDescriptor(arTag.QString());
        }
        return psound;
    }
}
}   // namespace f4m_14016d490

// @f4 0x14016dcf0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatter   bstscattertable.h:1181
namespace f4m_14016dd00 {
class lambda_0d39bfce63e7ffad3cb80d3f85470f55;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer; assignment bound in the symbol map)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks: an entry is the key/value storage, then the chain pointer)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    ~BSTScatterTableEntry();

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

// (the string table's hash is not used here)
template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
};

template <class T, class Handle>
struct BSTScatterTableDefaultHashPolicy<BSPointerHandle<T, Handle> >
{
    unsigned int operator()(const BSPointerHandle<T, Handle>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey.iBits, 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (kept copy e.g. 0x141735b20)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }
    static void DestructEntry(Entry* apEntry) { apEntry->~Entry(); }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
};

// src: reasoned name (the iterators' common base with a user destructor)
// Q14: the destructor gives the iterator the game's home slot (curr is stored after each step and reloaded after the
// interlocked release)
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Entry Entry;

    // src: PC_PDB_2019 (BSTScatterTableBase<>::Iterator: the current slot and the end of the table)
    struct Iterator : public BSTIteratorBase
    {
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // Q14: member-wise assignment (the implicit one copies the removal result through a stack temporary)
        Iterator& operator=(const Iterator& arOther)
        {
            pEntry = arOther.pEntry;
            pEnd = arOther.pEnd;
            return *this;
        }
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    Iterator begin()
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiCapacity;
            pEntry = Kernel::GetOccupied(pEntry, pEnd);
        }
        return Iterator(pEntry, pEnd);
    }
    Iterator end()
    {
        Entry* pEnd = pTable ? pTable + this->uiCapacity : 0;
        return Iterator(pEnd, pEnd);
    }

protected:
    // kept copies e.g. 0x14131ae90
    Iterator RemoveAtImpl(const Iterator& aIter)
    {
        Entry* pEntry = aIter.pEntry;
        if (pEntry)
        {
            Entry* pNext = pEntry->pNext;
            if (pNext)
            {
                if (pNext == this->pSentinel)
                {
                    Entry* pHome = &pTable[(*this)(pEntry->key) & (this->uiCapacity - 1)];
                    if (pHome != pEntry)
                    {
                        while (pHome->pNext != pEntry)
                            pHome = pHome->pNext;
                        pHome->pNext = this->pSentinel;
                    }
                    pNext = pEntry;
                    ++pEntry;
                }
                else
                {
                    pEntry->key = pNext->key;
                    pEntry->value = pNext->value;
                    pEntry->pNext = pNext->pNext;
                    if (pNext < pEntry)
                        ++pEntry;
                }
                Kernel::DestructEntry(pNext);
                ++this->uiFree;
            }
            pEntry = Kernel::GetOccupied(pEntry, aIter.pEnd);
        }
        return Iterator(pEntry, aIter.pEnd);
    }

public:
    // ConditionalRemoveImpl<lambda_0d39bfce63e7ffad3cb80d3f85470f55> (out of line; the lambda type cannot be named in the map)
    void BSTScatterTableBase_ConditionalRemoveImpl(const lambda_0d39bfce63e7ffad3cb80d3f85470f55& aFunctor);

protected:
    template <class Functor>
    void ConditionalRemoveImpl(const Functor& aFunctor)
    {
        Iterator curr = begin();
        const Iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != last && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(curr->key, curr->value, bshouldDelete);
            if (bshouldDelete)
                curr = RemoveAtImpl(curr);
            else
                ++curr;
        }
    }

public:
    void* pAllocatorPad;        // 0x18
    Entry* pTable;              // 0x20
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>: one pointer, released through the handle reference count)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, Manager>: GetSmartPointer bound in the symbol map)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace
{
class AnimSoundEntry;
}
typedef BSTSmartPointer<AnimSoundEntry, BSTSmartPointerIntrusiveRefCount> AnimSoundEntryPtr;
typedef BSTScatterTableTraits<BSFixedString, AnimSoundEntryPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, AnimSoundEntryPtr, BSTScatterTableDefaultKVStorage> >, 8>
    AnimSoundTableTraits;

// The closure of the lambda that drops the sounds of one reference (captures the reference by address; out of line).
class lambda_0d39bfce63e7ffad3cb80d3f85470f55
{
public:
    NiPointer<TESObjectREFR>* pspRef;
};

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::RefAnimSounds: reference count, then its sound table at +8)
class RefAnimSounds
{
public:
    void StopAllSounds();

    long uiRefCount;                                    // 0x00
    unsigned int uiPad04;                               // 0x04
    BSTScatterTableBase<AnimSoundTableTraits> kSounds;  // 0x08
};
}

typedef BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount> RefAnimSoundsPtr;

// The closure of the lambda the reference table is pruned with (captureless, inlined).
class lambda_0761635c854b0bda2f30403de9e3d05c
{
public:
    BSContainer::ForEachResult operator()(const ObjectRefHandle& ahRef, const RefAnimSoundsPtr& aspSounds, bool& abshouldDelete) const
    {
        NiPointer<TESObjectREFR> spRef;
        ObjectRefHandle hRef = ahRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
        if (spRef)
        {
            lambda_0d39bfce63e7ffad3cb80d3f85470f55 kFunctor = { &spRef };
            aspSounds->kSounds.BSTScatterTableBase_ConditionalRemoveImpl(kFunctor);
        }
        else
        {
            aspSounds->StopAllSounds();
            abshouldDelete = true;
        }
        return BSContainer::kContinue;
    }
};

typedef BSTScatterTableTraits<ObjectRefHandle, RefAnimSoundsPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<ObjectRefHandle>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectRefHandle, RefAnimSoundsPtr, BSTScatterTableDefaultKVStorage> >, 8>
    RefSoundsTableTraits;

// src: PC_PDB_2019 0x14016dd00
template void BSTScatterTableBase<RefSoundsTableTraits>::ConditionalRemoveImpl<lambda_0761635c854b0bda2f30403de9e3d05c>(
    const lambda_0761635c854b0bda2f30403de9e3d05c& aFunctor);
}   // namespace f4m_14016dd00

// @f4 0x14016ec00
// BSStringUtilities::Split<BSFixedString,BSScrapArrayAllocator>   bsstringutilities.h:33
namespace f4m_14016ec10 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14016ec10Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The empty string.
extern const char DAT_142c4bb83[];

// The engine heap.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer members)
class MemoryManager {
public:
    // A block of scrap memory freed when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(BSFixedString&& arString);
    ~BSFixedString();

    const char* pString;
};

// A BSTArray<BSFixedString, BSScrapArrayAllocator>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown14016ec10Array {
    // BSTArray<BSFixedString,BSScrapArrayAllocator>::Add, out of line.  src: PC_PDB_2019 0x140039980
    uint32_t BSTArray_Add(BSFixedString&& amValue);

    void Clear()
    {
        if (allocator.data) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Push(BSFixedString&& item)
    {
        Unknown14016ec10Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        BSFixedString* slot = static_cast<BSFixedString*>(allocator.data) + index;
        if (slot) {
            new (slot) BSFixedString(static_cast<BSFixedString&&>(item));
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Splits the string at every character of apSplitOn into arSplitStrings; with abAllowEmptyFields, separators that
// follow each other, and separators at either end, give empty strings.
// src: PC_PDB_2019 0x14016ec10 (BSStringUtilities::Split<BSFixedString,BSScrapArrayAllocator>)
void BSStringUtilities_Split(const char* apString, const char* apSplitOn, Unknown14016ec10Array& arSplitStrings, bool abAllowEmptyFields)
{
    uint32_t length = static_cast<uint32_t>(strlen(apString)) + 1;
    MemoryManager::AutoScrapBuffer buff(length, 8);
    char* text = static_cast<char*>(buff.pPtr);
    strcpy_s(text, length, apString);
    arSplitStrings.Clear();
    if (abAllowEmptyFields && length > 1 && apSplitOn && *apString == *apSplitOn) {
        arSplitStrings.BSTArray_Add(BSFixedString(DAT_142c4bb83));
    }
    char* ptokContext = nullptr;
    for (char* token = strtok_s(text, apSplitOn, &ptokContext); token; token = strtok_s(nullptr, apSplitOn, &ptokContext)) {
        arSplitStrings.Push(BSFixedString(token));
        if (abAllowEmptyFields) {
            while (*ptokContext && strchr(apSplitOn, *ptokContext)) {
                *ptokContext = '\0';
                arSplitStrings.Push(BSFixedString(ptokContext));
                ++ptokContext;
            }
        }
    }
    if (abAllowEmptyFields && length > 1 && strchr(apSplitOn, apString[length - 2])) {
        arSplitStrings.BSTArray_Add(BSFixedString(DAT_142c4bb83));
    }
}
}   // namespace f4m_14016ec10

// @f4 0x14016fef0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:209
namespace f4m_14016ff00 {
// The engine's interned string; its copy constructor lives in the shared
// symbol map.  src: reasoned name (shared symbol map)
class BSFixedString {
public:
    void* data;  // +0x00
    BSFixedString(const BSFixedString& aOther);
};

// A reference counted object whose count is its first field.  src: reasoned name
struct RefCountedObject {
    volatile long refCount;  // +0x00
};

// A pointer that adds a reference when copied.  src: reasoned name
struct RefPointer {
    RefCountedObject* object;  // +0x00

    RefPointer(const RefPointer& aOther)
    {
        object = aOther.object;
        if (aOther.object)
            _InterlockedIncrement(&aOther.object->refCount);
    }
};

// What the initializer fills in.  src: reasoned name
struct InitTarget {
    BSFixedString name;   // +0x00
    RefPointer pointer;   // +0x08
    void* value;          // +0x10

    InitTarget(void* aValue, const BSFixedString& aName, const RefPointer& aPointer)
        : name(aName), pointer(aPointer), value(aValue)
    {
    }
};

// Constructs the target in place from a value, a name and a shared pointer.
// src: reasoned name
void InitTarget_Construct(InitTarget* self, void* value, const BSFixedString& name, const RefPointer& pointer)
{
    new (self) InitTarget(value, name, pointer);
}
}   // namespace f4m_14016ff00
