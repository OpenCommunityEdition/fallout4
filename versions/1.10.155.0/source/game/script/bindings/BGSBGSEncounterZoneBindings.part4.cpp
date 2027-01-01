#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x1413a6870
// <lambda_ae89de014c9ac0de9be5861038cc5a8c>::operator()   bgsbgsencounterzonebindings.cpp:83
namespace f4m_1413a6880 {
// The block of a BSTArray on the scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};

struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ScrapPointerCollector {
    uint32_t lambda_ae89de01_op_call(void* item);

    ScrapPointerArray* array;
};

// Appends item to the collected array; always continues.
uint32_t ScrapPointerCollector::lambda_ae89de01_op_call(void* item) {
    ScrapPointerArray* items = array;
    uint32_t capacity = items->allocator.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&items->allocator);
    uint32_t index = items->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff) {
        new (&static_cast<void**>(items->allocator.data)[index]) void*(item);
    }
    return 1;
}
}   // namespace f4m_1413a6880

// @f4 0x1413a68f0
// GameScript::`anonymous namespace'::mem_EncounterZone_CountActors   bgsbgsencounterzonebindings.cpp:101
namespace f4m_1413a6900 {
namespace BSScript { class IVirtualMachine; }
class BGSKeyword;
class BGSEncounterZone;
class Actor;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : iBits(rhs.iBits) {}
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
typedef BSPointerHandle<Actor> ActorHandle;

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator(const BSTArrayIterator& other) : pEntry(other.pEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { if (size == 0) return 0; return static_cast<T*>(data); }
    BSTArrayIterator<T> end() { if (size == 0) return 0; return static_cast<T*>(data) + size; }
};
template <class T> class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
class BSSemaphore
{
public:
    void* hSemaphore;  // name is a guess
};
class PositionPlayerEvent;
class ProcessLists : public BSTEventSink<PositionPlayerEvent>,
                     public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    ActorHandle hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<ActorHandle> HighActorHandleArray;
    BSTArray<ActorHandle> LowActorHandleArray;
    BSTArray<ActorHandle> MiddleHighActorHandleArray;
    BSTArray<ActorHandle> MiddleLowActorHandleArray;
    BSTArray<ActorHandle>* AllProcessArrays[4];  // One entry per process level.
};

extern ProcessLists* DAT_1458cee98;  // pinstanceS

namespace BSContainer {
    enum ForEachResult { STOP, CONTINUE };
}

// Counting visitor the lambda captures by reference (adds one per matching actor). Name is a guess.
struct CountActor {
    int& count;
};

struct lambda_8a7466084a65bc66e5a651a5a7392753 {
    BGSEncounterZone* apSelf;
    BGSKeyword*& required;
    BGSKeyword*& excluded;
    CountActor& visitor;
};

extern BSContainer::ForEachResult lambda_8a746608_op_call(
    const lambda_8a7466084a65bc66e5a651a5a7392753*, ActorHandle);

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x1413a6900
int mem_EncounterZone_CountActors(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
    BGSEncounterZone* apSelf, BGSKeyword* arg1, BGSKeyword* arg2)
{
    int count = 0;
    CountActor visitor = { count };
    BGSKeyword* required = arg1;
    BGSKeyword* excluded = arg2;
    lambda_8a7466084a65bc66e5a651a5a7392753 visit = { apSelf, required, excluded, visitor };
    ProcessLists* lists = DAT_1458cee98;
    BSContainer::ForEachResult result = BSContainer::CONTINUE;
    for (unsigned int level = 0; level < 4 && result == BSContainer::CONTINUE; ++level) {
        BSTArray<ActorHandle>* actors = lists->AllProcessArrays[level];
        for (ActorHandle handle : *actors) {
            result = lambda_8a746608_op_call(&visit, handle);
            if (result != BSContainer::CONTINUE)
                break;
        }
    }
    return count;
}
}
}
}   // namespace f4m_1413a6900

// @f4 0x1413a7370
// ProcessLists::ForAllActors<<lambda_8a7466084a65bc66e5a651a5a7392753> >   processlists.h:546
namespace f4m_1413a7380 {
enum ForEachResult { kStop, kContinue };

struct ActorVisitor;

ForEachResult lambda_8a746608_op_call(const ActorVisitor& aVisitor, const uint32_t& arValue);

class ActorHandleArray
{
public:
    class iterator
    {
    public:
        iterator(uint32_t* apEntry) : entry(apEntry) {}
        uint32_t operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        uint32_t* entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    template <class F>
    ForEachResult ForEach(const F& arFunctor) const
    {
        ForEachResult result = kContinue;
        for (iterator it = begin(), last = end(); it != last; ++it) {
            result = lambda_8a746608_op_call(arFunctor, *it);
            if (result != kContinue)
                break;
        }
        return result;
    }

    uint32_t* data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

class ProcessLists
{
public:
    ForEachResult ProcessLists_ForAllActors(const ActorVisitor& aVisitor) const;

    uint64_t unknown00[20];
    ActorHandleArray* AllProcessArrays[4];
};

// src: PC_PDB_2019 0x1413a7380 (ProcessLists::ForAllActors<lambda>; placeholder name)
ForEachResult ProcessLists::ProcessLists_ForAllActors(const ActorVisitor& aVisitor) const
{
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < 4 && result == kContinue; ++i)
        result = AllProcessArrays[i]->ForEach(aVisitor);
    return result;
}
}   // namespace f4m_1413a7380

// @f4 0x1413a7400
// ProcessLists::ForAllActors<<lambda_ceb76a2ce2581d2dc1e5d0cd88da9f2f> >   processlists.h:546
namespace f4m_1413a7410 {
enum ForEachResult { kStop, kContinue };

struct ActorVisitor;

ForEachResult lambda_ceb76a2c_op_call(const ActorVisitor& aVisitor, const uint32_t& arValue);

class ActorHandleArray
{
public:
    class iterator
    {
    public:
        iterator(uint32_t* apEntry) : entry(apEntry) {}
        uint32_t operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        uint32_t* entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    template <class F>
    ForEachResult ForEach(const F& arFunctor) const
    {
        ForEachResult result = kContinue;
        for (iterator it = begin(), last = end(); it != last; ++it) {
            result = lambda_ceb76a2c_op_call(arFunctor, *it);
            if (result != kContinue)
                break;
        }
        return result;
    }

    uint32_t* data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

class ProcessLists
{
public:
    ForEachResult ProcessLists_ForAllActors_2(const ActorVisitor& aVisitor) const;

    uint64_t unknown00[20];
    ActorHandleArray* AllProcessArrays[4];
};

// src: PC_PDB_2019 0x1413a7410 (ProcessLists::ForAllActors<lambda>; placeholder name)
ForEachResult ProcessLists::ProcessLists_ForAllActors_2(const ActorVisitor& aVisitor) const
{
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < 4 && result == kContinue; ++i)
        result = AllProcessArrays[i]->ForEach(aVisitor);
    return result;
}
}   // namespace f4m_1413a7410

// @f4 0x1413a7490
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_8a7466084a65bc66e5a651a5a7392753> >   bstarray.h:700
namespace f4m_1413a74a0 {
class Visitor
{
public:
    uint32_t lambda_8a746608_op_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->lambda_8a746608_op_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1413a74a0

// @f4 0x1413a7510
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_ceb76a2ce2581d2dc1e5d0cd88da9f2f> >   bstarray.h:700
namespace f4m_1413a7520 {
struct FormVisitor;
struct FormId
{
    uint32_t value;
};

uint32_t lambda_ceb76a2c_op_call(FormVisitor* visitor, const FormId& id);

struct FormIdArray
{
    FormId* entries;
    uint32_t capacity;
    uint32_t allocator;
    uint32_t count;

    FormId* GetIterator(uint32_t index)
    {
        FormId* iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }

    uint32_t BSTArray_ForEach_2(FormVisitor* visitor);
};

uint32_t FormIdArray::BSTArray_ForEach_2(FormVisitor* visitor)
{
    FormId* begin = GetIterator(0);
    FormId* end = GetIterator(count);
    uint32_t result = 1;
    while (begin != end)
    {
        FormId id = *begin;
        result = lambda_ceb76a2c_op_call(visitor, id);
        if (result != 1)
        {
            break;
        }
        ++begin;
    }
    return result;
}
}   // namespace f4m_1413a7520

// @f4 0x1413a7590
// GameScript::`anonymous namespace'::ForEachEncounterZoneActor<<lambda_7d356661ac978a88bed37038154ffeb8> >   bgsbgsencounterzonebindings.cpp:42
namespace f4m_1413a75a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class Actor;
class BGSKeyword;
class BGSEncounterZone;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: PC_PDB_2019 (ProcessLists: the four process-level actor lists at 0xa0)
class ProcessLists
{
public:
    enum
    {
        PROCESS_LEVEL_COUNT = 4,
    };

    char cProcessLists[0xa0];
    BSTArray<BSPointerHandle<Actor> >* pAllProcesses[PROCESS_LEVEL_COUNT];
};

extern ProcessLists* DAT_1458cee98;   // ProcessLists::pinstanceS

namespace GameScript
{
    namespace
    {
        // Visits an actor of the encounter zone that has the required keyword and not the excluded one.
        template <class F>
        class lambda_8a7466084a65bc66e5a651a5a7392753
        {
        public:
            BSContainer::ForEachResult operator()(BSPointerHandle<Actor> ahActor) const { return lambda_8a746608_op_call(ahActor); }
            BSContainer::ForEachResult lambda_8a746608_op_call(BSPointerHandle<Actor> ahActor) const;   // <lambda_8a74...>::operator()

            const BGSEncounterZone& rZone;
            BGSKeyword*& rpRequired;
            BGSKeyword*& rpExcluded;
            const F& rFunctor;
        };

        // The script functor the actors are handed to.
        class lambda_7d356661ac978a88bed37038154ffeb8
        {
        };

        // Calls the functor for each loaded actor in the encounter zone (with the required keyword, without the excluded one).
        // src: PC_PDB_2019 0x1413a75a0
        template <class F>
        void ForEachEncounterZoneActor(const BGSEncounterZone& arZone, BGSKeyword* apRequired, BGSKeyword* apExcluded, const F& functor)
        {
            ProcessLists* pLists = DAT_1458cee98;
            const lambda_8a7466084a65bc66e5a651a5a7392753<F> kVisitor = { arZone, apRequired, apExcluded, functor };
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            for (unsigned int i = 0; i < ProcessLists::PROCESS_LEVEL_COUNT && eResult == BSContainer::Continue; ++i)
                eResult = pLists->pAllProcesses[i]->ForEach(kVisitor);
        }

        template void ForEachEncounterZoneActor<lambda_7d356661ac978a88bed37038154ffeb8>(const BGSEncounterZone& arZone, BGSKeyword* apRequired,
                                                                                       BGSKeyword* apExcluded,
                                                                                       const lambda_7d356661ac978a88bed37038154ffeb8& functor);
    }
}
}   // namespace f4m_1413a75a0

// @f4 0x1413a7640
// GameScript::`anonymous namespace'::ForEachEncounterZoneActor<<lambda_ae89de014c9ac0de9be5861038cc5a8c> >   bgsbgsencounterzonebindings.cpp:42
namespace f4m_1413a7650 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class Actor;
class BGSKeyword;
class BGSEncounterZone;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: PC_PDB_2019 (ProcessLists: the four process-level actor lists at 0xa0)
class ProcessLists
{
public:
    enum
    {
        PROCESS_LEVEL_COUNT = 4,
    };

    char cProcessLists[0xa0];
    BSTArray<BSPointerHandle<Actor> >* pAllProcesses[PROCESS_LEVEL_COUNT];
};

extern ProcessLists* DAT_1458cee98;   // ProcessLists::pinstanceS

namespace GameScript
{
    namespace
    {
        // Visits an actor of the encounter zone that has the required keyword and not the excluded one.
        template <class F>
        class lambda_ceb76a2ce2581d2dc1e5d0cd88da9f2f
        {
        public:
            BSContainer::ForEachResult operator()(BSPointerHandle<Actor> ahActor) const { return lambda_ceb76a2c_op_call(ahActor); }
            BSContainer::ForEachResult lambda_ceb76a2c_op_call(BSPointerHandle<Actor> ahActor) const;   // <lambda_ceb7...>::operator()

            const BGSEncounterZone& rZone;
            BGSKeyword*& rpRequired;
            BGSKeyword*& rpExcluded;
            const F& rFunctor;
        };

        // The script functor the actors are handed to.
        class lambda_ae89de014c9ac0de9be5861038cc5a8c
        {
        };

        // Calls the functor for each loaded actor in the encounter zone (with the required keyword, without the excluded one).
        // src: PC_PDB_2019 0x1413a7650
        template <class F>
        void ForEachEncounterZoneActor(const BGSEncounterZone& arZone, BGSKeyword* apRequired, BGSKeyword* apExcluded, const F& functor)
        {
            ProcessLists* pLists = DAT_1458cee98;
            const lambda_ceb76a2ce2581d2dc1e5d0cd88da9f2f<F> kVisitor = { arZone, apRequired, apExcluded, functor };
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            for (unsigned int i = 0; i < ProcessLists::PROCESS_LEVEL_COUNT && eResult == BSContainer::Continue; ++i)
                eResult = pLists->pAllProcesses[i]->ForEach(kVisitor);
        }

        template void ForEachEncounterZoneActor<lambda_ae89de014c9ac0de9be5861038cc5a8c>(const BGSEncounterZone& arZone, BGSKeyword* apRequired,
                                                                                       BGSKeyword* apExcluded,
                                                                                       const lambda_ae89de014c9ac0de9be5861038cc5a8c& functor);
    }
}
}   // namespace f4m_1413a7650
