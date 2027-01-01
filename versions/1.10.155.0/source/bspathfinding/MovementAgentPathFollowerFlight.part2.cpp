#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <limits.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"

// @f4 0x14253fb80
// MovementAgentPathFollowerFlight::MovementAgentPathFollowerFlight   movementagentpathfollowerflight.cpp:79
namespace f4m_14253fb90 {
class MovementAgent {
public:
    MovementAgent();
    virtual ~MovementAgent();

private:
    unsigned int agentFlags;
    const void* movementState;
};

class IMovementSetState { public: virtual ~IMovementSetState(); };
class IMovementQueryState { public: virtual ~IMovementQueryState(); };
class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };
class IMovementHandlerAgent { public: virtual ~IMovementHandlerAgent(); };
class IMovementQueryPathFollowing { public: virtual ~IMovementQueryPathFollowing(); };
class IMovementQueryFlight { public: virtual ~IMovementQueryFlight(); };

class BSPathingRequest;
class BSPathingSolution;
class IMovementControllerRegisterInterface;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}

private:
    T* pointer;
};

class BSBezierCurve {
public:
    BSBezierCurve();

private:
    struct CurveArray : BSTArrayHeapAllocator, BSTArrayBase {};
    CurveArray controlPoints;
    CurveArray arcLengths;
};

class BSReadWriteLock {
public:
    BSReadWriteLock();

private:
    unsigned int owningThread;
    volatile unsigned int lockCount;
};

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    float x, y, z;
};

extern "C" const NiPoint3 NiPoint3_INFINITY_POINT3;

struct BSPathingFaceTarget {
    unsigned int mode;
    NiPoint3 target;
    float angle;
    float angleTolerance;
    float distanceTolerance;

    BSPathingFaceTarget()
        : mode(0), target(NiPoint3_INFINITY_POINT3), angle(0.0f), angleTolerance(FLT_MAX), distanceTolerance(FLT_MAX)
    {}
};

class MovementAgentPathFollowerFlight : public MovementAgent,
                                       public IMovementSetState,
                                       public IMovementQueryState,
                                       public IMovementPlannerAgent,
                                       public IMovementPathManagerAgent,
                                       public IMovementHandlerAgent,
                                       public IMovementQueryPathFollowing,
                                       public IMovementQueryFlight {
public:
    MovementAgentPathFollowerFlight();
    ~MovementAgentPathFollowerFlight();

private:
    struct StateData {
        unsigned long long flags;
        StateData() : flags(0) {}
    } State;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    float fApproximateSolutionDistance, fSolutionDistanceTraveled;
    unsigned int uiCurPathNodeIndex, uiLastPathNodeIndex;
    BSBezierCurve Curve;
    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
    BSPathingFaceTarget CurrentFaceTarget;
};

// src: PC_PDB_2019 0x14253fb90
MovementAgentPathFollowerFlight::MovementAgentPathFollowerFlight()
    : State(), fApproximateSolutionDistance(0.0f),
      fSolutionDistanceTraveled(0.0f), uiCurPathNodeIndex(0), uiLastPathNodeIndex(0),
      MyID(0), pRegisterInterface(nullptr), Lock(BSReadWriteLock())
{}
}   // namespace f4m_14253fb90

// @f4 0x142540440
// MovementAgentPathFollowerFlight::ClearPath   movementagentpathfollowerflight.cpp:343
namespace f4m_142540450 {
// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 0x141b109b0
    void LockForWrite();
    // src: PC_PDB_2019 0x141b10c00
    void UnlockWrite();

    uint32_t unk00;
    uint32_t unk04;
};

// src: modding community
template <class T>
struct BSWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

// Reference-counted object with a virtual destructor; the count sits after the vtable.
class UnkRefCounted28 {
public:
    virtual ~UnkRefCounted28();

    uint32_t refCount;
};

// Reference-counted container kept on the engine heap; the count is its first field.
class Container14249c4f0 {
public:
    ~Container14249c4f0();

    static void operator delete(void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }

    uint32_t refCount;
};

// Counted reference; the object is deleted when its count drops to zero.
template <class T>
class UnkSmartPointer {
public:
    UnkSmartPointer& operator=(T* rhs)
    {
        T* old = object;
        if (old != rhs) {
            object = rhs;
            if (old) {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&old->refCount)) == 0)
                    delete old;
            }
        }
        return *this;
    }

    T* object;
};

struct ArrayPair_141cf7b10 {
    void Clear();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class Unk142540450 {
public:
    void MovementAgentPathFollowerFlight_ClearPath();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    UnkSmartPointer<UnkRefCounted28> unk28;
    UnkSmartPointer<Container14249c4f0> unk30;
    uint64_t unk38;
    uint64_t unk40;
    ArrayPair_141cf7b10 unk48;
    BSReadWriteLock lock;
};

// Under the write lock, releases both held objects and empties the containers.
void Unk142540450::MovementAgentPathFollowerFlight_ClearPath()
{
    BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> guard(lock);
    unk28 = 0;
    unk30 = 0;
    unk20 = 0;
    unk48.Clear();
    unk38 = 0;
    unk24 = 0;
}
}   // namespace f4m_142540450

// @f4 0x1425409f0
// MovementAgentPathFollowerFlight::CalculateAnticipatedLocation   movementagentpathfollowerflight.cpp:433
namespace f4m_142540a00 {
struct BSReadWriteLock_142540a00
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

class Owner_142540a00
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual float GetScale();   // 0x38
};

struct BSAutoWriteLock_142540a00
{
    explicit BSAutoWriteLock_142540a00(BSReadWriteLock_142540a00* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock_142540a00() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_142540a00* lock;
};

struct Path_142540a00
{
    char pad00[0xa0];
    uint32_t count;             // 0xa0
};

bool BSPathingSolution_ComputeApproxLocationForDistance(Path_142540a00* path, float a, float b, float* out, void* extra) throw();

struct Segment_142540a00
{
    float BSBezierCurve_QApproximateLength() throw();
    void BSBezierCurve_GetPositionAtDistance(float v, void* extra) throw();
    char pad[8];
};

struct Agent_142540a00
{
    char pad00[0x10];
    uint32_t state;                     // 0x10
    float base;                         // 0x14
    char pad18[0x20 - 0x18];
    Path_142540a00* path;               // 0x20
    char pad28[0x30 - 0x28];
    uint32_t numPoints;                 // 0x30
    char pad34[0x38 - 0x34];
    Segment_142540a00 segment;          // 0x38
    char pad40[0x78 - 0x40];
    BSReadWriteLock_142540a00 lock;     // 0x78

    bool MovementAgentPathFollowerFlight_CalculateAnticipatedLocation(float step, void* extra);
};

bool Agent_142540a00::MovementAgentPathFollowerFlight_CalculateAnticipatedLocation(float step, void* extra)
{
    BSAutoWriteLock_142540a00 guard(&lock);
    bool result = false;
    if (state == 1 && path && path->count > 0)
    {
        Owner_142540a00* owner = *(Owner_142540a00**)((char*)this - 0x30);
        float desired = owner->GetScale() * step + base;
        float limit = segment.BSBezierCurve_QApproximateLength();
        if (!(desired >= limit))
        {
            segment.BSBezierCurve_GetPositionAtDistance(desired, extra);
        }
        else
        {
            float out = 0.0f;
            BSPathingSolution_ComputeApproxLocationForDistance(path, (float)(numPoints - 1), desired - limit, &out, extra);
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_142540a00

// @f4 0x142540af0
// MovementAgentPathFollowerFlight::CalculateAnticipatedLocationAndDirection   movementagentpathfollowerflight.cpp:472
namespace f4m_142540b00 {
class BSPathingLocation;
class BSPathingNode;
class BSPathingRequest;
class IMovementControllerRegisterInterface;
class NiPoint3;

class IMovementState {
public:
    float GetCurrentSpeed() const { return DoGetCurrentSpeed(); }

    virtual ~IMovementState();
    virtual uint32_t DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation& location) const = 0;
    virtual void DoGetLocation(NiPoint3& location) const = 0;
    virtual void DoGetEulerAngles(NiPoint3& angles) const = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual float DoGetAnimationSpeed() const = 0;
    virtual float DoGetCurrentSpeed() const = 0;
};

class MovementAgent {
public:
    virtual ~MovementAgent();

protected:
    uint32_t refCount;
    const IMovementState* movementState;
};

class IMovementSetState { public: virtual ~IMovementSetState(); };
class IMovementQueryState { public: virtual ~IMovementQueryState(); };
class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };
class IMovementHandlerAgent { public: virtual ~IMovementHandlerAgent(); };
class IMovementQueryFlight { public: virtual ~IMovementQueryFlight(); };

class IMovementQueryPathFollowing {
public:
    virtual ~IMovementQueryPathFollowing();
    virtual bool CalculateAnticipatedLocationAndDirection(float seconds, NiPoint3& location,
                                                          NiPoint3& direction) const = 0;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount> class BSTSmartPointer {
public:
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSPathingSolution {
public:
    bool HasPath() const { return nodes.size > 0; }
    void ComputeApproxLocationForDistance(float start, float distance, float& parameter, NiPoint3& location) const;
    bool FindTangentOnPath(float parameter, NiPoint3& tangent) const;

private:
    unsigned char pathState[0x90];
    BSTArray<BSPathingNode> nodes;
};

class BSBezierCurve {
public:
    float QApproximateLength() const;
    void GetPositionAtDistance(float distance, NiPoint3& position) const;
    void GetTangentAtDistance(float distance, NiPoint3& tangent) const;

private:
    BSTArray<NiPoint3> controlPoints;
    BSTArray<float> arcLengths;
};

class MovementAgentPathFollowerFlight : public MovementAgent,
                                       public IMovementSetState,
                                       public IMovementQueryState,
                                       public IMovementPlannerAgent,
                                       public IMovementPathManagerAgent,
                                       public IMovementHandlerAgent,
                                       public IMovementQueryPathFollowing,
                                       public IMovementQueryFlight {
public:
    virtual bool CalculateAnticipatedLocationAndDirection(float seconds, NiPoint3& location,
                                                          NiPoint3& direction) const;

private:
    enum State { kFollowingPath = 1 };
    State state;
    float curveDistance;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> request;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> path;
    float approximateSolutionDistance;
    float solutionDistanceTraveled;
    uint32_t currentPathNodeIndex;
    uint32_t lastPathNodeIndex;
    BSBezierCurve curve;
    uint32_t id;
    IMovementControllerRegisterInterface* registerInterface;
    mutable BSReadWriteLock lock;
};

// src: PC_PDB_2019 0x142540b00
bool MovementAgentPathFollowerFlight::CalculateAnticipatedLocationAndDirection(float seconds, NiPoint3& location,
                                                                                NiPoint3& direction) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(lock);
    bool found = false;
    if (state == kFollowingPath && path && path->HasPath()) {
        const float distance = movementState->GetCurrentSpeed() * seconds + curveDistance;
        const float length = curve.QApproximateLength();
        if (!(distance >= length)) {
            curve.GetPositionAtDistance(distance, location);
            curve.GetTangentAtDistance(distance, direction);
            found = true;
        } else {
            float parameter = 0.0f;
            path->ComputeApproxLocationForDistance(static_cast<float>(currentPathNodeIndex - 1), distance - length,
                                                   parameter, location);
            found = path->FindTangentOnPath(parameter, direction);
        }
    }
    return found;
}
}   // namespace f4m_142540b00

// @f4 0x142541fe0
// `anonymous namespace'::ReadBezierCurve   movementagentpathfollowerflight.cpp:1241
namespace f4m_142541ff0 {
// The out-of-line constructor and destructor of the array base (see BSTArray.h).
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
// BSTArrayBase::InitialReserve
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// The scrap-heap block of a BSTArray.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(uint32_t initialCapacity, uint32_t initialSize)
    {
        BSTArrayBase_ctor(this);
        size = 0;
        uint32_t reserveCount = initialSize > initialCapacity ? initialSize : initialCapacity;
        if (InitialReserve(reserveCount)) {
            if (initialSize) {
                size = initialSize;
            }
        }
    }

    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    bool InitialReserve(uint32_t count)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase_InitialReserve(this, functor, count, sizeof(T));
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// A source of saved values read one at a time.
class Unknown142541ff0Reader {
public:
    virtual void Unk00();
    virtual void ReadValue(uint32_t* value);
    virtual void Unk10();
    virtual void Unk18();
    virtual void ReadCount(uint32_t* count);
};

// One saved record of three values.
struct Unknown142541ff0Record {
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

class Unknown142541ff0Target;

void BSBezierCurve_GenerateCurve(Unknown142541ff0Target* target, BSTArray<Unknown142541ff0Record, BSScrapArrayAllocator>& records, uint32_t value);

// Reads a counted list of three-value records and a trailing value, then hands them to the target.
void ReadBezierCurve_f(Unknown142541ff0Reader* reader, Unknown142541ff0Target* target)
{
    uint32_t count = 0;
    reader->ReadCount(&count);
    BSTArray<Unknown142541ff0Record, BSScrapArrayAllocator> records(count, count);
    for (uint32_t i = 0; i < count; ++i) {
        Unknown142541ff0Record& record = records[i];
        reader->ReadValue(&record.first);
        reader->ReadValue(&record.second);
        reader->ReadValue(&record.third);
    }
    uint32_t value = 0;
    reader->ReadCount(&value);
    if (count > 0) {
        BSBezierCurve_GenerateCurve(target, records, value);
    }
}
}   // namespace f4m_142541ff0

// @f4 0x142b3d1a0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementAgentPathFollowerFlight''   movementagentpathfollowerflight.cpp:50
namespace f4m_142b3d1b0 {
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
extern uint32_t DAT_146594cf0;
extern BSFixedString typeString;
extern void* DAT_146594cd8;
extern const void* DAT_143033f30;
extern const void* DAT_143033f70;
void QClassAgentType_2_destroy_typeString();
void destroy_autoRegisterMovementAgentPathFollowerFlight();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementAgentPathFollowerFlight>.
// src: PC_PDB_2019 0x142b3d1b0
int InitMovementAgentPathFollowerFlightCreator_142b3d1b0() {
    {
        if ((DAT_146594cf0 & 1) == 0) {
            DAT_146594cf0 |= 1;
            new (&typeString) BSFixedString("Path Follower Flight");
            atexit(QClassAgentType_2_destroy_typeString);
        }
        DAT_146594cd8 = const_cast<void*>(static_cast<const void*>(&DAT_143033f30));
        void* creator = &DAT_146594cd8;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry(&mgr.table, typeString, creator);
        DAT_146594cd8 = const_cast<void*>(static_cast<const void*>(&DAT_143033f70));
        MovementAgent::RegisterSaveType(12, typeString);
    }
    return atexit(destroy_autoRegisterMovementAgentPathFollowerFlight);
}
}   // namespace f4m_142b3d1b0

// @f4 0x142c03450
// `dynamic atexit destructor for 'fFlightBankScaleC''
namespace f4m_142c03460 {
// src: PC_PDB_2019 0x142b3d2d0: fFlightBankScaleC. One definition, two functions: its dynamic initializer 0x142b3d2d0 and its atexit
// destructor 0x142c03460.
SettingT<INISettingCollection> fFlightBankScaleC("fFlightBankScale:Pathfinding", 1.0f);
}   // namespace f4m_142c03460

// @f4 0x142c03490
// `dynamic atexit destructor for 'fFlightDistToStopGoalForEaseInC''
namespace f4m_142c034a0 {
// src: PC_PDB_2019 0x142b3d340: fFlightDistToStopGoalForEaseInC. One definition, two functions: its dynamic initializer 0x142b3d340 and its atexit
// destructor 0x142c034a0.
SettingT<INISettingCollection> fFlightDistToStopGoalForEaseInC("fFlightDistToStopGoalForEaseIn:Pathfinding", 400.0f);
}   // namespace f4m_142c034a0

// @f4 0x142c034d0
// `dynamic atexit destructor for 'fFlightPathFaceTargetDistScaleC''
namespace f4m_142c034e0 {
// src: PC_PDB_2019 0x142b3d3b0: fFlightPathFaceTargetDistScaleC. One definition, two functions: its dynamic initializer 0x142b3d3b0 and its atexit
// destructor 0x142c034e0.
SettingT<INISettingCollection> fFlightPathFaceTargetDistScaleC("fFlightPathFaceTargetDistScale:Pathfinding", 1.5f);
}   // namespace f4m_142c034e0

// @f4 0x142c03510
// `dynamic atexit destructor for 'fFlightSpeedGainC''
namespace f4m_142c03520 {
// src: PC_PDB_2019 0x142b3d420: fFlightSpeedGainC. One definition, two functions: its dynamic initializer 0x142b3d420 and its atexit
// destructor 0x142c03520.
SettingT<INISettingCollection> fFlightSpeedGainC("fFlightSpeedGain:Pathfinding", 0.03f);
}   // namespace f4m_142c03520

// @f4 0x142c03550
// `dynamic atexit destructor for 'fFlightStopGoalEaseInGainC''
namespace f4m_142c03560 {
// src: PC_PDB_2019 0x142b3d490: fFlightStopGoalEaseInGainC. One definition, two functions: its dynamic initializer 0x142b3d490 and its atexit
// destructor 0x142c03560.
SettingT<INISettingCollection> fFlightStopGoalEaseInGainC("fFlightStopGoalEaseInGain:Pathfinding", 0.1f);
}   // namespace f4m_142c03560

// @f4 0x142c03590
// `dynamic atexit destructor for 'fFlightStopGoalEaseInScaleC''
namespace f4m_142c035a0 {
// src: PC_PDB_2019 0x142b3d500: fFlightStopGoalEaseInScaleC. One definition, two functions: its dynamic initializer 0x142b3d500 and its atexit
// destructor 0x142c035a0.
SettingT<INISettingCollection> fFlightStopGoalEaseInScaleC("fFlightStopGoalEaseInScale:Pathfinding", 0.1f);
}   // namespace f4m_142c035a0

// @f4 0x142c035d0
// `dynamic atexit destructor for 'fFlightTweenGainC''
namespace f4m_142c035e0 {
// src: PC_PDB_2019 0x142b3d570: fFlightTweenGainC. One definition, two functions: its dynamic initializer 0x142b3d570 and its atexit
// destructor 0x142c035e0.
SettingT<INISettingCollection> fFlightTweenGainC("fFlightTweenGain:Pathfinding", 0.1f);
}   // namespace f4m_142c035e0
