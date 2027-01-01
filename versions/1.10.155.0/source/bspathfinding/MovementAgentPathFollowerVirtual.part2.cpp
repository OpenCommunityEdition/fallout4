#include "f4_common.h"
#include <intrin.h>
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x142542f60
// MovementAgentPathFollowerVirtual::StopMoving   movementagentpathfollowervirtual.cpp:648
namespace f4m_142542f70 {
void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock);

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock() { if (pLock) BSReadWriteLock_UnlockWrite(pLock); }

    BSReadWriteLock* pLock;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();

    void DecRef() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            delete this;
    }

    unsigned int uiRefCount;
};

class BSPathingSolution;
void BSPathingSolution_dtor(BSPathingSolution* apSolution);

class BSPathingSolution {
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void DecRef() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            BSPathingSolution_dtor(this);
            operator delete(this);
        }
    }

    unsigned int uiRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* apNew) {
        if (pPtr != apNew) {
            T* pOld = pPtr;
            pPtr = apNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }

    T* pPtr;
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    void* pUnknown08;
    void* pUnknown10;
};

class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };
class IMovementQueryPathFollowing { public: virtual ~IMovementQueryPathFollowing(); };

class IMovementSetPathFollowing {
public:
    enum STOP_MOVING_PREFERENCE { kStopNow = 0 };
    enum STOP_MOVING_RESULT { kNotStopped = 0, kStopping = 1, kStopped = 2 };

    virtual ~IMovementSetPathFollowing();
    virtual STOP_MOVING_RESULT StopMoving(STOP_MOVING_PREFERENCE aePreference) = 0;
};

class MovementAgentPathFollowerVirtual : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent,
                                         public IMovementQueryPathFollowing, public IMovementSetPathFollowing {
public:
    enum PATH_FOLLOWER_STATE { kState0, kState1, kState2, kStateStopped };

    // src: PDB signature
    virtual STOP_MOVING_RESULT StopMoving(STOP_MOVING_PREFERENCE aePreference);

    BSReadWriteLock Lock;
    PATH_FOLLOWER_STATE eState;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
    void* pRegisterInterface;
};

IMovementSetPathFollowing::STOP_MOVING_RESULT MovementAgentPathFollowerVirtual::StopMoving(STOP_MOVING_PREFERENCE aePreference)
{
    BSAutoWriteLock kLock(&Lock);
    STOP_MOVING_RESULT eResult = kNotStopped;
    if (aePreference == kStopNow) {
        eState = kStateStopped;
        spRequest = 0;
        spPath = 0;
        eResult = kStopped;
    }
    return eResult;
}
}   // namespace f4m_142542f70

// @f4 0x142b3d670
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementAgentPathFollowerVirtual''   movementagentpathfollowervirtual.cpp:41
namespace f4m_142b3d680 {
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}

class MovementAgent {
public:
    static void RegisterSaveType(uint8_t saveType, const BSFixedString& name);
};

struct NoOpPreviousValueFunctor {
    uint8_t dummy;
};

struct BSTScatterTable {
    uint8_t pad[0x618];
    void* entries;
};

struct BSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
extern uint32_t DAT_146594d20;
extern BSFixedString typeString;
extern void* DAT_146594d10;
extern const void* DAT_1430341d0;
extern const void* DAT_143034210;
void QClassAgentType_2_destroy_typeString();
void destroy_autoRegisterMovementAgentPathFollowerVirtual();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance();
bool BSTScatterTableKernel_SetAt(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash(table);
    }
}

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementAgentPathFollowerVirtual>.
// src: PC_PDB_2019 0x142b3d680
int InitMovementAgentPathFollowerVirtualCreator_142b3d680() {
    {
        if ((DAT_146594d20 & 1) == 0) {
            DAT_146594d20 |= 1;
            new (&typeString) BSFixedString("Virtual Path Follower");
            atexit(QClassAgentType_2_destroy_typeString);
        }
        DAT_146594d10 = const_cast<void*>(static_cast<const void*>(&DAT_1430341d0));
        void* creator = &DAT_146594d10;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry(&mgr.table, typeString, creator);
        DAT_146594d10 = const_cast<void*>(static_cast<const void*>(&DAT_143034210));
        MovementAgent::RegisterSaveType(14, typeString);
    }
    return atexit(destroy_autoRegisterMovementAgentPathFollowerVirtual);
}
}   // namespace f4m_142b3d680
