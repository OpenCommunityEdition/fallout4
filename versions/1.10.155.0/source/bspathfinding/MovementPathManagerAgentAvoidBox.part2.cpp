#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "Setting.h"

// @f4 0x14254b6c0
// MovementPathManagerAgentAvoidBox::ClearPath   movementpathmanageragentavoidbox.cpp:882
namespace f4m_14254b6d0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pointer, bool aligned);
};

class BSPathingSolution {
public:
    ~BSPathingSolution();
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    volatile long refCount;
};

#pragma comment(linker, "/alternatename:??1BSPathingSolution@@QEAA@XZ=??1Container14249c4f0@@QEAA@XZ")

class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    volatile long refCount;
};

class MovementAvoidBoxPath {
public:
    virtual ~MovementAvoidBoxPath();
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
    template <class T> static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    ~BSTSmartPointer()
    {
        if (pointer)
            Policy::Release(pointer);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* next = other.pointer;
        T* previous = pointer;
        if (next != previous) {
            if (next)
                Policy::Acquire(next);
            pointer = next;
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }

    void reset()
    {
        T* previous = pointer;
        if (previous) {
            pointer = nullptr;
            Policy::Release(previous);
        }
    }

private:
    T* pointer;
};

class MovementAvoidBoxResultSignal {
public:
    enum RESULT_TYPE { kNoResult = 0 };

    struct Result {
        RESULT_TYPE type;
        BSTSmartPointer<MovementAvoidBoxPath> path;
    };

    bool TakeResult(Result& output)
    {
        const bool ready = _InterlockedCompareExchange(&signalState, kReading, kComplete) == kComplete;
        if (ready) {
            output = result;
            _InterlockedExchange(&signalState, kEmpty);
        }
        return ready;
    }

private:
    enum { kReading = -1, kEmpty = 0, kComplete = 1 };
    Result result;
    volatile long signalState;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    unsigned int writerThread;
    volatile unsigned int lockState;
};

template <class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class MovementAvoidBoxManager {
public:
    bool RemoveOperation(unsigned int agentId);
};

extern "C" bool DAT_1438ab6d8;
extern "C" MovementAvoidBoxManager* DAT_145a6bda8;

class MovementAgent {
public:
    virtual ~MovementAgent();

private:
    unsigned int agentFlags;
    const void* movementState;
};

struct IMovementPathManagerAgent {
    virtual ~IMovementPathManagerAgent();
    virtual void ClearPath() = 0;
};

class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent {
protected:
    unsigned int agentId;
    void* movementController;
};

class MovementPathManagerAgentAvoidBox : public MovementPathManagerAgent {
public:
    virtual void ClearPath();

private:
    enum QueryState { kIdle, kPending };
    QueryState queryState;
    float queryTime;
    unsigned char avoidanceLocation[0x30];
    float stopDistance;
    float stopTime;
    float avoidanceAngle;
    MovementAvoidBoxResultSignal resultSignal;
    BSReadWriteLock pathLock;
    BSTSmartPointer<BSPathingDoor> currentDoor;
    BSTSmartPointer<BSPathingDoor> pendingDoor;
    BSTSmartPointer<BSPathingSolution> alternatePath;
};

// src: PC_PDB_2019 0x14254b6d0
void MovementPathManagerAgentAvoidBox::ClearPath()
{
    if (!DAT_1438ab6d8)
        return;

    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(pathLock);
    if (queryState == kPending) {
        MovementAvoidBoxManager* manager = DAT_145a6bda8;
        if (manager && !manager->RemoveOperation(agentId)) {
            MovementAvoidBoxResultSignal::Result result;
            resultSignal.TakeResult(result);
        }
    }
    queryState = kIdle;
    currentDoor.reset();
    alternatePath.reset();
}
}   // namespace f4m_14254b6d0

// @f4 0x14254c120
// MovementPathManagerAgentAvoidBox::DoMinimalDoorUpdate   movementpathmanageragentavoidbox.cpp:508
#pragma push_macro("CurrentlyMoving")
#pragma push_macro("FindClosestPointOnPathXY")
#pragma push_macro("GetClosedDoorClosestToPoint")
#pragma push_macro("ValidateDoorBetweenPoints")
namespace f4m_14254c130 {
extern const __m128 DirectX_g_XMInfinity;
extern float DAT_1438ab720;

static inline __m128 Dot3(__m128 a, __m128 b)
{
    __m128 product = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(product, product, 0x99);
    product = _mm_add_ss(product, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    product = _mm_add_ss(product, yz);
    return _mm_shuffle_ps(product, product, 0);
}

static inline __m128 Normalize(__m128 v) {
        __m128 dot = _mm_mul_ps(v, v);
        __m128 yz = _mm_shuffle_ps(dot, dot, 0x99);
        dot = _mm_add_ss(dot, yz);
        yz = _mm_shuffle_ps(yz, yz, 0x55);
        dot = _mm_add_ss(dot, yz);
        dot = _mm_shuffle_ps(dot, dot, 0);
        __m128 length = _mm_sqrt_ps(dot);
        __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
        __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
        return _mm_and_ps(_mm_and_ps(_mm_div_ps(v, length), nonzero), finite);
}

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }
    __m128 Load() const { return _mm_load_ps(&x); }
    void Unitize() { _mm_store_ps(&x, Normalize(Load())); }
    
    NiPoint3A operator-(const NiPoint3A& other) const { NiPoint3A delta; _mm_store_ps(&delta.x, _mm_sub_ps(Load(), other.Load())); return delta; }
    float Dot(const NiPoint3A& other) const { return _mm_cvtss_f32(Dot3(Load(), other.Load())); }
    float w;
};
class BSPathingCell {
public:
    virtual ~BSPathingCell();
    virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20();
    virtual void Slot28(); virtual void Slot30(); virtual void Slot38(); virtual void Slot40();
    virtual bool HasDoors() const;
    long uiRefCount;
};
class BSNavmesh { public: virtual ~BSNavmesh(); long uiRefCount; };
class BSPathingDoor { public: virtual ~BSPathingDoor(); long uiRefCount; };
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) {
        if (ptr) _InterlockedIncrement(&ptr->uiRefCount);
    }
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && !_InterlockedDecrement(&old->uiRefCount)) delete old;
    }
};

class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();
    const BSTSmartPointer<BSPathingCell>& GetCell() const;
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>&) const;
    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};
class IMovementState {
public:
    virtual void Slot00(); virtual void Slot08();
    virtual void GetLocation(BSPathingLocation&) const;
    void GetDirectionVector(NiPoint3&, bool) const;
};
class BSPathingSolution {
public:
    bool IsValid() const;
    bool FindPointOnPath(float, float, bool, float&, NiPoint3A&, float) const;
};
class IMovementQueryPathFollowing;
class MovementPathManagerAgentAvoidBox {
    char movementBase[16];
    IMovementState* pMovementState;
    char agentData[144];
    BSPathingSolution* spPathingSolution;
    bool ProcessDoorOnPath(BSTSmartPointer<BSPathingDoor>&, const IMovementQueryPathFollowing*);
    bool DoMinimalDoorUpdate();
};
#define CurrentlyMoving IMovementState_RequestedMoving
#define FindClosestPointOnPathXY BSPathingSolution_FindClosestPointOnPath
#define GetClosedDoorClosestToPoint BSNavmesh_GetClosedDoorClosestToPoint
#define ValidateDoorBetweenPoints IsClosedDoorOnPath_ValidateDoorBetweenPoints
extern bool CurrentlyMoving(const IMovementState*);
extern void FindClosestPointOnPathXY(BSPathingSolution*, const NiPoint3&, float, float&, NiPoint3&);
extern bool GetClosedDoorClosestToPoint(BSNavmesh*, const NiPoint3A&, float, BSTSmartPointer<BSPathingDoor>&, NiPoint3&);
extern bool ValidateDoorBetweenPoints(const BSTSmartPointer<BSPathingDoor>&, const NiPoint3A&, const NiPoint3A&);

// src: PC_PDB_2019 0x14254c130
bool MovementPathManagerAgentAvoidBox::DoMinimalDoorUpdate()
{
    bool result = false;
    BSPathingLocation currentLocation;
    pMovementState->GetLocation(currentLocation);
    BSTSmartPointer<BSPathingCell> spCell = currentLocation.GetCell();
    BSTSmartPointer<BSNavmesh> spnavmesh;
    if (spCell.ptr && spCell.ptr->HasDoors() && currentLocation.GetNavMesh(spnavmesh) && CurrentlyMoving(pMovementState)) {
        NiPoint3A currentPoint(currentLocation.Location);
        if (spPathingSolution && spPathingSolution->IsValid()) {
            float distance = DAT_1438ab720;
            NiPoint3A forwardPoint, forwardDirection;
            pMovementState->GetDirectionVector(forwardDirection, true);
            forwardDirection.Unitize();
            float retParam;
            FindClosestPointOnPathXY(spPathingSolution, currentPoint, 0.0f, retParam, forwardPoint);
            spPathingSolution->FindPointOnPath(retParam, distance, true, retParam, forwardPoint, 1.0f);
            if ((currentPoint - forwardPoint).Dot(forwardDirection) > 0.0f) {
                NiPoint3A doorLoc;
                BSTSmartPointer<BSPathingDoor> spdoor;
                if (GetClosedDoorClosestToPoint(spnavmesh.ptr, currentPoint, distance, spdoor, doorLoc) &&
                    ValidateDoorBetweenPoints(spdoor, currentLocation.Location, forwardPoint) &&
                    ProcessDoorOnPath(spdoor, 0))
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_14254c130
#pragma pop_macro("CurrentlyMoving")
#pragma pop_macro("FindClosestPointOnPathXY")
#pragma pop_macro("GetClosedDoorClosestToPoint")
#pragma pop_macro("ValidateDoorBetweenPoints")

// @f4 0x14254ccd0
// `anonymous namespace'::SkipJumpNode::operator()   movementpathmanageragentavoidbox.cpp:263
namespace f4m_14254cce0 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation&);
    unsigned char storage[0x30];
};

class MovementMessage {
public:
    virtual ~MovementMessage();
    virtual void Unknown08();
    virtual unsigned int GetMessageType() const;
    long refCount;
};

class MovementMessageJump {
public:
    static unsigned int GetClassType();
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* action = ptr;
        if (action && !_InterlockedDecrement(&action->refCount))
            delete action;
    }
    T* ptr;
};

class BSPathingNode {
public:
    bool GetActionAtNode(BSTSmartPointer<MovementMessage>&) const;
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage> spActionAtNode;
    NiPoint3 Tangent;
};

namespace {
class SkipJumpNode {
public:
    virtual ~SkipJumpNode();
    virtual BSContainer::ForEachResult operator()(const BSPathingNode&, float, float);
    float threshold;
    BSPathingLocation& location;
    NiPoint3& tangent;
    bool skipJump;
};

// src: PC_PDB_2019 0x14254cce0
BSContainer::ForEachResult SkipJumpNode::operator()(const BSPathingNode& arNode, float, float afDistance)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (skipJump) {
        if (afDistance > threshold) {
            location = arNode.Location;
            tangent = arNode.Tangent;
            result = BSContainer::kStop;
        } else {
            skipJump = false;
        }
    } else if (afDistance > threshold) {
        result = BSContainer::kStop;
    } else {
        BSTSmartPointer<MovementMessage> spactionAtNode;
        skipJump = arNode.GetActionAtNode(spactionAtNode) &&
                   spactionAtNode.ptr->GetMessageType() == MovementMessageJump::GetClassType();
    }
    return result;
}
}
}   // namespace f4m_14254cce0

// @f4 0x142b3eb70
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementPathManagerAgentAvoidBox''   movementpathmanageragentavoidbox.cpp:62
namespace f4m_142b3eb80 {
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
extern uint32_t DAT_146594ea8;
extern BSFixedString typeString;
extern void* DAT_146594e98;
extern const void* DAT_143034f58;
extern const void* DAT_143034f98;
void QClassAgentType_2_destroy_typeString();
void destroy_autoRegisterMovementPathManagerAgentAvoidBox();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementPathManagerAgentAvoidBox>.
// src: PC_PDB_2019 0x142b3eb80
int InitMovementPathManagerAgentAvoidBoxCreator_142b3eb80() {
    {
        if ((DAT_146594ea8 & 1) == 0) {
            DAT_146594ea8 |= 1;
            new (&typeString) BSFixedString("Avoid Box");
            atexit(QClassAgentType_2_destroy_typeString);
        }
        DAT_146594e98 = const_cast<void*>(static_cast<const void*>(&DAT_143034f58));
        void* creator = &DAT_146594e98;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry(&mgr.table, typeString, creator);
        DAT_146594e98 = const_cast<void*>(static_cast<const void*>(&DAT_143034f98));
        MovementAgent::RegisterSaveType(16, typeString);
    }
    return atexit(destroy_autoRegisterMovementPathManagerAgentAvoidBox);
}
}   // namespace f4m_142b3eb80
