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
