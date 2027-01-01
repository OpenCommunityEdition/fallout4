#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1409c4320
// NonMorphFaceManagement::InstanceData::~InstanceData   nonmorphfacemanagement.cpp:185
namespace f4m_1409c4330 {
extern bool DAT_145a5e420;  // whether the call is enabled

void ReleaseInternalHandle_f(void* object);  // the call

// src: reasoned name. Calls 0x1409c4a10 on the held object while DAT_145a5e420 is set.
void NonMorphFaceManagement_InstanceData_dtor(void* const* holder)
{
    if (DAT_145a5e420) {
        ReleaseInternalHandle_f(*holder);
    }
}
}   // namespace f4m_1409c4330

// @f4 0x1409c4340
// NonMorphFaceManagement::InstanceData::InstanceData   nonmorphfacemanagement.cpp:193
namespace f4m_1409c4350 {
void* NonMorphFaceManagement_InstanceData_ctor(void* rcx, void* rdx)
{
    void* temp = *static_cast<void**>(rdx);
    *static_cast<void**>(rcx) = temp;
    *static_cast<void**>(rdx) = nullptr;
    return rcx;
}
}   // namespace f4m_1409c4350

// @f4 0x1409c4360
// NonMorphFaceManagement::InstanceData::operator=   nonmorphfacemanagement.cpp:199
namespace f4m_1409c4370 {
extern "C" void ReleaseInternalHandle_f(void* self);
extern "C" uint8_t DAT_145a5e420;

struct Cls_1409c4370 {
    void* ptr;
};

extern "C" Cls_1409c4370* NonMorphFaceManagement_InstanceData_op_assign(Cls_1409c4370* self, Cls_1409c4370* other)
{
    if (DAT_145a5e420 != 0) {
        ReleaseInternalHandle_f(self->ptr);
        self->ptr = other->ptr;
        other->ptr = nullptr;
    } else {
        other->ptr = nullptr;
    }
    return self;
}
}   // namespace f4m_1409c4370

// @f4 0x1409c43c0
// NonMorphFaceManagement::InitSDM   nonmorphfacemanagement.cpp:158
namespace f4m_1409c43d0 {
extern BSSpinLock DAT_145a5f438; // guards the one-time setup
extern bool       DAT_145a5e420; // set once the setup ran

void BSSpinLock_Lock(BSSpinLock* lock, const char* name); // lock
void InitializeInternalHandleData();                                   // the setup

// Runs the setup once, under its lock.
void NonMorphFaceManagement_InitSDM()
{
    BSSpinLock_Lock(&DAT_145a5f438, NULL);
    if (!DAT_145a5e420)
    {
        InitializeInternalHandleData();
        DAT_145a5e420 = true;
    }
    uint32_t count = DAT_145a5f438.lockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        DAT_145a5f438.owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145a5f438.lockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_145a5f438.lockCount);
    }
}
}   // namespace f4m_1409c43d0

// @f4 0x1409c4420
// NonMorphFaceManagement::KillSDM   nonmorphfacemanagement.cpp:167
namespace f4m_1409c4430 {
extern BSSpinLock DAT_145a5f438;
extern unsigned char DAT_145a5e420;
extern unsigned char DAT_145a5e430;
extern unsigned long long DAT_145a5e410;
extern unsigned long long DAT_145a5e418;

extern void ReleaseInternalHandleData();
extern void NMFM_InternalInstanceData_dtor(void*);

void NonMorphFaceManagement_KillSDM()
{
    DAT_145a5f438.Lock(0);
    if (DAT_145a5e420)
    {
        ReleaseInternalHandleData();
        unsigned char* p = &DAT_145a5e430;
        for (int i = 0; i < 32; ++i)
        {
            NMFM_InternalInstanceData_dtor(p);
            p += 0x80;
        }
        DAT_145a5e410 = 0;
        DAT_145a5e418 = 0;
        DAT_145a5e420 = 0;
    }
    DAT_145a5f438.Unlock();
}
}   // namespace f4m_1409c4430

// @f4 0x1409c44c0
// NonMorphFaceManagement::RequestInstanceHandle   nonmorphfacemanagement.cpp:216
namespace f4m_1409c44d0 {
// src: PDB 1.10.155
extern bool DAT_145a5e420;   // `anonymous namespace'::bInitialized

void ReleaseInternalHandle_f(void* apInstanceData);   // `anonymous namespace'::ReleaseInternalHandle  // src: PDB 1.10.155
void BSFixedString_op_assign(BSFixedString* apDest, const BSFixedString* apSource);   // BSFixedString::operator=  // src: PDB 1.10.155

// src: PDB 1.10.155
class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    volatile long uiRefCount;   // 0x08
};

// src: PDB 1.10.155
template <class T>
class BSTSmartPointerIntrusiveRefCount
{
public:
    static void AddRef(T* apPtr)
    {
        _InterlockedIncrement(&apPtr->uiRefCount);
    }

    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                RefCountPolicy<T>::AddRef(pNew);
            pPtr = pNew;
            if (pOld)
                RefCountPolicy<T>::Release(pOld);
        }
        return *this;
    }

    void Release()
    {
        T* pGraph = pPtr;
        if (pGraph)
            RefCountPolicy<T>::Release(pGraph);
    }

    T* pPtr;   // 0x00
};

// src: PDB 1.10.155
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);   // 0x08
    virtual void EventSuccessfullyProcessed();                                // 0x10
    virtual void ModifyInitialAnimationStateImpl(bool abFirstPerson);         // 0x18
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arManager) const;   // 0x20
};

// src: PDB 1.10.155
struct NMFM_InternalInstanceData
{
    NMFM_InternalInstanceData* pNext;                                        // 0x00
    BSTSmartPointer<BSAnimationGraphManager> spGraphManager;                 // 0x08
    float* pChannelData;                                                     // 0x10
    BSFixedString* pChannelNames;                                            // 0x18
};

NMFM_InternalInstanceData* RetrieveInternalHandle_f(unsigned int auiNumChannels);   // `anonymous namespace'::RetrieveInternalHandle  // src: PDB 1.10.155

// src: PDB 1.10.155
class NonMorphFaceManagement
{
public:
    struct InstanceData
    {
        void* pInstanceData;   // 0x00
    };

    static void RequestInstanceHandle(InstanceData& arResult, unsigned int auiNumChannels, const BSFixedString* apChannelNames, IAnimationGraphManagerHolder& arGraphHolder);
};

// src: PC_PDB_2019 0x1409c44d0
void NonMorphFaceManagement::RequestInstanceHandle(InstanceData& arResult, unsigned int auiNumChannels, const BSFixedString* apChannelNames, IAnimationGraphManagerHolder& arGraphHolder)
{
    if (!DAT_145a5e420)
        return;

    ReleaseInternalHandle_f(arResult.pInstanceData);

    BSTSmartPointer<BSAnimationGraphManager> spanimGraph;
    if (arGraphHolder.GetAnimationGraphManagerImpl(spanimGraph) && spanimGraph.pPtr)
    {
        NMFM_InternalInstanceData* pHandle = RetrieveInternalHandle_f(auiNumChannels);
        pHandle->spGraphManager = spanimGraph;
        for (unsigned int i = 0; i < auiNumChannels; i++)
            BSFixedString_op_assign(&pHandle->pChannelNames[i], &apChannelNames[i]);
        arResult.pInstanceData = pHandle;
    }
    spanimGraph.Release();
}
}   // namespace f4m_1409c44d0

// @f4 0x1409c45d0
// NonMorphFaceManagement::SpeakSound   nonmorphfacemanagement.cpp:235
namespace f4m_1409c45e0 {
namespace BSResource
{
    template <class Traits> class EntryDB;
    template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template <class T, class Args> class Entry;
    template <class EntryType, class DB> class RHandleType
    {
    public:
        RHandleType& operator=(const RHandleType& other);

    private:
        EntryType* entry;
    };
}

namespace LipSynchAnimDB { struct DBTraits; }
class LipSynchAnim;
typedef BSResource::EntryDB<LipSynchAnimDB::DBTraits> LipDB;
typedef BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, LipDB>::CArgs LipArgs;
typedef BSResource::RHandleType<BSResource::Entry<LipSynchAnim*, LipArgs>, LipDB> LipHandle;

class BSSoundHandle
{
public:
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

class BSAnimationGraphManager;
class BSFixedString;

extern "C" bool DAT_145a5e420;

namespace NonMorphFaceManagement
{
    struct FaceInstance
    {
        FaceInstance* next;
        BSAnimationGraphManager* graphManager;
        float* channelValues;
        BSFixedString* channelNames;
        LipHandle animation;
        BSSoundHandle sound;
        uint32_t channelCount;
        float elapsedTime;
    };

    struct InstanceData
    {
        FaceInstance* instance;
    };

    // src: PC_PDB_2019 0x1409c45e0
    void SpeakSound(InstanceData& data, const LipHandle& animation, BSSoundHandle sound)
    {
        if (DAT_145a5e420) {
            FaceInstance* instance = data.instance;
            if (instance) {
                instance->animation = animation;
                instance->sound = sound;
                instance->elapsedTime = 0.0f;
            }
        }
    }
}
}   // namespace f4m_1409c45e0

// @f4 0x1409c4800
// `anonymous namespace'::NMFM_InternalInstanceData::NMFM_InternalInstanceData   nonmorphfacemanagement.cpp:52
namespace f4m_1409c4810 {
// Stand-in for BSFixedString; its default constructor is BSFixedString_ctor.
class BSFixedString_FUN_141b41ca0
{
public:
    BSFixedString_FUN_141b41ca0() throw();

    const char* data;
};

// A header followed in the same block by count indices and count names.
class NameTable_FUN_1409c4810
{
public:
    explicit NameTable_FUN_1409c4810(uint32_t count);

    void* first;                                // 0x00
    void* second;                               // 0x08
    uint32_t* indices;                          // 0x10
    BSFixedString_FUN_141b41ca0* names;         // 0x18
    void* unknown20;                            // 0x20
    struct Selection
    {
        Selection() : index(0xFFFFFFFF), flags(0) {}

        uint32_t index;
        uint16_t flags;
    } selection;                                // 0x28
    uint32_t count;                             // 0x30
    // 0x38: indices[count], then names[count]
};

NameTable_FUN_1409c4810::NameTable_FUN_1409c4810(uint32_t count)
    : first(0), second(0), unknown20(0), count(count)
{
    indices = (uint32_t*)((char*)this + 0x38);
    memset(indices, 0, count * sizeof(uint32_t));
    names = (BSFixedString_FUN_141b41ca0*)(indices + this->count);
    for (uint32_t i = 0; i < this->count; ++i)
        new (&names[i]) BSFixedString_FUN_141b41ca0;
}
}   // namespace f4m_1409c4810

// @f4 0x1409c4a00
// `anonymous namespace'::ReleaseInternalHandle   nonmorphfacemanagement.cpp:86
namespace f4m_1409c4a10 {
class LipSynchAnim;
namespace LipSynchAnimDB { struct DBTraits; }

namespace BSResource
{
    struct EntryBase {};

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template<class Traits> class EntryDB;
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };

    template<class Resource, class Args> class Entry : public EntryBase
    {
    };

    template<class T> class EntryQueue
    {
    public:
        void Push(T* apEntry);

        T* pHead;
        T* pTail;
        uint64_t uiCount;
    };

    template<class T, unsigned int N> class EntryBucketQueue
    {
    public:
        void Push(T* apEntry) { const unsigned int uiNext = uiStep + 1; Buckets[uiNext % N].Push(apEntry); }

        EntryQueue<T> Buckets[N];
        volatile unsigned int uiStep;
    };

    typedef EntryDB<LipSynchAnimDB::DBTraits> LipDB;
    typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, LipDB>::CArgs> LipEntry;

    template<> class EntryDB<LipSynchAnimDB::DBTraits>
    {
    public:
        char pad0000[0x2700];
        EntryBucketQueue<LipEntry, 2> ReleaseQueue;
    };

    template<class T, class DB> class RHandleType
    {
    public:
        __forceinline void Release()
        {
            T* entry = pEntry;
            if (entry)
            {
                pEntry = 0;
                DB* db = DAT_1458d0790;
                if (EntryDBBaseUtil::ReleaseEntryAction(entry))
                    db->ReleaseQueue.Push(entry);
            }
        }

        T* pEntry;
        static DB* DAT_1458d0790;
    };
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    volatile long uiRefCount;
};

template<class T> class BSTSmartPointer
{
public:
    void Reset()
    {
        T* object = pPtr;
        if (object)
        {
            pPtr = 0;
            if (_InterlockedDecrement(&object->uiRefCount) == 0)
                delete object;
        }
    }

    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace
{
    struct NMFM_InternalInstanceData
    {
        ~NMFM_InternalInstanceData();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        NMFM_InternalInstanceData* pNext;
        BSTSmartPointer<BSAnimationGraphManager> spGraphManager;
        uint32_t* pChannelValues;
        void* pChannelNames;
        BSResource::RHandleType<BSResource::LipEntry, BSResource::LipDB> hAnim;
    };
}

extern BSSpinLock DAT_145a5f438;
extern NMFM_InternalInstanceData* DAT_145a5e410;
extern NMFM_InternalInstanceData* DAT_145a5e418;
extern char DAT_145a5e430[0x1000];

namespace
{
    // src: PC_PDB_2019 0x1409c4a10
    void ReleaseInternalHandle(NMFM_InternalInstanceData* apData)
    {
        DAT_145a5f438.Lock();

        NMFM_InternalInstanceData* current = DAT_145a5e410;
        NMFM_InternalInstanceData* previous = 0;
        while (current)
        {
            if (current == apData)
            {
                if (current == DAT_145a5e410)
                    DAT_145a5e410 = DAT_145a5e410->pNext;
                else
                    previous->pNext = current->pNext;
                break;
            }
            previous = current;
            current = current->pNext;
        }

        char* address = reinterpret_cast<char*>(apData);
        if (address >= DAT_145a5e430 && address < DAT_145a5e430 + sizeof(DAT_145a5e430))
        {
            apData->hAnim.Release();
            apData->pNext = DAT_145a5e418;
            apData->spGraphManager.Reset();
            DAT_145a5e418 = apData;
        }
        else
        {
            delete apData;
        }

        DAT_145a5f438.Unlock();
    }
}
}   // namespace f4m_1409c4a10

// @f4 0x1409c4ea0
// <lambda_74b4fbc4558abf27711e486372fb4aa4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409c4eb0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_74b4fbc4_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409c4eb0

// @f4 0x1409c4f50
// <lambda_9d90c14a09f05f4763c6b52f570d5445>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409c4f60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9d90c14a_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409c4f60

// @f4 0x1409c4fa0
// <lambda_9d90c14a09f05f4763c6b52f570d5445>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409c4fb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9d90c14a(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409c4fb0

// @f4 0x1409c5200
// `anonymous namespace'::NMFM_InternalInstanceData::~NMFM_InternalInstanceData   nonmorphfacemanagement.cpp:33
namespace f4m_1409c5210 {
extern "C" void BSFixedString_dtor(void* str);

struct LipSynchAnimEntryBase
{
    char pad[0x10];
};

struct EntryQueue
{
    void* pHead;
    void* pTail;
    uint64_t uiLock;
};

// A double-buffered entry queue: index selects the queue currently being drained, so pushes go to the other one.
struct QueuePair
{
    EntryQueue& GetNext() { uint32_t i = index + 1; return aQueues[i % 2]; }
    EntryQueue aQueues[2];
    volatile uint32_t index;
};
struct LipSynchAnimEntryQueue
{
    char pad[0x2700];
    QueuePair kQueues;
};

extern "C" LipSynchAnimEntryQueue* DAT_1458d0790;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(LipSynchAnimEntryBase* entry);
extern "C" void BSResource_EntryQueue_Push(EntryQueue* queue, LipSynchAnimEntryBase* entry);

struct RefCountedOwner
{
    virtual void Destroy(unsigned int arg) = 0;
    long refCount;
};

namespace {

struct NMFM_InternalInstanceData
{
    char pad00[8];
    RefCountedOwner* owner;
    char pad10[8];
    BSFixedString* names;
    LipSynchAnimEntryBase* target;
    char pad28[8];
    uint32_t count;

    ~NMFM_InternalInstanceData();
};

// src: PC_PDB_2019 0x1409c5210
NMFM_InternalInstanceData::~NMFM_InternalInstanceData()
{
    uint32_t i = 0;
    if (count > 0) {
        do {
            BSFixedString* name = names + i;
            BSFixedString_dtor(name);
            ++i;
        } while (i < count);
    }

    LipSynchAnimEntryBase* entry = target;
    if (entry) {
        LipSynchAnimEntryQueue* queue = DAT_1458d0790;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            BSResource_EntryQueue_Push(&queue->kQueues.GetNext(), entry);
        }
    }

    RefCountedOwner* ownerRef = owner;
    if (ownerRef && _InterlockedDecrement(&ownerRef->refCount) == 0)
        ownerRef->Destroy(1);
}

}
}   // namespace f4m_1409c5210

// @f4 0x1409c5300
// `anonymous namespace'::EachGraphMgrFunctor::operator()   nonmorphfacemanagement.cpp:143
namespace f4m_1409c5310 {
class VisitedItem;
class VisitContext;

void BSAnimationGraphManager_ForEachAnimationGraph(VisitedItem* item, VisitContext* context);  // handles one item in the context

// src: reasoned name (one instance of a visitor functor template). Hands the item and its context to the handler
// and asks for the next item.
struct ContextVisitor {
    uint32_t EachGraphMgrFunctor_op_call(VisitedItem* item);

    VisitContext* context;  // 00
};

uint32_t ContextVisitor::EachGraphMgrFunctor_op_call(VisitedItem* item)
{
    BSAnimationGraphManager_ForEachAnimationGraph(item, context);
    return 1;
}
}   // namespace f4m_1409c5310

// @f4 0x1409c5320
// BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_1409c5330 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    IntrusiveCountedObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* BSTSmartPointer_scalar_deleting_destructor(IntrusiveCountedPointer* holder, uint32_t flags)
{
    IntrusiveCountedObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1409c5330

// @f4 0x1409c5390
// `anonymous namespace'::NMFM_InternalInstanceData::`scalar deleting destructor'
namespace f4m_1409c53a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void NMFM_InternalInstanceData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NMFM_InternalInstanceData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NMFM_InternalInstanceData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1409c53a0

// @f4 0x142a73d70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a73d80 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a73d80

// @f4 0x142a73d80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a73d90 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a73d90

// @f4 0x142a73d90
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a73da0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a73da0

// @f4 0x142a73da0
// `anonymous namespace'::`dynamic initializer for 'ProtectInternalDataLock''   nonmorphfacemanagement.cpp:45
namespace f4m_142a73db0 {
extern int DAT_145a5f43c;

void init_ProtectInternalDataLock()
{
    DAT_145a5f43c = 0;
}
}   // namespace f4m_142a73db0

// @f4 0x142bc6240
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc6250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc6250

// @f4 0x142bc6250
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bc6260 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc6260
