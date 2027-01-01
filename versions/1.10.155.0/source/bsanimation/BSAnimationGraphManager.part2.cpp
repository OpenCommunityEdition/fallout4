#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <new>

// @f4 0x141607f70
// BSAnimationGraphManager::SetTargets   bsanimationgraphmanager.cpp:126
namespace f4m_141607f80 {
class NiAVObject;
class ScrapHeap;
class BSAnimationGraphChannel;
class BSAnimationGraphEvent;
class BSAnimationGraphManager;

// src: PC_PDB_2019 0x141621bb0, 0x141622180
class BShkbAnimationGraph
{
    friend class BSAnimationGraphManager;

    void SetTargetImpl(NiAVObject& target, bool mapBones);
    NiAVObject* GetTargetImpl() const;
};

// src: PC_PDB_2019 0x141607f80
template <class T>
class BSScrapArray : private BSScrapArrayAllocator, private BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return Data()[index]; }
    const T* Data() const { return static_cast<const T*>(data); }
    uint32_t GetSize() const { return size; }
};

// src: PC_PDB_2019 0x141607f80
template <class T>
class BSTArray : private BSTArrayHeapAllocator, private BSTArrayBase
{
};

// src: PC_PDB_2019 0x141607f80
template <class T>
class BSTSmartPointer
{
    T* pointer;

public:
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }
};

// src: PC_PDB_2019 0x141607f80 and the inline storage selection
template <class T, unsigned InlineCount>
class BSTSmallArray
{
    uint32_t capacity;
    union
    {
        T inlineElements[InlineCount];
        T* heapElements;
    } storage;
    uint32_t size;

    const T* Data() const
    {
        if ((capacity >> 31) != 0)
            return storage.inlineElements;
        return storage.heapElements;
    }

public:
    const T& operator[](uint32_t index) const { return Data()[index]; }
    uint32_t GetSize() const { return size; }
};

// src: PC_PDB_2019 0x141607f80
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PC_PDB_2019 0x141607f80 and the reference count
class BSIntrusiveRefCounted
{
    uint32_t referenceCount;
};

template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

// src: The manager's cache span and the graph, variable, and lock interfaces.
class BSAnimationGraphVariableCache
{
    BSTArray<BSFixedString> variableNames;
    BSTArray<void*> variableValues;
    BSTSmartPointer<BShkbAnimationGraph> graph;
    BSSpinLock* updateLock;
};

// src: PC_PDB_2019 0x141607f80
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
    struct DependentManagerSmartPtr;

    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>> spBoundChannelA;
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>> spBumpedChannelA;
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph>, 1> spGraphA;
    BSTArray<DependentManagerSmartPtr> spSubManagersA;
    BSTArray<BSTTuple<BSFixedString, BSFixedString>> EventQueueA;
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;

public:
    bool SetTargets(const BSScrapArray<NiAVObject*>& arNodeToAnimateA, bool abMapBonesC);
};

// src: PC_PDB_2019 0x141607f80
bool BSAnimationGraphManager::SetTargets(const BSScrapArray<NiAVObject*>& arNodeToAnimateA, bool abMapBonesC)
{
    BSAutoLock<BSSpinLock> lock(slUpdateLock);
    bool success = false;
    if (spGraphA.GetSize() == arNodeToAnimateA.GetSize())
    {
        success = true;
        uint32_t index = 0;
        if (arNodeToAnimateA.GetSize() != 0)
        {
            do
            {
                if (arNodeToAnimateA[index] && spGraphA[index])
                {
                    NiAVObject* currentTarget = spGraphA[index]->GetTargetImpl();
                    if (currentTarget && currentTarget != arNodeToAnimateA[index])
                    {
                        success = false;
                    }
                    else
                    {
                        NiAVObject* const* nodes = arNodeToAnimateA.Data();
                        spGraphA[index]->SetTargetImpl(*nodes[index], abMapBonesC);
                    }
                }
                else
                {
                    success = false;
                }
                ++index;
            } while (index < arNodeToAnimateA.GetSize());
        }
    }
    return success;
}
}   // namespace f4m_141607f80

// @f4 0x141608870
// BSAnimationGraphManager::SetActiveGraph   bsanimationgraphmanager.cpp:160
namespace f4m_141608880 {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString* self) throw();

class BSFixedString {
public:
    ~BSFixedString() { BSFixedString_dtor(this); }
private:
    const char* data;
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    void Deallocate() throw();

    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase* self) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();

template <class T>
class BSScrapArray {
public:
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    BSScrapArray(unsigned int auiReserve) {
        allocator.allocator = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray() {
        if (allocator.data) {
            T* items = static_cast<T*>(allocator.data);
            const uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class T, unsigned int N>
class BSTSmallArray {
public:
    T* GetData() { return (flags & 0x80000000) ? reinterpret_cast<T*>(&data) : static_cast<T*>(data); }
    T& operator[](unsigned int i) { return GetData()[i]; }

    uint32_t flags;
    void* data;
    BSTArrayBase base;
};

struct BSAnimationGraphEvent;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() throw();
};

template <class Event> class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* pSink) throw();
    void UnregisterSink(BSTEventSink<Event>* pSink) throw();
};

class BSAnimationGraphManager;
class BShkbAnimationGraph {
    friend class BSAnimationGraphManager;
    bool DeactivateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >* apEventQueue) throw();
    bool ActivateImpl() throw();
    void BroadcastQueuedEventsImpl(const BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >& arEvents) throw();
public:
    char pad0[0x68];
    BSTEventSource<BSAnimationGraphEvent> eventSource;
};

class BSAnimationGraphVariableCache {
public:
    void SetAnimationGraph(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspGraphToCacheFor) throw();
    char pad[0x40];
};

class BSIntrusiveRefCounted {
public:
    volatile uint32_t uiRefCount;
};

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    bool SetActiveGraph(unsigned int auiGraphID);

    char spBoundChannelA[0x18];
    char spBumpedChannelA[0x18];
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>, 1> spGraphA;
    char spSubManagersA[0x18];
    char EventQueueA[0x18];
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

// src: PC_PDB_2019 0x141608880
bool BSAnimationGraphManager::SetActiveGraph(unsigned int auiGraphID)
{
    BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > eventQueueA(32);
    const uint32_t uiOldGraph = uiActiveGraph;
    bool bResult = false;
    {
        BSAutoLock<BSSpinLock> lock(slUpdateLock);
        if (auiGraphID < spGraphA.base.size) {
            bResult = true;
            spGraphA[uiActiveGraph]->DeactivateImpl(&eventQueueA);
            spGraphA[uiActiveGraph]->eventSource.UnregisterSink(this);
            spGraphA[auiGraphID]->eventSource.RegisterSink(this);
            spGraphA[auiGraphID]->ActivateImpl();
            VariableCache.SetAnimationGraph(spGraphA[auiGraphID]);
            uiActiveGraph = auiGraphID;
        }
    }
    spGraphA[uiOldGraph]->BroadcastQueuedEventsImpl(eventQueueA);
    return bResult;
}
}   // namespace f4m_141608880

// @f4 0x141608f40
// BSAnimationGraphManager::Load   bsanimationgraphmanager.cpp:414
namespace f4m_141608f50 {
// src: PC_PDB_2019 0x141608f50

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    const char* pData;
};

class IAnimationStreamRead
{
public:
    virtual ~IAnimationStreamRead();
    virtual void Vf08();
    virtual void Vf10();
    virtual void Vf18();
    virtual void Vf20();
    virtual void Vf28();
    virtual void Vf30();
    virtual void Vf38();
    virtual void Vf40();
    virtual void Vf48();
    virtual void Vf50();
    virtual void Vf58();
    virtual void Vf60();
    virtual void ReadUInt(unsigned int& aruiValue);  // +0x68
    virtual void Vf70();
    virtual void ReadString(BSFixedString& arValue); // +0x78
};

class BSAnimationGraphLoadScrapper
{
public:
    virtual ~BSAnimationGraphLoadScrapper();
    virtual bool Load(IAnimationStreamRead& arReadFrom) const;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    struct Entry
    {
        Key kKey;
        Creator* pValue;
        Entry* pNext;
    };

    __forceinline Entry* Find(const Key& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        Entry* pResult = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    char pad00[0xc];
    unsigned int uiCapacity;          // +0C
    char pad10[0x18 - 0x10];
    Entry* pSentinel;                 // +18
    char pad20[0xe0 - 0x20];
    Entry* pEntries;                  // +E0
};

typedef BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, BSTSingletonImplicit> GraphLoadScrapperFactory;

class BShkbAnimationGraph
{
public:
    const BSFixedString& BShkbAnimationGraph_GetGraphTypeImpl() const;
private:
    friend class BSAnimationGraphManager;
    bool LoadImpl(IAnimationStreamRead& arReadFrom);
};

class BSAnimationGraphChannel
{
public:
    virtual ~BSAnimationGraphChannel();
    virtual void Vf08();
    virtual void Vf10();
};

template <class T>
struct BSTArrayIterator
{
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T& operator*() const { return *pItem; }
    T* pItem;
};

template <class T>
struct PointerArray
{
    typedef BSTArrayIterator<T*> iterator;
    iterator begin() { return iterator(!uiSize ? 0 : pData); }
    iterator end() { return iterator(!uiSize ? 0 : pData + uiSize); }

    T** pData;                 // +0x00
    unsigned int uiCapacity;   // +0x08
    unsigned int uiPad0c;
    unsigned int uiSize;       // +0x10
    unsigned int uiPad14;
};

template <class T>
struct SmallPointerArray
{
    T* operator[](unsigned int auiIndex) const
    {
        T* const* ppData = (uiFlags & 0x80000000) ? reinterpret_cast<T* const*>(&pHeap) : pHeap;
        return ppData[auiIndex];
    }

    unsigned int uiFlags;      // +0x00
    unsigned int uiPad04;
    T** pHeap;                 // +0x08 (or the local element)
    unsigned int uiSize;       // +0x10
    unsigned int uiPad14;
};

class BSAnimationGraphManager
{
public:
    bool Load(IAnimationStreamRead& arReadFrom);

    void* pVtbl;                                          // +0x00
    unsigned int uiRefCount;                              // +0x08
    unsigned int uiPad0c;
    PointerArray<BSAnimationGraphChannel> spBoundChannelA;   // +0x10
    char pad28[0x40 - 0x28];
    SmallPointerArray<BShkbAnimationGraph> spGraphA;        // +0x40
    char pad58[0xc8 - 0x58];
    BSSpinLock slUpdateLock;                              // +0xc8
};

bool BSAnimationGraphManager::Load(IAnimationStreamRead& arReadFrom)
{
    bool bResult = true;
    unsigned int uinumGraphToLoad = 0;
    arReadFrom.ReadUInt(uinumGraphToLoad);
    BSAutoLock<BSSpinLock> kLock(slUpdateLock);
    for (unsigned int i = 0; i < uinumGraphToLoad; ++i) {
        const bool bSameGraphs = uinumGraphToLoad == spGraphA.uiSize;
        BSFixedString graphType;
        arReadFrom.ReadString(graphType);
        if (bSameGraphs && graphType == spGraphA[i]->BShkbAnimationGraph_GetGraphTypeImpl()) {
            if (spGraphA[i]->LoadImpl(arReadFrom) && bResult)
                bResult = true;
            else
                bResult = false;
        }
        else {
            const GraphLoadScrapperFactory::Entry* pEntry = BSTSingletonImplicit<GraphLoadScrapperFactory>::QInstance().Find(graphType);
            if (pEntry) {
                const BSAnimationGraphLoadScrapper* pScrapper = pEntry->pValue;
                if (pScrapper)
                    pScrapper->Load(arReadFrom);
            }
            bResult = false;
        }
    }
    for (PointerArray<BSAnimationGraphChannel>::iterator it = spBoundChannelA.begin(), itEnd = spBoundChannelA.end(); it != itEnd; ++it)
        (*it)->Vf10();
    return bResult;
}
}   // namespace f4m_141608f50

// @f4 0x1416099e0
// BSAnimationGraphManager::AddDependentManagerHelper<BSScrapArrayAllocator>   bsanimationgraphmanager.cpp:526
namespace f4m_1416099f0 {
class BSAnimationGraphChannel;
class BSScrapArrayAllocator;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (pPtr)
            pPtr->IncRefCount();
    }
    ~BSTSmartPointer();

    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

    template <class First, class Second>
    uint32_t Add(First first, Second second);
};

class BSAnimationGraphManager {
    class DependentManagerSmartPtr {
    public:
        BSAnimationGraphManager* GetManager() const {
            return reinterpret_cast<BSAnimationGraphManager*>(taggedManager & ~uintptr_t(1));
        }

    private:
        uintptr_t taggedManager;
    };

    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;
    typedef BSTSmartPointer<BSAnimationGraphChannel> ChannelPtr;

    template <class Allocator>
    bool AddDependentManagerHelper(const ManagerPtr& aspGraphManager, bool abLinkChannelsC,
                                   const BSTArray<ChannelPtr, Allocator>& arChannelsToLink);

    template <class Allocator>
    bool RegisterChannelsHelper(const BSTArray<ChannelPtr, Allocator>& arChannelsToLink,
                                BSTArray<ChannelPtr>* bumpedChannels);

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    friend class BSTSmartPointer<BSAnimationGraphManager>;

    void* eventSinkVtable;
    volatile long refCount;
    BSTArray<ChannelPtr> spBoundChannelA;
    BSTArray<ChannelPtr> spBumpedChannelA;
    unsigned char spGraphA[24];
    BSTArray<DependentManagerSmartPtr> spSubManagersA;
    unsigned char eventQueueAndVariableCache[88];
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
};

// src: PC_PDB_2019 0x1416099f0
template <>
bool BSAnimationGraphManager::AddDependentManagerHelper<BSScrapArrayAllocator>(
    const ManagerPtr& aspGraphManager, bool abLinkChannelsC,
    const BSTArray<ChannelPtr, BSScrapArrayAllocator>& arChannelsToLink) {
    BSAutoLock<BSSpinLock> dependentLock(slDependentManagerLock);
    BSTArray<DependentManagerSmartPtr>& subManagers = spSubManagersA;
    const uint32_t count = subManagers.size;
    const uint32_t notFound = uint32_t(-1);
    uint32_t foundIndex = notFound;
    for (uint32_t index = 0; index < count && foundIndex == notFound; ++index) {
        if (aspGraphManager.pPtr == subManagers[index].GetManager())
            foundIndex = index;
    }

    bool found = foundIndex != notFound;
    if (aspGraphManager.pPtr && !found) {
        subManagers.Add(aspGraphManager, abLinkChannelsC);
        if (abLinkChannelsC) {
            BSAutoLock<BSSpinLock> updateLock(aspGraphManager.pPtr->slUpdateLock);
            aspGraphManager.pPtr->RegisterChannelsHelper(arChannelsToLink, &aspGraphManager.pPtr->spBumpedChannelA);
        }
        found = true;
    }
    return found;
}
}   // namespace f4m_1416099f0

// @f4 0x141609b10
// BSAnimationGraphManager::AddDependentManagerHelper<BSTArrayHeapAllocator>   bsanimationgraphmanager.cpp:526
namespace f4m_141609b20 {
class BSAnimationGraphChannel;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (pPtr)
            pPtr->IncRefCount();
    }
    ~BSTSmartPointer();

    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

    template <class First, class Second>
    uint32_t Add(First first, Second second);
};

class BSAnimationGraphManager {
    class DependentManagerSmartPtr {
    public:
        BSAnimationGraphManager* GetManager() const {
            return reinterpret_cast<BSAnimationGraphManager*>(taggedManager & ~uintptr_t(1));
        }

    private:
        uintptr_t taggedManager;
    };

    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;
    typedef BSTSmartPointer<BSAnimationGraphChannel> ChannelPtr;

    template <class Allocator>
    bool AddDependentManagerHelper(const ManagerPtr& aspGraphManager, bool abLinkChannelsC,
                                   const BSTArray<ChannelPtr, Allocator>& arChannelsToLink);

    template <class Allocator>
    bool RegisterChannelsHelper(const BSTArray<ChannelPtr, Allocator>& arChannelsToLink,
                                BSTArray<ChannelPtr>* bumpedChannels);

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    friend class BSTSmartPointer<BSAnimationGraphManager>;

    void* eventSinkVtable;
    volatile long refCount;
    BSTArray<ChannelPtr> spBoundChannelA;
    BSTArray<ChannelPtr> spBumpedChannelA;
    unsigned char spGraphA[24];
    BSTArray<DependentManagerSmartPtr> spSubManagersA;
    unsigned char eventQueueAndVariableCache[88];
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
};

// src: PC_PDB_2019 0x141609b20
template <>
bool BSAnimationGraphManager::AddDependentManagerHelper<BSTArrayHeapAllocator>(
    const ManagerPtr& aspGraphManager, bool abLinkChannelsC,
    const BSTArray<ChannelPtr, BSTArrayHeapAllocator>& arChannelsToLink) {
    BSAutoLock<BSSpinLock> dependentLock(slDependentManagerLock);
    BSTArray<DependentManagerSmartPtr>& subManagers = spSubManagersA;
    const uint32_t count = subManagers.size;
    const uint32_t notFound = uint32_t(-1);
    uint32_t foundIndex = notFound;
    for (uint32_t index = 0; index < count && foundIndex == notFound; ++index) {
        if (aspGraphManager.pPtr == subManagers[index].GetManager())
            foundIndex = index;
    }

    bool found = foundIndex != notFound;
    if (aspGraphManager.pPtr && !found) {
        subManagers.Add(aspGraphManager, abLinkChannelsC);
        if (abLinkChannelsC) {
            BSAutoLock<BSSpinLock> updateLock(aspGraphManager.pPtr->slUpdateLock);
            aspGraphManager.pPtr->RegisterChannelsHelper(arChannelsToLink, &aspGraphManager.pPtr->spBumpedChannelA);
        }
        found = true;
    }
    return found;
}
}   // namespace f4m_141609b20

// @f4 0x14160a4c0
// `anonymous namespace'::MoveTo<BSScrapArray<BSTTuple<BSFixedString,BSFixedString> >,BSTArray<BSTTuple<BSFixedString,BSFixedString>,BSTArrayHeapAllocator> >   bsanimationgraphmanager.cpp:48
namespace f4m_14160a4d0 {
class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

template <class A, class B>
struct BSTTuple
{
    A First;
    B Second;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t a, uint32_t b, uint32_t itemSize);

struct BSScrapArrayAllocator
{
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
    uint32_t Add(const T& item);
    void Clear()
    {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i, ++p)
                p->~T();
            size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

typedef BSTTuple<BSFixedString, BSFixedString> Tuple;

// MoveTo<BSScrapArray<Tuple>, BSTArray<Tuple, BSTArrayHeapAllocator> > in an anonymous namespace
void MoveTo_f(BSScrapArray<Tuple>& arSource, BSTArray<Tuple, BSTArrayHeapAllocator>& arDest)
{
    uint32_t newSize = arDest.size + arSource.size;
    if (newSize > arDest.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&arDest);
        BSTArrayBase_SetAllocSize(&arDest, allocator, arDest.capacity, newSize, 16);
    }
    Tuple* first = arSource.begin();
    Tuple* last = arSource.end();
    for (Tuple* it = first; it != last; ++it)
        arDest.Add(*it);
    arSource.Clear();
}
}   // namespace f4m_14160a4d0

// @f4 0x14160a690
// BSAnimationGraphManager::RegisterChannelsHelper<BSScrapArrayAllocator>   bsanimationgraphmanager.cpp:587
namespace f4m_14160a6a0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSTObjectArenaScrapAllocBase {
  ScrapHeap *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
template <class T, class Alloc, unsigned N> class BSTObjectArena : private Alloc {
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head, **next, *tail, *free;
  T *endValue, *firstValue;
  unsigned size;

public:
  ~BSTObjectArena();
  BSTObjectArena() : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0), size(0) {}
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *v, Page *p) : value(v), page(p) {}
    Iterator(const Iterator &it) : value(it.value), page(it.page) {}
    void advance() {
      ++value;
      if (value >= page->values + N) {
        page = page->next;
        if (page)
          value = page->values;
      }
    }
  };
  Iterator end() const {
    Page *page = tail;
    T *v = endValue;
    if (page && v >= page->values + N) {
      page = page->next;
      if (page)
        v = page->values;
    }
    return Iterator(v, 0);
  }
  Iterator begin() const {
    return firstValue == endValue ? end() : Iterator(head ? firstValue : 0, head);
  }
  __forceinline unsigned Find(const T &name) const {
    unsigned i = 0;
    Iterator it = begin(), last = end();
    for (; it.value != last.value; ++i, it.advance())
      if (it.value->pData == name.pData)
        return i;
    return ~0u;
  }
};
class BSAnimationGraphChannel {
public:
  virtual ~BSAnimationGraphChannel();
  long count;
  BSFixedString name;
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  explicit BSTSmartPointer(T *value) : pPtr(value) {
    if (value)
      _InterlockedIncrement(&value->count);
  }
  BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
    if (rhs.pPtr)
      _InterlockedIncrement(&rhs.pPtr->count);
  }
  ~BSTSmartPointer() {
    T *value = pPtr;
    if (value && !_InterlockedDecrement(&value->count))
      delete value;
  }
};
typedef BSTSmartPointer<BSAnimationGraphChannel> ChannelPtr;
extern bool ChannelFindFunctor_f(ChannelPtr, const BSFixedString &);
typedef BSTArray<ChannelPtr, BSTArrayHeapAllocator> Channels;

template <class A>
static __forceinline ChannelPtr &At(const BSTArray<ChannelPtr, A> &channels, unsigned i) {
  return static_cast<ChannelPtr *>(channels.data)[i];
}

extern const char DAT_142c4a948[], DAT_142c496c8[], DAT_142c49db8[];
struct ArrayFunctor {
  const void *vtable;
  void *allocator;
};

static __forceinline void Add(Channels &channels, const ChannelPtr &channel) {
  unsigned cap = channels.capacity;
  ArrayFunctor f = {DAT_142c4a948, &channels};
  unsigned idx = channels.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
                                           cap, sizeof(ChannelPtr));
  f.vtable = DAT_142c496c8;
  if (idx != ~0u)
    new (&At(channels, idx)) ChannelPtr(channel);
}

static __forceinline void Remove(Channels &channels, unsigned i) {
  unsigned tail = channels.size - i - 1;
  unsigned n = tail < 1 ? tail : 1;
  At(channels, i).~ChannelPtr();
  channels.MoveItems(channels.data, i, channels.size - n, n, sizeof(ChannelPtr));
  --channels.size;
}

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> Names;
class BShkbAnimationGraph;
extern void BShkbAnimationGraph_PublishChannelsImpl(BShkbAnimationGraph *, Names &);
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  __forceinline BSScrapArray(unsigned n, unsigned reserve) {
    size = 0;
    ArrayFunctor f = {DAT_142c49db8, this};
    bool ok = InitialReserve(reinterpret_cast<const IAllocatorFunctor &>(f),
                             n > reserve ? n : reserve, sizeof(T));
    f.vtable = DAT_142c496c8;
    if (ok && n) {
      T *item = static_cast<T *>(data);
      for (unsigned i = 0; i < n; ++i, ++item)
        new (item) T;
      size = n;
    }
  }
  __forceinline ~BSScrapArray() {
    if (data) {
      T *item = static_cast<T *>(data);
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i, ++item)
        item->~T();
      Deallocate();
      size = 0;
    }
  }
};

static __forceinline unsigned FindChannel(const Channels &spBoundChannelA,
                                          const BSAnimationGraphChannel *channel) {
  unsigned index = ~0u;
  unsigned count = spBoundChannelA.size;
  for (unsigned j = 0; j < count && index == ~0u; ++j)
    if (ChannelFindFunctor_f(At(spBoundChannelA, j), channel->name))
      index = j;
  return index;
}

struct GraphArray {
  unsigned capacity;
  union {
    BShkbAnimationGraph *one;
    BShkbAnimationGraph **many;
  };
  unsigned size;
  BShkbAnimationGraph *&operator[](unsigned i) { return ((capacity >> 31) ? &one : many)[i]; }
};

struct BSAnimationGraphEvent;
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>,
                                public BSIntrusiveRefCounted {
  Channels spBoundChannelA, spBumpedChannelA;
  GraphArray spGraphA;
  template <class A>
  bool RegisterChannelsHelper(const BSTArray<ChannelPtr, A> &aspGraphChanA,
                              Channels *apBumpedChannelA);
};

// src: PC_PDB_2019 0x14160a6a0
template <>
bool BSAnimationGraphManager::RegisterChannelsHelper<BSScrapArrayAllocator>(
    const BSTArray<ChannelPtr, BSScrapArrayAllocator> &aspGraphChanA, Channels *apBumpedChannelA) {
  bool success = true;
  BSScrapArray<Names> graphChanNameA(spGraphA.size, spGraphA.size);
  for (unsigned i = 0; i < spGraphA.size; ++i) {
    const unsigned graphIndex = i;
    if (spGraphA[graphIndex])
      BShkbAnimationGraph_PublishChannelsImpl(spGraphA[graphIndex], graphChanNameA[i]);
  }
  for (unsigned i = 0; i < aspGraphChanA.size; ++i) {
    unsigned index;
    if (At(aspGraphChanA, i).pPtr) {
      index = FindChannel(spBoundChannelA, At(aspGraphChanA, i).pPtr);
    } else {
      index = ~0u;
    }

    if (At(aspGraphChanA, i).pPtr && index == ~0u) {
      bool found = false;
      for (unsigned j = 0; j < spGraphA.size; ++j) {
        unsigned match = graphChanNameA[j].Find(At(aspGraphChanA, i).pPtr->name);
        found = found || match != ~0u;
      }
      if (found)
        Add(spBoundChannelA, At(aspGraphChanA, i));
    } else if (At(aspGraphChanA, i).pPtr && apBumpedChannelA && index != ~0u) {
      ChannelPtr previous(At(spBoundChannelA, index).pPtr);
      Remove(spBoundChannelA, index);
      Add(*apBumpedChannelA, previous);
      Add(spBoundChannelA, At(aspGraphChanA, i));
    } else
      success = false;
  }
  return success;
}
}   // namespace f4m_14160a6a0

// @f4 0x14160ab90
// BSAnimationGraphManager::RegisterChannelsHelper<BSTArrayHeapAllocator>   bsanimationgraphmanager.cpp:587
namespace f4m_14160aba0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSTObjectArenaScrapAllocBase {
  ScrapHeap *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
template <class T, class Alloc, unsigned N> class BSTObjectArena : private Alloc {
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head, **next, *tail, *free;
  T *endValue, *firstValue;
  unsigned size;

public:
  ~BSTObjectArena();
  BSTObjectArena() : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0), size(0) {}
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *v, Page *p) : value(v), page(p) {}
    Iterator(const Iterator &it) : value(it.value), page(it.page) {}
    void advance() {
      ++value;
      if (value >= page->values + N) {
        page = page->next;
        if (page)
          value = page->values;
      }
    }
  };
  Iterator end() const {
    Page *page = tail;
    T *v = endValue;
    if (page && v >= page->values + N) {
      page = page->next;
      if (page)
        v = page->values;
    }
    return Iterator(v, 0);
  }
  Iterator begin() const {
    return firstValue == endValue ? end() : Iterator(head ? firstValue : 0, head);
  }
  __forceinline unsigned Find(const T &name) const {
    unsigned i = 0;
    Iterator it = begin(), last = end();
    for (; it.value != last.value; ++i, it.advance())
      if (it.value->pData == name.pData)
        return i;
    return ~0u;
  }
};
class BSAnimationGraphChannel {
public:
  virtual ~BSAnimationGraphChannel();
  long count;
  BSFixedString name;
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  explicit BSTSmartPointer(T *value) : pPtr(value) {
    if (value)
      _InterlockedIncrement(&value->count);
  }
  BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
    if (rhs.pPtr)
      _InterlockedIncrement(&rhs.pPtr->count);
  }
  ~BSTSmartPointer() {
    T *value = pPtr;
    if (value && !_InterlockedDecrement(&value->count))
      delete value;
  }
};
typedef BSTSmartPointer<BSAnimationGraphChannel> ChannelPtr;
extern bool ChannelFindFunctor_f(ChannelPtr, const BSFixedString &);
typedef BSTArray<ChannelPtr, BSTArrayHeapAllocator> Channels;

static __forceinline ChannelPtr &At(const Channels &channels, unsigned i) {
  return static_cast<ChannelPtr *>(channels.data)[i];
}

extern const char DAT_142c4a948[], DAT_142c496c8[], DAT_142c49db8[];
struct ArrayFunctor {
  const void *vtable;
  void *allocator;
};

static __forceinline void Add(Channels &channels, const ChannelPtr &channel) {
  unsigned cap = channels.capacity;
  ArrayFunctor f = {DAT_142c4a948, &channels};
  unsigned idx = channels.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
                                           cap, sizeof(ChannelPtr));
  f.vtable = DAT_142c496c8;
  if (idx != ~0u)
    new (&At(channels, idx)) ChannelPtr(channel);
}

static __forceinline void Remove(Channels &channels, unsigned i) {
  unsigned tail = channels.size - i - 1;
  unsigned n = tail < 1 ? tail : 1;
  At(channels, i).~ChannelPtr();
  channels.MoveItems(channels.data, i, channels.size - n, n, sizeof(ChannelPtr));
  --channels.size;
}

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> Names;
class BShkbAnimationGraph;
extern void BShkbAnimationGraph_PublishChannelsImpl(BShkbAnimationGraph *, Names &);
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  __forceinline BSScrapArray(unsigned n, unsigned reserve) {
    size = 0;
    ArrayFunctor f = {DAT_142c49db8, this};
    bool ok = InitialReserve(reinterpret_cast<const IAllocatorFunctor &>(f),
                             n > reserve ? n : reserve, sizeof(T));
    f.vtable = DAT_142c496c8;
    if (ok && n) {
      T *item = static_cast<T *>(data);
      for (unsigned i = 0; i < n; ++i, ++item)
        new (item) T;
      size = n;
    }
  }
  __forceinline ~BSScrapArray() {
    if (data) {
      T *item = static_cast<T *>(data);
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i, ++item)
        item->~T();
      Deallocate();
      size = 0;
    }
  }
};

static __forceinline unsigned FindChannel(const Channels &spBoundChannelA,
                                          const BSAnimationGraphChannel *channel) {
  unsigned index = ~0u;
  unsigned count = spBoundChannelA.size;
  for (unsigned j = 0; j < count && index == ~0u; ++j)
    if (ChannelFindFunctor_f(At(spBoundChannelA, j), channel->name))
      index = j;
  return index;
}

struct GraphArray {
  unsigned capacity;
  union {
    BShkbAnimationGraph *one;
    BShkbAnimationGraph **many;
  };
  unsigned size;
  BShkbAnimationGraph *&operator[](unsigned i) { return ((capacity >> 31) ? &one : many)[i]; }
};

struct BSAnimationGraphEvent;
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>,
                                public BSIntrusiveRefCounted {
  Channels spBoundChannelA, spBumpedChannelA;
  GraphArray spGraphA;
  template <class A>
  bool RegisterChannelsHelper(const BSTArray<ChannelPtr, A> &aspGraphChanA,
                              BSTArray<ChannelPtr, A> *apBumpedChannelA);
};

// src: PC_PDB_2019 0x14160aba0
template <>
bool BSAnimationGraphManager::RegisterChannelsHelper<BSTArrayHeapAllocator>(
    const Channels &aspGraphChanA, Channels *apBumpedChannelA) {
  bool success = true;
  BSScrapArray<Names> graphChanNameA(spGraphA.size, spGraphA.size);
  for (unsigned i = 0; i < spGraphA.size; ++i) {
    const unsigned graphIndex = i;
    if (spGraphA[graphIndex])
      BShkbAnimationGraph_PublishChannelsImpl(spGraphA[graphIndex], graphChanNameA[i]);
  }
  for (unsigned i = 0; i < aspGraphChanA.size; ++i) {
    unsigned index;
    if (At(aspGraphChanA, i).pPtr) {
      index = FindChannel(spBoundChannelA, At(aspGraphChanA, i).pPtr);
    } else {
      index = ~0u;
    }

    if (At(aspGraphChanA, i).pPtr && index == ~0u) {
      bool found = false;
      for (unsigned j = 0; j < spGraphA.size; ++j) {
        unsigned match = graphChanNameA[j].Find(At(aspGraphChanA, i).pPtr->name);
        found = found || match != ~0u;
      }
      if (found)
        Add(spBoundChannelA, At(aspGraphChanA, i));
    } else if (At(aspGraphChanA, i).pPtr && apBumpedChannelA && index != ~0u) {
      ChannelPtr previous(At(spBoundChannelA, index).pPtr);
      Remove(spBoundChannelA, index);
      Add(*apBumpedChannelA, previous);
      Add(spBoundChannelA, At(aspGraphChanA, i));
    } else
      success = false;
  }
  return success;
}
}   // namespace f4m_14160aba0

// @f4 0x14160b090
// BSAnimationGraphManager::RemoveDependentManagerHelper<BSScrapArrayAllocator>   bsanimationgraphmanager.cpp:557
namespace f4m_14160b0a0 {
// BSTArrayBase constructor, destructor, and reserve operation.
extern void BSTArrayBase_ctor(BSTArrayBase* array);
extern void BSTArrayBase_dtor(BSTArrayBase* array);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
                         uint32_t capacity, uint32_t elementSize);

class ScrapHeap;

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* scrapHeap;
    void* data;
    uint32_t capacity;
};

class BSAnimationGraphChannel {
public:
    virtual ~BSAnimationGraphChannel();
    virtual void Update();
    virtual void Reset();

    long DecRefCount() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* pointer) {
        if (pointer && pointer->DecRefCount() == 0)
            delete pointer;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() { RefCount::Release(pointer); }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    const T& operator*() const { return *item; }
    BSTArrayIterator& operator++() {
        ++item;
        return *this;
    }

private:
    T* item;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(uint32_t initialCapacity) {
        BSTArrayBase_ctor(this);
        const BSTArrayAllocatorFunctor<Allocator> allocator(this);
        BSTArrayBase_InitialReserve(this, allocator, initialCapacity, sizeof(T));
    }

    ~BSTArray() {
        T* item = GetData();
        if (item) {
            DestructItems(item, size);
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* GetData() const { return static_cast<T*>(this->data); }
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return GetData()[index]; }
    BSTArrayIterator<T> begin() {
        T* first = GetData();
        if (size == 0) {
            first = nullptr;
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end() {
        if (size == 0) {
            return BSTArrayIterator<T>(nullptr);
        }
        return BSTArrayIterator<T>(GetData() + size);
    }
    void Remove(uint32_t index, uint32_t count);

private:
    static void DestructItems(T* item, uint32_t count) {
        if (count != 0) {
            size_t remaining = count;
            do {
                item->~T();
                ++item;
            } while (--remaining != 0);
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t initialCapacity) : BSTArray<T, BSScrapArrayAllocator>(initialCapacity) {}
};

class BSAnimationGraphManager {
    class DependentManagerSmartPtr {
    public:
        BSAnimationGraphManager* GetManager() const {
            return reinterpret_cast<BSAnimationGraphManager*>(taggedManager & ~uintptr_t(1));
        }

        bool UsesSharedChannels() const { return (taggedManager & 1) != 0; }

    private:
        uintptr_t taggedManager;
    };

    typedef BSTSmartPointer<BSAnimationGraphChannel> ChannelPtr;
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;

    template <class Allocator>
    bool RemoveDependentManagerHelper(const ManagerPtr& manager, const BSTArray<ChannelPtr, Allocator>& channels);

    template <class Allocator>
    void UnregisterChannels(const BSTArray<ChannelPtr, Allocator>& channels, BSScrapArray<ChannelPtr>& removedChannels);

    unsigned char beforeDependentManagers[0x58];
    BSTArray<DependentManagerSmartPtr, BSTArrayHeapAllocator> dependentManagers;
    unsigned char beforeChannelLock[0x58];
    BSSpinLock channelLock;
    BSSpinLock dependentManagersLock;

public:
    // src: PC_PDB_2019 0x14160b4e0
    template <class Allocator>
    void ResetChannelArray(BSTArray<ChannelPtr, Allocator>& channels) {
        for (auto it = channels.begin(), end = channels.end(); it != end; ++it) {
            (*it)->Reset();
        }
    }
};

// src: PC_PDB_2019 0x14160b0a0
template <>
bool BSAnimationGraphManager::RemoveDependentManagerHelper<BSScrapArrayAllocator>(
    const ManagerPtr& manager, const BSTArray<ChannelPtr, BSScrapArrayAllocator>& channels) {
    BSAutoLock<BSSpinLock> guard(dependentManagersLock);

    const uint32_t notFound = uint32_t(-1);
    typedef BSTArray<DependentManagerSmartPtr, BSTArrayHeapAllocator> ManagerArray;
    ManagerArray& managers = dependentManagers;
    uint32_t index = notFound;
    const uint32_t count = managers.GetSize();
    for (uint32_t i = 0; i < count && index == notFound; ++i) {
        if (manager.get() == managers[i].GetManager()) {
            index = i;
        }
    }

    bool removed = false;
    if (index != notFound) {
        const bool unregister = managers[index].UsesSharedChannels();
        managers.Remove(index, 1);
        if (unregister) {
            BSAutoLock<BSSpinLock> channelGuard(manager->channelLock);
            BSScrapArray<ChannelPtr> removedChannels(channels.GetSize());
            manager->UnregisterChannels(channels, removedChannels);
            ResetChannelArray(removedChannels);
        }
        removed = true;
    }
    return removed;
}
}   // namespace f4m_14160b0a0

// @f4 0x14160b2b0
// BSAnimationGraphManager::RemoveDependentManagerHelper<BSTArrayHeapAllocator>   bsanimationgraphmanager.cpp:557
namespace f4m_14160b2c0 {
// src: RTTI (BSAnimationGraphChannel, reference counted through BSIntrusiveRefCounted at +8)
class BSAnimationGraphChannel
{
public:
    virtual ~BSAnimationGraphChannel();
    virtual void Unk01();
    virtual void Unk02();

    volatile long uiRefCount;
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, 8 bytes: pPtr)
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0) {
            delete pObject;
        }
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}

    void Deallocate();

    void* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray) throw();                     // BSTArrayBase::BSTArrayBase
void BSTArrayBase_dtor(BSTArrayBase* apArray) throw();                     // BSTArrayBase::~BSTArrayBase
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arFunctor,
                   uint32_t auiCount, uint32_t auiItemSize) throw();   // BSTArrayBase::InitialReserve

// src: PC_PDB_2019 (BSScrapArray<T>: BSScrapArrayAllocator at +0, BSTArrayBase at +0x18)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    explicit BSScrapArray(uint32_t auiCount)
    {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        BSTArrayBase_InitialReserve(this, kFunctor, auiCount, sizeof(T));
    }

    ~BSScrapArray()
    {
        T* pItems = static_cast<T*>(pData);
        if (pItems) {
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItems[i].~T();
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        T* pEntry;
    };

    iterator begin() const { return iterator(!size ? 0 : static_cast<T*>(pData)); }
    iterator end() const { return iterator(!size ? 0 : static_cast<T*>(pData) + size); }
};

class BSAnimationGraphManager;

// src: PC_PDB_2019 (BSAnimationGraphManager::DependentManagerSmartPtr: the manager pointer, bit 0 = owned)
struct DependentManagerSmartPtr
{
    BSAnimationGraphManager* Get() const { return reinterpret_cast<BSAnimationGraphManager*>(uiData & ~static_cast<uintptr_t>(1)); }
    bool IsOwned() const { return (uiData & 1) != 0; }
    bool operator==(const BSTSmartPointer<BSAnimationGraphManager>& arManager) const { return arManager.pPtr == Get(); }

    uintptr_t uiData;
};

// BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>
class DependentManagerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    DependentManagerSmartPtr& operator[](uint32_t auiIndex) const { return static_cast<DependentManagerSmartPtr*>(data)[auiIndex]; }

    uint32_t GetItemIndex(const BSTSmartPointer<BSAnimationGraphManager>& arItem) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i) {
            if (static_cast<DependentManagerSmartPtr*>(data)[i] == arItem) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }

    void BSTArray_Remove(uint32_t auiIndex, uint32_t auiCount);   // Remove
};

// BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator>
class ChannelArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

typedef BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel> > ChannelScrapArray;

// src: PC_PDB_2019 (class layout of BSAnimationGraphManager, 0xE0 bytes)
class BSAnimationGraphManager
{
public:
    bool BSAnimationGraphManager_RemoveDependentManagerHelper(const BSTSmartPointer<BSAnimationGraphManager>& aspGraphManager, const ChannelArray& arChannelsToUnlink);
    void BSAnimationGraphManager_UnregisterChannels(const ChannelArray& arChannels, ChannelScrapArray& arRestoredChannels);   // UnregisterChannels

    void* pEventSinkVtbl;
    uint32_t uiRefCount;
    uint8_t spBoundChannelA[0x18];
    uint8_t spBumpedChannelA[0x18];
    uint8_t spGraphA[0x18];
    DependentManagerArray spSubManagersA;
    uint8_t EventQueueA[0x18];
    uint8_t VariableCache[0x40];
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

// src: PC_PDB_2019 0x14160b2c0 (BSAnimationGraphManager::RemoveDependentManagerHelper<BSTArrayHeapAllocator>)
bool BSAnimationGraphManager::BSAnimationGraphManager_RemoveDependentManagerHelper(const BSTSmartPointer<BSAnimationGraphManager>& aspGraphManager, const ChannelArray& arChannelsToUnlink)
{
    BSAutoLock<BSSpinLock> kLock(slDependentManagerLock);

    uint32_t uiIndex = spSubManagersA.GetItemIndex(aspGraphManager);
    bool bResult = false;
    if (uiIndex != 0xFFFFFFFF) {
        bool bOwned = spSubManagersA[uiIndex].IsOwned();
        spSubManagersA.BSTArray_Remove(uiIndex, 1);
        if (bOwned) {
            BSAutoLock<BSSpinLock> kUpdateLock(aspGraphManager->slUpdateLock);
            ChannelScrapArray restoredChannelA(arChannelsToUnlink.size);
            aspGraphManager->BSAnimationGraphManager_UnregisterChannels(arChannelsToUnlink, restoredChannelA);
            for (BSTSmartPointer<BSAnimationGraphChannel>& spChannel : restoredChannelA) {
                spChannel->Unk02();
            }
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_14160b2c0

// @f4 0x14160b5f0
// BSAnimationGraphManager::UnregisterChannels<BSScrapArrayAllocator>   bsanimationgraphmanager.cpp:634
namespace f4m_14160b600 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A channel of an animation graph, reference counted at 0x08.  src: PC_PDB_2019 (BSAnimationGraphChannel layout)
class BSAnimationGraphChannel {
public:
    virtual ~BSAnimationGraphChannel();

    uint32_t uiRefCount;
    const BSFixedString ChannelName;
    uint32_t iValue;
};

// A counted reference to a channel.  src: PC_PDB_2019 (BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>)
class Unknown14160b600ChannelPtr {
public:
    Unknown14160b600ChannelPtr(const Unknown14160b600ChannelPtr& aRhs) : pPtr(aRhs.pPtr)
    {
        if (aRhs.pPtr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&aRhs.pPtr->uiRefCount));
        }
    }
    ~Unknown14160b600ChannelPtr()
    {
        BSAnimationGraphChannel* p = pPtr;
        if (p) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0) {
                delete p;
            }
        }
    }

    BSAnimationGraphChannel* operator->() const { return pPtr; }
    operator BSAnimationGraphChannel*() const { return pPtr; }

    BSAnimationGraphChannel* pPtr;
};

// `anonymous namespace'::ChannelFindFunctor: whether the channel has the name.  src: PC_PDB_2019 0x141609690
bool ChannelFindFunctor_f(Unknown14160b600ChannelPtr aspChannel, const BSFixedString& arName);

// A BSTArrayAllocatorFunctor<...>, its vtable set by hand.
struct Unknown14160b600HeapFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14160b600ScrapAllocator {
    void* pHeap;
    void* data;
    uint32_t capacity;
};

struct Unknown14160b600ScrapFunctor {
    const void* const* vtable;
    Unknown14160b600ScrapAllocator* allocator;
};

// A BSTArray of channel references on the heap allocator.
class Unknown14160b600HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown14160b600ChannelPtr& operator[](uint32_t auiIndex) { return static_cast<Unknown14160b600ChannelPtr*>(data)[auiIndex]; }

    // src: f4decomp_symbols.json (BSTArray<BSTSmartPointer<BSAnimationGraphChannel,...>,BSTArrayHeapAllocator>::Remove)
    void BSTArray_Remove_2(uint32_t auiIndex, uint32_t auiCount);

    void Add(const Unknown14160b600ChannelPtr& aItem)
    {
        Unknown14160b600HeapFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown14160b600ChannelPtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown14160b600ChannelPtr* pSlot = static_cast<Unknown14160b600ChannelPtr*>(data) + index;
            if (pSlot) {
                new (pSlot) Unknown14160b600ChannelPtr(aItem);
            }
        }
    }

    uint32_t Find(bool (*aFunc)(Unknown14160b600ChannelPtr, const BSFixedString&), const BSFixedString& arKey)
    {
        uint32_t uiIndex = 0xffffffff;
        uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && uiIndex == 0xffffffff; ++i) {
            if (aFunc((*this)[i], arKey)) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }

    uint32_t ReverseFind(bool (*aFunc)(Unknown14160b600ChannelPtr, const BSFixedString&), const BSFixedString& arKey)
    {
        uint32_t uiIndex = 0xffffffff;
        for (uint32_t i = size - 1; i != 0xffffffff && uiIndex == 0xffffffff; --i) {
            if (aFunc((*this)[i], arKey)) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }
};

// A BSScrapArray of channel references.
class Unknown14160b600ScrapArray : public Unknown14160b600ScrapAllocator, public BSTArrayBase {
public:
    const Unknown14160b600ChannelPtr& operator[](uint32_t auiIndex) const { return static_cast<const Unknown14160b600ChannelPtr*>(data)[auiIndex]; }

    void Add(const Unknown14160b600ChannelPtr& aItem)
    {
        Unknown14160b600ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown14160b600ChannelPtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown14160b600ChannelPtr* pSlot = static_cast<Unknown14160b600ChannelPtr*>(data) + index;
            if (pSlot) {
                new (pSlot) Unknown14160b600ChannelPtr(aItem);
            }
        }
    }
};

// src: PC_PDB_2019 BSAnimationGraphManager (layout up to spBumpedChannelA)
class BSAnimationGraphManager {
public:
    virtual void Unk00();

    // Takes the given channels out of the bound channels and binds again the bumped channels of the same name.
    // src: PC_PDB_2019 0x14160b600 (UnregisterChannels<BSScrapArrayAllocator>)
    void BSAnimationGraphManager_UnregisterChannels_2(const Unknown14160b600ScrapArray& aspGraphChanA, Unknown14160b600ScrapArray& arRestoredChanA);

    uint32_t uiRefCount;
    Unknown14160b600HeapArray spBoundChannelA;
    Unknown14160b600HeapArray spBumpedChannelA;
};

void BSAnimationGraphManager::BSAnimationGraphManager_UnregisterChannels_2(const Unknown14160b600ScrapArray& aspGraphChanA, Unknown14160b600ScrapArray& arRestoredChanA)
{
    for (uint32_t i = 0; i < aspGraphChanA.size; ++i) {
        if (aspGraphChanA[i]) {
            uint32_t uiIndex = spBoundChannelA.Find(ChannelFindFunctor_f, aspGraphChanA[i]->ChannelName);
            if (uiIndex != 0xffffffff) {
                spBoundChannelA.BSTArray_Remove_2(uiIndex, 1);
                uint32_t uiBumped = spBumpedChannelA.ReverseFind(ChannelFindFunctor_f, aspGraphChanA[i]->ChannelName);
                if (uiBumped != 0xffffffff) {
                    Unknown14160b600ChannelPtr spChannel(spBumpedChannelA[uiBumped]);
                    spBumpedChannelA.BSTArray_Remove_2(uiBumped, 1);
                    spBoundChannelA.Add(spChannel);
                    arRestoredChanA.Add(spChannel);
                }
            }
        }
    }
}
}   // namespace f4m_14160b600

// @f4 0x14160b870
// BSAnimationGraphManager::UnregisterChannels<BSTArrayHeapAllocator>   bsanimationgraphmanager.cpp:634
namespace f4m_14160b880 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A channel of an animation graph, reference counted at 0x08.  src: PC_PDB_2019 (BSAnimationGraphChannel layout)
class BSAnimationGraphChannel {
public:
    virtual ~BSAnimationGraphChannel();

    uint32_t uiRefCount;
    const BSFixedString ChannelName;
    uint32_t iValue;
};

// A counted reference to a channel.  src: PC_PDB_2019 (BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>)
class Unknown14160b880ChannelPtr {
public:
    Unknown14160b880ChannelPtr(const Unknown14160b880ChannelPtr& aRhs) : pPtr(aRhs.pPtr)
    {
        if (aRhs.pPtr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&aRhs.pPtr->uiRefCount));
        }
    }
    ~Unknown14160b880ChannelPtr()
    {
        BSAnimationGraphChannel* p = pPtr;
        if (p) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0) {
                delete p;
            }
        }
    }

    BSAnimationGraphChannel* operator->() const { return pPtr; }
    operator BSAnimationGraphChannel*() const { return pPtr; }

    BSAnimationGraphChannel* pPtr;
};

// `anonymous namespace'::ChannelFindFunctor: whether the channel has the name.  src: PC_PDB_2019 0x141609690
bool ChannelFindFunctor_f(Unknown14160b880ChannelPtr aspChannel, const BSFixedString& arName);

// A BSTArrayAllocatorFunctor<...>, its vtable set by hand.
struct Unknown14160b880HeapFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14160b880ScrapAllocator {
    void* pHeap;
    void* data;
    uint32_t capacity;
};

struct Unknown14160b880ScrapFunctor {
    const void* const* vtable;
    Unknown14160b880ScrapAllocator* allocator;
};

// A BSTArray of channel references on the heap allocator.
class Unknown14160b880HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown14160b880ChannelPtr& operator[](uint32_t auiIndex) { return static_cast<Unknown14160b880ChannelPtr*>(data)[auiIndex]; }
    const Unknown14160b880ChannelPtr& operator[](uint32_t auiIndex) const { return static_cast<const Unknown14160b880ChannelPtr*>(data)[auiIndex]; }

    // src: f4decomp_symbols.json (BSTArray<BSTSmartPointer<BSAnimationGraphChannel,...>,BSTArrayHeapAllocator>::Remove)
    void BSTArray_Remove_2(uint32_t auiIndex, uint32_t auiCount);

    void Add(const Unknown14160b880ChannelPtr& aItem)
    {
        Unknown14160b880HeapFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown14160b880ChannelPtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown14160b880ChannelPtr* pSlot = static_cast<Unknown14160b880ChannelPtr*>(data) + index;
            if (pSlot) {
                new (pSlot) Unknown14160b880ChannelPtr(aItem);
            }
        }
    }

    uint32_t Find(bool (*aFunc)(Unknown14160b880ChannelPtr, const BSFixedString&), const BSFixedString& arKey)
    {
        uint32_t uiIndex = 0xffffffff;
        uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && uiIndex == 0xffffffff; ++i) {
            if (aFunc((*this)[i], arKey)) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }

    uint32_t ReverseFind(bool (*aFunc)(Unknown14160b880ChannelPtr, const BSFixedString&), const BSFixedString& arKey)
    {
        uint32_t uiIndex = 0xffffffff;
        for (uint32_t i = size - 1; i != 0xffffffff && uiIndex == 0xffffffff; --i) {
            if (aFunc((*this)[i], arKey)) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }
};

// A BSScrapArray of channel references.
class Unknown14160b880ScrapArray : public Unknown14160b880ScrapAllocator, public BSTArrayBase {
public:
    const Unknown14160b880ChannelPtr& operator[](uint32_t auiIndex) const { return static_cast<const Unknown14160b880ChannelPtr*>(data)[auiIndex]; }

    void Add(const Unknown14160b880ChannelPtr& aItem)
    {
        Unknown14160b880ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown14160b880ChannelPtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown14160b880ChannelPtr* pSlot = static_cast<Unknown14160b880ChannelPtr*>(data) + index;
            if (pSlot) {
                new (pSlot) Unknown14160b880ChannelPtr(aItem);
            }
        }
    }
};

// src: PC_PDB_2019 BSAnimationGraphManager (layout up to spBumpedChannelA)
class BSAnimationGraphManager {
public:
    virtual void Unk00();

    // Takes the given channels out of the bound channels and binds again the bumped channels of the same name.
    // src: PC_PDB_2019 0x14160b880 (UnregisterChannels<BSTArrayHeapAllocator>)
    void BSAnimationGraphManager_UnregisterChannels(const Unknown14160b880HeapArray& aspGraphChanA, Unknown14160b880ScrapArray& arRestoredChanA);

    uint32_t uiRefCount;
    Unknown14160b880HeapArray spBoundChannelA;
    Unknown14160b880HeapArray spBumpedChannelA;
};

void BSAnimationGraphManager::BSAnimationGraphManager_UnregisterChannels(const Unknown14160b880HeapArray& aspGraphChanA, Unknown14160b880ScrapArray& arRestoredChanA)
{
    for (uint32_t i = 0; i < aspGraphChanA.size; ++i) {
        if (aspGraphChanA[i]) {
            uint32_t uiIndex = spBoundChannelA.Find(ChannelFindFunctor_f, aspGraphChanA[i]->ChannelName);
            if (uiIndex != 0xffffffff) {
                spBoundChannelA.BSTArray_Remove_2(uiIndex, 1);
                uint32_t uiBumped = spBumpedChannelA.ReverseFind(ChannelFindFunctor_f, aspGraphChanA[i]->ChannelName);
                if (uiBumped != 0xffffffff) {
                    Unknown14160b880ChannelPtr spChannel(spBumpedChannelA[uiBumped]);
                    spBumpedChannelA.BSTArray_Remove_2(uiBumped, 1);
                    spBoundChannelA.Add(spChannel);
                    arRestoredChanA.Add(spChannel);
                }
            }
        }
    }
}
}   // namespace f4m_14160b880

// @f4 0x14160baf0
// BSAnimationGraphManager::VisitActiveGraph<<lambda_ef7c0a6e42a89a0011c8b92be30c7811> >   bsanimationgraphmanager.h:183
namespace f4m_14160bb00 {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope {
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

struct BSActiveGraphIfInactiveEvent {
};

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

class BShkbAnimationGraph {
public:
    uint64_t vtable;                                                    // 00
    uint64_t refCount;                                                  // 08
    BSTEventSource<BSActiveGraphIfInactiveEvent> ActiveGraphIfInactiveEventSource; // 10
};

// src: PC_PDB_2019 0x14160bb00
class BSAnimationGraphManager {
public:
    template <class Functor>
    void VisitActiveGraph(const Functor& arFunctorC) const;

    uint64_t vtable;                    // 00 BSTEventSink<BSAnimationGraphEvent>
    uint32_t refCount;                  // 08 BSIntrusiveRefCounted
    uint32_t pad0C;
    uint8_t spBoundChannelA[0x18];      // 10
    uint8_t spBumpedChannelA[0x18];     // 28
    uint32_t spGraphCapacity;           // 40 BSTSmallArray: high bit set = local storage
    uint32_t pad44;
    BShkbAnimationGraph* spGraphData;   // 48 heap pointer, or the local element
    uint32_t spGraphSize;               // 50
    uint32_t pad54;
    uint8_t spSubManagersA[0x18];       // 58
    uint8_t EventQueueA[0x18];          // 70
    uint8_t VariableCache[0x40];        // 88
    mutable BSSpinLock slUpdateLock;    // c8
    mutable BSSpinLock slDependentManagerLock; // d0
    uint32_t uiActiveGraph;             // d8
    uint32_t uiGenerateDepth;           // dc
};

// The lambda: tells the active graph that it is active again.
struct NotifyActiveGraphIfInactive {
    void operator()(BShkbAnimationGraph* apGraph) const
    {
        BSActiveGraphIfInactiveEvent event;
        apGraph->ActiveGraphIfInactiveEventSource.Notify(event);
    }
};

template <class Functor>
void BSAnimationGraphManager::VisitActiveGraph(const Functor& arFunctorC) const
{
    MemoryContextScope context(0x73);
    BSAutoLock<BSSpinLock> locker(slUpdateLock);
    if (uiActiveGraph < spGraphSize) {
        BShkbAnimationGraph* const* graphs = (spGraphCapacity & 0x80000000) ? &spGraphData : (BShkbAnimationGraph* const*)spGraphData;
        arFunctorC(graphs[uiActiveGraph]);
    }
}

template void BSAnimationGraphManager::VisitActiveGraph<NotifyActiveGraphIfInactive>(const NotifyActiveGraphIfInactive&) const;
}   // namespace f4m_14160bb00
