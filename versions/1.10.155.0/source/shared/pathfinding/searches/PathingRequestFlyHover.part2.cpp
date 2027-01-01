#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <float.h>

// @f4 0x140793c90
// PathingRequestFlyHover::PathingRequestFlyHover   pathingrequestflyhover.cpp:25
namespace f4m_140793ca0 {
class NiPoint3 {
public:
    float x,y,z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
struct NiPoint2 { float x,y; };
template<class T> struct RequestPointer { T* pObject; };
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> class RequestArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    RequestArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
struct BSPathingStart { BSPathingLocation Location; float Tangent; };
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
class BSPathingAvoidNodeArray;
struct BSPathingSearchAreaRestrictions { NiPoint3 Center; float fRadius; };
struct BSPathingRestrictions { RequestPointer<BSPathingAvoidNodeArray> spAvoidNodeArray; BSPathingSearchAreaRestrictions AreaRestrictions; };
struct BSPathingSearchParameters { float fPreferredCostFactor, fTangentSmoothingFactor; unsigned short uiRetryCount, uiFlags; };
class BSPathingLockData;
struct BSPathingActorAttributes { float fRadius, fHeight, fFloatHeight; RequestPointer<BSPathingLockData> spLockData; unsigned int uiData; unsigned char ucTraversalFlags; };
struct RequestSmallArrayAllocator {
    union { void* pHeap; unsigned int inlineActor; } data;
    unsigned int capacity;
};
struct RequestSmallArray { RequestSmallArrayAllocator allocator; BSTArrayBase base; };
struct MovementActorAvoidanceParameters { RequestSmallArray Actors; unsigned int uiFlags; };
struct MeanderSettingsData { enum MeanderType { NONE=0 } eType; NiPoint2 AmplitudeRange, WavelengthRange; };
class IMovementParameters;
struct BSIntrusiveRefCounted { unsigned int m_refCount; };
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    RequestPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    RequestArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle, bRequiresPathStartIdle, bDisablePathEndIdle;
};
class PathingRequest : public BSPathingRequest {};
class TESIdleForm;
class PathingRequestFly : public PathingRequest {
public:
    unsigned int hRef;
    const TESIdleForm* pIdle;
    float fIdleTargetSpeed, fHeightOffsetMin, fHeightOffsetMax;
    bool bUseHeightOffset;
    PathingRequestFly();
};
extern NiPoint3 NiPoint3_ZERO;
class PathingRequestFlyHover : public PathingRequestFly {
public:
    NiPoint3 HoverLocation;
    RequestArray<BSPathingGoal> ProspectiveGoalsA;
    PathingRequestFlyHover();
    virtual ~PathingRequestFlyHover();
};
static_assert(sizeof(PathingRequestFly) == 352, "PathingRequestFly layout");
// src: PC_PDB_2019 0x140793ca0
PathingRequestFlyHover::PathingRequestFlyHover() : HoverLocation(NiPoint3_ZERO) {}
}   // namespace f4m_140793ca0

// @f4 0x140794930
// BSTArray<BSPathingGoal,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140794940 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140794940Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class BSNavmeshInfo;
class BSPathingCell;

// A point.  src: PC_PDB_2019 (layout)
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A place on the navmeshes.  src: PC_PDB_2019 BSPathingLocation (layout), f4decomp_symbols.json (copy constructor)
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// Where a path search should end.  src: PC_PDB_2019 BSPathingGoal (layout)
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// A BSTArray<BSPathingGoal, BSTArrayHeapAllocator>.
class Unknown140794940Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::Add  src: PC_PDB_2019 0x140794940
    uint32_t BSTArray_Add(const BSPathingGoal& aValue);
};

// Appends a copy of aValue; returns its index, or -1 when the array cannot grow.
uint32_t Unknown140794940Array::BSTArray_Add(const BSPathingGoal& aValue)
{
    Unknown140794940Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSPathingGoal));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<BSPathingGoal*>(data) + index) BSPathingGoal(aValue);
    }
    return index;
}

}   // namespace f4m_140794940

// @f4 0x140794ab0
// BSTArray<BSPathingGoal,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140794ac0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;

class BSPathingLocation;
extern void BSPathingLocation_ctor(BSPathingLocation*);
class BSPathingLocation {
    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
public:
    unsigned char uiClientData;
};
class BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
public:
    BSPathingGoal() : TargetPoint(NiPoint3_ZERO), fTargetAngleTolerance(FLT_MAX) {
        BSPathingLocation_ctor(&Location);
        fZDelta = FLT_MAX;
        fGoalRadius = FLT_MAX;
        fNormalizedSpeedAtGoal = 0.0f;
        Location.uiClientData = 0;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned, unsigned);
};
template<>
// src: PC_PDB_2019 0x140794ac0
void BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    BSPathingGoal* next = static_cast<BSPathingGoal*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSPathingGoal;
}
}   // namespace f4m_140794ac0
