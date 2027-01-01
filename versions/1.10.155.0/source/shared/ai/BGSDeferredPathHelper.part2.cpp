#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

// @f4 0x14000c5a0
// BGSDeferredPathHelper::BuildDeferredPath   bgsdeferredpathhelper.cpp:27
namespace f4m_14000c5a0 {
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* apObject) {
        T* pOld = pObject;
        if (apObject != pOld) {
            if (apObject)
                apObject->IncRef();
            pObject = apObject;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSPathingCell;

class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& arLoc);
    BSPathingLocation& operator=(const BSPathingLocation& arLoc);
    ~BSPathingLocation();

    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

struct BSPathingStart {
    BSPathingLocation Location;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef() {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

    volatile long uiRefCount;
    BSPathingStart Start;
};

extern void BSActorPathingMessageQueue_scalar_deleting_destructor(class BSActorPathingMessageQueue*, unsigned) throw();
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();

class BSActorPathingMessageQueue {
public:
    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    void IncRef() { _InterlockedIncrement(&refs); }
    void DecRef() {
        if (_InterlockedDecrement(&refs) == 0)
            BSActorPathingMessageQueue_scalar_deleting_destructor(this, 1);
    }
    struct Messages {
        unsigned capacity;
        __declspec(align(8)) char localMessages[24];
        BSTArrayBase count;
        Messages() : capacity(0x80000000) { BSTArrayBase_ctor(&count); }
    };
    struct QueueLock : BSSpinLock {
        QueueLock() {
            owningThread = 0;
            lockCount = 0;
        }
    };
    BSActorPathingMessageQueue() : refs(0), MessagesALock() {}

    long refs;
    Messages MessagesA;
    QueueLock MessagesALock;
};

class Actor {
public:
    bool CalculatePredictedPathLocation(float afLookAheadTime, BSPathingLocation& arOutPredictedLocation);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspPathingRequest);
};

class BSPathManager {
public:
    bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                   const BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount>& aspMessageQueue,
                   bool abQueueIfPossible);
};

extern unsigned DAT_1458cd0c8;
extern char DAT_1458cd0a8[];
extern unsigned char* BSPathManager_ctor(char* pStorage) throw();
extern void QInstance_2_destroy_instance() throw();
static inline BSPathManager* GetPathManager() throw() {
    if (!(DAT_1458cd0c8 & 1)) {
        DAT_1458cd0c8 |= 1;
        BSPathManager_ctor(DAT_1458cd0a8);
        atexit(QInstance_2_destroy_instance);
    }
    return reinterpret_cast<BSPathManager*>(DAT_1458cd0a8);
}

class BGSDeferredPathHelper {
public:
    bool BuildDeferredPath(Actor& arActor, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                           float afLookAheadTime, bool abUseStartLocation);

    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spMessageQueue;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    bool bPathBuilt;
};

// src: PC_PDB_2019 0x14000c5a0
bool BGSDeferredPathHelper::BuildDeferredPath(Actor& arActor, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                                              float afLookAheadTime, bool abUseStartLocation)
{
    BSPathingLocation originalStart(aspRequest->Start.Location);
    BSPathingLocation predictedStart(aspRequest->Start.Location);
    bool bResult;
    if (abUseStartLocation || (afLookAheadTime > 0.0f && arActor.CalculatePredictedPathLocation(afLookAheadTime, predictedStart))) {
        BSPathingRequest* pRequest = aspRequest.pObject;
        const unsigned char uiClientData = pRequest->Start.Location.uiClientData;
        pRequest->Start.Location = predictedStart;
        pRequest->Start.Location.uiClientData = uiClientData;
        if (!spMessageQueue.pObject)
            spMessageQueue = new BSActorPathingMessageQueue();
        if (GetPathManager()->BuildPath(aspRequest, spMessageQueue, true)) {
            bPathBuilt = true;
            spRequest = aspRequest.pObject;
            bResult = true;
            goto done;
        }
    }
    {
        BSPathingRequest* pRequest = aspRequest.pObject;
        const unsigned char uiClientData = pRequest->Start.Location.uiClientData;
        pRequest->Start.Location = originalStart;
        pRequest->Start.Location.uiClientData = uiClientData;
        bResult = arActor.SetPathfindingGoal(aspRequest);
    }
done:
    return bResult;
}
}   // namespace f4m_14000c5a0

// @f4 0x14000e330
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::LoadEntryFromQueue   bsresourceentrydb.h:653
namespace f4m_14000e330 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint64_t s = static_cast<uint64_t>(uiStep + (BUCKETS - 1U));
        Buckets[s % BUCKETS].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource

class NiNode;

namespace BSModelDB {
struct DBTraits {
    typedef NiPointer<NiNode> DataType;
    struct ArgsType {
        int32_t eLODFadeMult;
        uint32_t uiLoadLevel;
        bool bFlags;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData,
        uint32_t& arUserFlags);
};
}  // namespace BSModelDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[69792];
    EntryBucketQueue<EntryType, 512> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x14000e330
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BSModelDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data, apEntry->UserFlags);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace f4m_14000e330
