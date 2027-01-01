#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSPathingLocation.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x142503a70
// IMovementSelectIdle::~IMovementSelectIdle   movementagentpathfollowerstandard.cpp:249
namespace f4m_142503a80 {
struct DispatchObject142503a80 { const void* dispatch; };
extern const char DAT_142d47678[];
void IMovementInterface_dtor(DispatchObject142503a80* self);

void IMovementSelectIdle_dtor(DispatchObject142503a80* self)
{
    self->dispatch = DAT_142d47678;
    IMovementInterface_dtor(self);
}
}   // namespace f4m_142503a80

// @f4 0x142503a90
// IPathFollowerAction::~IPathFollowerAction   movementagentpathfollowerstandard.cpp:262
namespace f4m_142503aa0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430305e8[];
}

void IPathFollowerAction_dtor(void* self)
{
    *(void**)self = DAT_1430305e8;
}
}   // namespace f4m_142503aa0

// @f4 0x142503ab0
// IPathFollowerAction::Init   movementagentpathfollowerstandard.cpp:271
namespace f4m_142503ac0 {
class IPathFollowerAction;

bool IPathFollowerAction_Init(const IPathFollowerAction*)
{
    return false;
}
}   // namespace f4m_142503ac0

// @f4 0x142503ac0
// IMovementQueryPathFollowing::~IMovementQueryPathFollowing   movementagentpathfollowerstandard.cpp:93
namespace f4m_142503ad0 {
struct DispatchObject142503ad0 { const void* dispatch; };
extern const char DAT_143030658[];
void IMovementInterface_dtor(DispatchObject142503ad0* self);

void IMovementQueryPathFollowing_dtor(DispatchObject142503ad0* self)
{
    self->dispatch = DAT_143030658;
    IMovementInterface_dtor(self);
}
}   // namespace f4m_142503ad0

// @f4 0x142503ae0
// IMovementQueryPathFollowing::HasCurrentGoalAngle   movementagentpathfollowerstandard.cpp:143
namespace f4m_142503af0 {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_HasCurrentGoalAngle(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503af0

// @f4 0x142503af0
// IMovementQueryPathFollowing::CalculateAnticipatedLocation   movementagentpathfollowerstandard.cpp:98
namespace f4m_142503b00 {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_CalculateAnticipatedLocation(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b00

// @f4 0x142503b00
// IMovementQueryPathFollowing::CalculateAnticipatedLocationAndDirection   movementagentpathfollowerstandard.cpp:104
namespace f4m_142503b10 {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_CalculateAnticipatedLocationAndDirection(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b10

// @f4 0x142503b10
// IMovementQueryPathFollowing::CalculateMaximumSpeedToFollowPath   movementagentpathfollowerstandard.cpp:117
namespace f4m_142503b20 {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_CalculateMaximumSpeedToFollowPath(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b20

// @f4 0x142503b20
// IMovementQueryPathFollowing::FindPointOnPath   movementagentpathfollowerstandard.cpp:124
namespace f4m_142503b30 {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_FindPointOnPath(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b30

// @f4 0x142503b30
// IMovementQueryPathFollowing::FindPointOnPath   movementagentpathfollowerstandard.cpp:131
namespace f4m_142503b40 {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_FindPointOnPath_2(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b40

// @f4 0x142503b40
// IMovementQueryPathFollowing::FindClosestPointOnPath   movementagentpathfollowerstandard.cpp:137
namespace f4m_142503b50 {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_FindClosestPointOnPath(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b50

// @f4 0x142503b50
// IMovementQueryPathFollowing::GetDistanceToParameter   movementagentpathfollowerstandard.cpp:150
namespace f4m_142503b60 {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_GetDistanceToParameter(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b60

// @f4 0x142503b60
// IMovementQueryPathFollowing::GetDistanceToStoppingPoint   movementagentpathfollowerstandard.cpp:158
namespace f4m_142503b70 {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_GetDistanceToStoppingPoint(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b70

// @f4 0x142503b70
// IMovementQueryPathFollowing::GetStoppingPoint   movementagentpathfollowerstandard.cpp:167
namespace f4m_142503b80 {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_GetStoppingPoint(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b80

// @f4 0x142503b80
// IMovementQueryPathFollowing::GetNextAction   movementagentpathfollowerstandard.cpp:177
namespace f4m_142503b90 {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_GetNextAction(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b90

// @f4 0x142503b90
// IMovementQueryPathFollowing::GetNumNodesRemaining   movementagentpathfollowerstandard.cpp:202
namespace f4m_142503ba0 {
int IMovementQueryPathFollowing_GetNumNodesRemaining()
{
    return -1;
}
}   // namespace f4m_142503ba0

// @f4 0x142503ba0
// IMovementQueryPathFollowing::GetNextNode   movementagentpathfollowerstandard.cpp:209
namespace f4m_142503bb0 {
class IMovementQueryPathFollowing;

int IMovementQueryPathFollowing_GetNextNode(const IMovementQueryPathFollowing*)
{
    return 0;
}
}   // namespace f4m_142503bb0

// @f4 0x142503bb0
// IMovementQueryPathFollowing::GetLastNode   movementagentpathfollowerstandard.cpp:216
namespace f4m_142503bc0 {
class IMovementQueryPathFollowing;

int IMovementQueryPathFollowing_GetLastNode(const IMovementQueryPathFollowing*)
{
    return 0;
}
}   // namespace f4m_142503bc0

// @f4 0x142503bc0
// IMovementQueryPathFollowing::GetLastNodeIndex   movementagentpathfollowerstandard.cpp:223
namespace f4m_142503bd0 {
class IMovementQueryPathFollowing;

int IMovementQueryPathFollowing_GetLastNodeIndex(const IMovementQueryPathFollowing*)
{
    return 0;
}
}   // namespace f4m_142503bd0

// @f4 0x142503bd0
// IMovementQueryPathFollowing::INodeVisitor::~INodeVisitor   movementagentpathfollowerstandard.cpp:238
namespace f4m_142503be0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143030638[];
}

void IMovementQueryPathFollowing_INodeVisitor_dtor(void* self)
{
    *(void**)self = DAT_143030638;
}
}   // namespace f4m_142503be0

// @f4 0x142503bf0
// IMovementQueryPathFollowing::IterateOverNextNodes   movementagentpathfollowerstandard.cpp:186
namespace f4m_142503c00 {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_IterateOverNextNodes(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503c00

// @f4 0x142503c00
// IMovementQueryPathFollowing::GetCurrentPathDirection   movementagentpathfollowerstandard.cpp:195
namespace f4m_142503c10 {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_GetCurrentPathDirection(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503c10

// @f4 0x142503c10
// IMovementQueryPathFollowing::IsPathFollowerTurningInPlace   movementagentpathfollowerstandard.cpp:229
namespace f4m_142503c20 {
class IMovementQueryPathFollowing;

int IMovementQueryPathFollowing_IsPathFollowerTurningInPlace(const IMovementQueryPathFollowing*)
{
    return 0;
}
}   // namespace f4m_142503c20

// @f4 0x142503c20
// CheckParameterReachedFunctor::CheckParameterReachedFunctor   movementagentpathfollowerstandard.cpp:3244
namespace f4m_142503c30 {
struct Object
{
	void** pVtable;
	unsigned int uiValue;
};
extern void* DAT_143030780[];
void ICheckEndReachedFunctor_ctor(Object* apThis);

Object* CheckParameterReachedFunctor_ctor(Object* apThis)
{
	ICheckEndReachedFunctor_ctor(apThis);
	apThis->pVtable = DAT_143030780;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_142503c30

// @f4 0x142503c80
// CheckParameterReachedFunctor::IsEndReached   movementagentpathfollowerstandard.cpp:3263
namespace f4m_142503c90 {
// src: PC_PDB_2019 0x142503c90

extern float DAT_142c4b1b8;
extern float DAT_142c5442c;
extern float DAT_142c48d60;

class __declspec(align(16)) NiPoint3A {
public:
    float x;
    float y;
    float z;
    float w;
};

struct PathFollowerStateUpdateData;
class BSPathingSolution;

struct IMovementState {
    virtual void Vfn00();
    virtual void Vfn01();
    virtual void Vfn02();
    virtual void Vfn03();
    virtual void Vfn04();
    virtual float GetCurrentParameter() const;
    bool CanMoveVertical() const;
};

class BSPathingSolution {
public:
    bool ComputeLocationFromParameter(float afParameter, NiPoint3A& arLocation) const;
};

struct PathFollowerStateUpdateData {
    NiPoint3A CurrentLocation;
    NiPoint3A CurrentEuler;
    void* spRequest;
    BSPathingSolution* spPath;
    IMovementState* rMovementState;
    void* pRegisterInterface;
    NiPoint3A const* rCurrentPointOnPath;
    float fCurrentParameter;
    float fDistanceToGoal;
    float fTimeDelta;
};

struct ICheckEndReachedFunctor {
    virtual bool IsEndReached(PathFollowerStateUpdateData const& arUpdateData) const = 0;
};

struct CheckParameterReachedFunctor : ICheckEndReachedFunctor {
    float fParameter;
    virtual bool IsEndReached(PathFollowerStateUpdateData const& arUpdateData) const;
};

bool CheckParameterReachedFunctor::IsEndReached(PathFollowerStateUpdateData const& arUpdateData) const
{
    bool bReached = !(fParameter > arUpdateData.fCurrentParameter);
    if (!bReached) {
        if (!(arUpdateData.rMovementState->GetCurrentParameter() >= DAT_142c4b1b8)) {
            bool bClose = !((fParameter - DAT_142c5442c) > arUpdateData.fCurrentParameter);
            if (bClose)
                return bClose;

            NiPoint3A parameterLocation;
            _mm_store_ps((float*)&parameterLocation, _mm_load_ps((const float*)arUpdateData.rCurrentPointOnPath));
            arUpdateData.spPath->ComputeLocationFromParameter(fParameter, parameterLocation);

            if (!arUpdateData.rMovementState->CanMoveVertical()) {
                __m128 vD = _mm_sub_ps(_mm_load_ps((const float*)&parameterLocation),
                                       _mm_load_ps((const float*)arUpdateData.rCurrentPointOnPath));
                __m128 vX = _mm_mul_ss(vD, vD);
                vD = _mm_shuffle_ps(vD, vD, 0x55);
                vD = _mm_mul_ss(vD, vD);
                __m128 vSum = _mm_add_ss(vX, vD);
                float fDist = _mm_cvtss_f32(vSum);
                if (fDist >= DAT_142c48d60) return false; return true;
            }

            __m128 vD = _mm_sub_ps(_mm_load_ps((const float*)&parameterLocation),
                                   _mm_load_ps((const float*)arUpdateData.rCurrentPointOnPath));
            __m128 vSqr = _mm_mul_ps(vD, vD);
            __m128 vShuf = _mm_shuffle_ps(vSqr, vSqr, 0x99);
            vSqr = _mm_add_ss(vSqr, vShuf);
            vShuf = _mm_shuffle_ps(vShuf, vShuf, 0x55);
            vSqr = _mm_add_ss(vSqr, vShuf);
            float fDist3 = _mm_cvtss_f32(vSqr);
            if (fDist3 >= DAT_142c48d60) return false; return true;
        }
    }
    return bReached;
}
}   // namespace f4m_142503c90

// @f4 0x142503d90
// CheckParameterReachedFunctor::SaveGame   movementagentpathfollowerstandard.cpp:3304
namespace f4m_142503da0 {
// An object that takes a float through its second virtual slot.
struct FloatSink
{
	virtual void Unk00();
	virtual void SetValue(float a_value);  // 08
};

// An object holding a float at +8.
struct FloatHolder_142503da0
{
	void* m_unk00;  // 00
	float m_value;  // 08

	void CheckParameterReachedFunctor_SaveGame(FloatSink* a_sink) const;
};

// Hands the float to the sink.
void FloatHolder_142503da0::CheckParameterReachedFunctor_SaveGame(FloatSink* a_sink) const
{
	a_sink->SetValue(m_value);
}
}   // namespace f4m_142503da0

// @f4 0x142503db0
// CheckParameterReachedFunctor::LoadGame   movementagentpathfollowerstandard.cpp:3312
namespace f4m_142503dc0 {
struct CheckParameterReachedFunctor;

struct Visitor_142503dc0 {
    virtual void Unused0();
    virtual void Visit(void* value);
};

// src: RTTI (slot 3 of CheckParameterReachedFunctor's vtable); the function's name is not known. Lets the visitor it is
// given visit the functor's member at +0x8.
void CheckParameterReachedFunctor_LoadGame(CheckParameterReachedFunctor* object, Visitor_142503dc0* visitor)
{
    visitor->Visit(reinterpret_cast<char*>(object) + 0x8);
}
}   // namespace f4m_142503dc0

// @f4 0x142503dd0
// CheckGoalReachedFunctor::CheckGoalReachedFunctor   movementagentpathfollowerstandard.cpp:3325
namespace f4m_142503de0 {
struct Object
{
	void** pVtable;
	unsigned int uiValue;
};
extern void* DAT_1430307a8[];
void ICheckEndReachedFunctor_ctor(Object* apThis);

Object* CheckGoalReachedFunctor_ctor(Object* apThis)
{
	ICheckEndReachedFunctor_ctor(apThis);
	apThis->pVtable = DAT_1430307a8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_142503de0

// @f4 0x142503fe0
// CheckGoalReachedFunctor::SaveGame   movementagentpathfollowerstandard.cpp:3360
namespace f4m_142503ff0 {
// An object that takes a float through its second virtual slot.
struct FloatSink
{
	virtual void Unk00();
	virtual void SetValue(float a_value);  // 08
};

// An object holding a float at +8.
struct FloatHolder_142503ff0
{
	void* m_unk00;  // 00
	float m_value;  // 08

	void CheckGoalReachedFunctor_SaveGame(FloatSink* a_sink) const;
};

// Hands the float to the sink.
void FloatHolder_142503ff0::CheckGoalReachedFunctor_SaveGame(FloatSink* a_sink) const
{
	a_sink->SetValue(m_value);
}
}   // namespace f4m_142503ff0

// @f4 0x142504000
// CheckGoalReachedFunctor::LoadGame   movementagentpathfollowerstandard.cpp:3368
namespace f4m_142504010 {
struct CheckGoalReachedFunctor;

struct Visitor_142504010 {
    virtual void Unused0();
    virtual void Visit(void* value);
};

// src: RTTI (slot 3 of CheckGoalReachedFunctor's vtable); the function's name is not known. Lets the visitor it is
// given visit the functor's member at +0x8.
void CheckGoalReachedFunctor_LoadGame(CheckGoalReachedFunctor* object, Visitor_142504010* visitor)
{
    visitor->Visit(reinterpret_cast<char*>(object) + 0x8);
}
}   // namespace f4m_142504010

// @f4 0x142504020
// CheckStoppedMovingFunctor::CheckStoppedMovingFunctor   movementagentpathfollowerstandard.cpp:3380
namespace f4m_142504030 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void ICheckEndReachedFunctor_ctor(ConstructedObject* object);

extern const char DAT_1430307d0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CheckStoppedMovingFunctor_ctor(ConstructedObject* object)
{
    ICheckEndReachedFunctor_ctor(object);
    object->vtable = &DAT_1430307d0;
    return object;
}
}   // namespace f4m_142504030

// @f4 0x142504070
// CheckStoppedMovingFunctor::IsEndReached   movementagentpathfollowerstandard.cpp:3392
namespace f4m_142504080 {
struct CheckStoppedMovingFunctor;

extern const float DAT_142c4b1b8;  // a float threshold

struct Mover_142504080 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual float GetSpeed();
};

// src: RTTI (slot 1 of CheckStoppedMovingFunctor's vtable); the function's name is not known. Answers whether the speed
// the context's mover (+0x30) reports is below the threshold DAT_142c4b1b8.
bool CheckStoppedMovingFunctor_IsEndReached(CheckStoppedMovingFunctor* object, char* context)
{
    return !((*reinterpret_cast<Mover_142504080**>(context + 0x30))->GetSpeed() >= DAT_142c4b1b8);
}
}   // namespace f4m_142504080

// @f4 0x1425040a0
// MovementAgentPathFollowerStandard::MovementAgentPathFollowerStandard   movementagentpathfollowerstandard.cpp:299
namespace f4m_1425040b0 {
class __declspec(novtable) MovementAgent {
public:
    virtual void Update() = 0;
private:
    unsigned char state[0x10];
};

class __declspec(novtable) IMovementPlannerAgent {
public:
    virtual void Plan() = 0;
};

class __declspec(novtable) IMovementPathManagerAgent {
public:
    virtual void UpdatePath() = 0;
};

class __declspec(novtable) IMovementQueryPathFollowing {
public:
    virtual void QueryFollowing() = 0;
};

class __declspec(novtable) IMovementSetPathFollowing {
public:
    virtual void SetFollowing() = 0;
};

class __declspec(novtable) IMovementPlayIdleResult {
public:
    virtual void FinishIdle() = 0;
};

class __declspec(novtable) IMovementHandlerAgent {
public:
    virtual void Handle() = 0;
};

class __declspec(novtable) IMovementTweenerAgent {
public:
    virtual void Tween() = 0;
};

class __declspec(novtable) PathFollowerBase_FUN_1424e6cc0
    : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent,
      public IMovementQueryPathFollowing, public IMovementSetPathFollowing,
      public IMovementPlayIdleResult, public IMovementHandlerAgent, public IMovementTweenerAgent {
public:
    PathFollowerBase_FUN_1424e6cc0() throw();
};

struct PathState_FUN_142567b20 {
    PathState_FUN_142567b20() throw();
    unsigned char storage[0x18];
};
struct PathState_FUN_142569f40 {
    PathState_FUN_142569f40() throw();
    unsigned char storage[0x28];
};
struct PathState_FUN_1425680a0 {
    PathState_FUN_1425680a0() throw();
    unsigned char storage[0x40];
};
struct PathState_FUN_142568fe0 {
    PathState_FUN_142568fe0() throw();
    unsigned char storage[0x30];
};
struct PathState_FUN_1425693a0 {
    PathState_FUN_1425693a0() throw();
    unsigned char storage[0x28];
};

class __declspec(novtable) PathCheck_FUN_1425678e0 {
public:
    PathCheck_FUN_1425678e0() throw();
    virtual bool Evaluate() = 0;
};

struct Position {
    float x;
    float y;
    float z;
    Position() {}
    Position(const float& a, const float& b, const float& c) : x(a), y(b), z(c) {}
};

extern const float NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8;
extern const float NiPoint3_INFINITY_POINT3, DAT_1438487e4, DAT_1438487e8;

class CheckParameterReachedFunctor : public PathCheck_FUN_1425678e0 {
public:
    CheckParameterReachedFunctor() : parameter(0) {}
    virtual bool Evaluate();
private:
    uint32_t parameter;
};

class CheckGoalReachedFunctor : public PathCheck_FUN_1425678e0 {
public:
    CheckGoalReachedFunctor() : goal(0) {}
    virtual bool Evaluate();
private:
    uint32_t goal;
};

#pragma pack(push, 4)
class CheckStoppedMovingFunctor : public PathCheck_FUN_1425678e0 {
public:
    CheckStoppedMovingFunctor() {
        position.x = NiPoint3_ZERO;
        position.y = DAT_145c08da4;
        position.z = DAT_145c08da8;
    }
    virtual bool Evaluate();
private:
    Position position;
};

#pragma pack(pop)

struct BSSpinLock_FUN_141b10910 : BSSpinLock {
    BSSpinLock_FUN_141b10910() throw();
};

struct MotionMeasurement {
    float distance;
    float elapsed;
    void Reset() {
        distance = FLT_MAX;
        elapsed = 0.0f;
    }
};

struct MotionState {
    float distance;
    float elapsed;
    MotionState() : distance(FLT_MAX), elapsed(0.0f) {}
};

class MovementAgentPathFollowerStandard : public PathFollowerBase_FUN_1424e6cc0 { // src: named vtables
public:
    MovementAgentPathFollowerStandard();
    virtual void Update();
    virtual void Plan();
    virtual void UpdatePath();
    virtual void QueryFollowing();
    virtual void SetFollowing();
    virtual void FinishIdle();
    virtual void Handle();
    virtual void Tween();

private:
    PathState_FUN_142567b20 path;
    PathState_FUN_142569f40 pathTiming;
    PathState_FUN_1425680a0 steering;
    PathState_FUN_142568fe0 progress;
    PathState_FUN_1425693a0 transitions;
    CheckParameterReachedFunctor parameterCheck;
    CheckGoalReachedFunctor goalCheck;
    CheckStoppedMovingFunctor stoppedCheck;
    Position previousPosition;
    uint32_t positionTag[2];
    Position desiredPosition;
    uint32_t desiredTag;
    Position direction;
    uint32_t directionTag;
    MotionState motion;
    uint64_t pathFlags;
    BSSpinLock_FUN_141b10910 lock;
    uint32_t requests;
    void* activePath;
    void* plannedPath;
    void* transition;
    void* notification;
    void* source;
    void* destination;
    uint32_t statePadding;
    MotionMeasurement previousMotion;
    int32_t pathIndex;
    void* owner;
    bool pending;
};

MovementAgentPathFollowerStandard::MovementAgentPathFollowerStandard()
    : previousPosition(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8),
      desiredPosition(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8),
      direction(NiPoint3_INFINITY_POINT3, DAT_1438487e4, DAT_1438487e8),
      motion(), pathFlags(0) {
    requests = 0;
    activePath = 0;
    plannedPath = 0;
    transition = 0;
    notification = 0;
    source = 0;
    destination = 0;
    previousMotion.Reset();
    pathIndex = -1;
    owner = 0;
    pending = false;
}
}   // namespace f4m_1425040b0

// @f4 0x1425042f0
// MovementAgentPathFollowerStandard::~MovementAgentPathFollowerStandard   movementagentpathfollowerstandard.cpp:305
namespace f4m_142504300 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x17];
    unsigned char m68; // +0x68
    uint8_t pad69[0x27];
    unsigned char m90; // +0x90
    uint8_t pad91[0x3f];
    unsigned char md0; // +0xd0
    uint8_t padd1[0x2f];
    unsigned char m100; // +0x100
    uint8_t pad101[0x27];
    unsigned char m128; // +0x128
    uint8_t pad129[0xf];
    unsigned char m138; // +0x138
    uint8_t pad139[0xf];
    unsigned char m148; // +0x148
    uint8_t pad149[0x4f];
    Object2* m198; // +0x198
    uint8_t pad1a0[0x10];
    Object7* m1b0; // +0x1b0
    Object6* m1b8; // +0x1b8
    Object5* m1c0; // +0x1c0
    Object4* m1c8; // +0x1c8
    Object3* m1d0; // +0x1d0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    int m0; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x16b];
    unsigned char m170; // +0x170
};

struct Object6
{
    int m0; // +0x0
};

struct Object7
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object8
{
    void* m0; // +0x0
};

struct Object9
{
    void* m0; // +0x0
};

struct Object10
{
    void* m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_143030658[];
extern unsigned char DAT_143030748[];
extern unsigned char DAT_143030780[];
extern unsigned char DAT_1430307a8[];
extern unsigned char DAT_1430307d0[];
extern unsigned char DAT_1430307f8[];
extern unsigned char DAT_143030870[];
extern unsigned char DAT_143030898[];
extern unsigned char DAT_1430308d8[];
extern unsigned char DAT_1430309c8[];
extern unsigned char DAT_1430309e0[];
extern unsigned char DAT_143030a08[];
extern unsigned char DAT_143030a30[];
extern unsigned char DAT_1438cc980[];
extern unsigned char IMovementSetPathFollowing_TypeString[];
extern unsigned char IMovementQueryPathFollowing_TypeString[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSPathingSolution_dtor(void*);
void MovementAgent_dtor(void*);
void* IMovementInterface_dtor(void*);
void* IPipelineStageInterface_dtor(void*);
void* IMovementPlayIdleResult_dtor(void*);
void* MovementCorrection_dtor(void*);
void* ICheckEndReachedFunctor_dtor(void*);
void* PathFollowerStatePlayIdle_dtor(void*);
void* PathFollowerStateFollowPathToParameter_dtor(void*);
void* PathFollowerStateKeepLastDirection_dtor(void*);
void* PathFollowerStateShortcut_dtor(void*);
void* PathFollowerStateTurnToAngle_dtor(void*);

void MovementAgentPathFollowerStandard_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_1430307f8;
    apArg1->m18 = DAT_143030870;
    apArg1->m20 = DAT_143030898;
    apArg1->m28 = DAT_1430308d8;
    apArg1->m30 = DAT_1430309c8;
    apArg1->m38 = DAT_1430309e0;
    apArg1->m40 = DAT_143030a08;
    apArg1->m48 = DAT_143030a30;
    if (apArg1->m198 != 0)
    {
        apArg1->m198->vf4(IMovementQueryPathFollowing_TypeString);
        apArg1->m198->vf4(IMovementSetPathFollowing_TypeString);
        apArg1->m198 = 0;
    }
    if (apArg1->m1d0 != 0)
    {
        Object3* value3 = apArg1->m1d0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m1d0->m8);
        if (count0 == 0)
        {
            value3->vf1();
        }
    }
    if (apArg1->m1c8 != 0)
    {
        Object4* value5 = apArg1->m1c8;
        if (_InterlockedDecrement((long*)&apArg1->m1c8->m8) == 0)
        {
            value5->vf1();
        }
    }
    void* value12 = apArg1->m1c0;
    if (apArg1->m1c0 != 0)
    {
        Object5* value7 = apArg1->m1c0;
        if (_InterlockedDecrement((long*)&apArg1->m1c0->m0) == 0)
        {
            BSFixedString_dtor(&value7->m170);
            MovementCorrection_dtor(&value7->m4);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value7, 0);
        }
        value12 = value7;
    }
    void* value17 = apArg1->m1b8;
    if (apArg1->m1b8 != 0)
    {
        void* value13 = apArg1->m1b8;
        if (_InterlockedDecrement((long*)&apArg1->m1b8->m0) == 0)
        {
            BSPathingSolution_dtor(value13);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value13, 0);
        }
        value17 = value13;
    }
    if (apArg1->m1b0 != 0)
    {
        Object7* value18 = apArg1->m1b0;
        if (_InterlockedDecrement((long*)&apArg1->m1b0->m8) == 0)
        {
            value18->vf0(1);
        }
    }
    Object8* sub = (Object8*)&apArg1->m148;
    sub->m0 = DAT_1430307d0;
    ICheckEndReachedFunctor_dtor(sub);
    Object9* sub2 = (Object9*)&apArg1->m138;
    sub2->m0 = DAT_1430307a8;
    ICheckEndReachedFunctor_dtor(sub2);
    Object10* sub3 = (Object10*)&apArg1->m128;
    sub3->m0 = DAT_143030780;
    ICheckEndReachedFunctor_dtor(sub3);
    PathFollowerStateShortcut_dtor(&apArg1->m100);
    PathFollowerStateKeepLastDirection_dtor(&apArg1->md0);
    PathFollowerStateFollowPathToParameter_dtor(&apArg1->m90);
    PathFollowerStateTurnToAngle_dtor(&apArg1->m68);
    PathFollowerStatePlayIdle_dtor(&apArg1->m50);
    IPipelineStageInterface_dtor(&apArg1->m48);
    IPipelineStageInterface_dtor(&apArg1->m40);
    IMovementPlayIdleResult_dtor(&apArg1->m38);
    apArg1->m30 = DAT_143030748;
    IMovementInterface_dtor(&apArg1->m30);
    apArg1->m28 = DAT_143030658;
    IMovementInterface_dtor(&apArg1->m28);
    IPipelineStageInterface_dtor(&apArg1->m20);
    IPipelineStageInterface_dtor(&apArg1->m18);
    MovementAgent_dtor(apArg1);
}
}   // namespace f4m_142504300

// @f4 0x142504580
// MovementAgentPathFollowerStandard::GetPipelineStageInterface   movementagentpathfollowerstandard.cpp:322
namespace f4m_142504590 {
extern uint64_t IMovementPathManagerAgent_StageString;
extern uint64_t IMovementPlannerAgent_StageString;
extern uint64_t IMovementHandlerAgent_StageString;
extern uint64_t IMovementTweenerAgent_StageString;

struct Object_142504590
{
    uint8_t unk00[0x18];
    uint8_t field18[8];   
    uint8_t field20[0x20]; 
    uint8_t field40[8];   
    uint8_t field48[8];   
};

void* MovementAgentPathFollowerStandard_GetPipelineStageInterface(Object_142504590* object, uint64_t* type)
{
    uint64_t key = *type;
    void* result = 0;

    if (key == IMovementPathManagerAgent_StageString)
    {
        if (object != 0)
            result = &object->field20;
    }
    else if (key == IMovementPlannerAgent_StageString)
    {
        if (object != 0)
            result = &object->field18;
    }
    else if (key == IMovementHandlerAgent_StageString)
    {
        if (object != 0)
            result = &object->field40;
    }
    else if (key == IMovementTweenerAgent_StageString)
    {
        if (object != 0)
            result = &object->field48;
    }
    return result;
}
}   // namespace f4m_142504590

// @f4 0x1425045e0
// MovementAgentPathFollowerStandard::Activate   movementagentpathfollowerstandard.cpp:339
namespace f4m_1425045f0 {
extern const NiPoint3 NiPoint3_ZERO;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {
        x = NiPoint3_ZERO.x;
        y = NiPoint3_ZERO.y;
        z = NiPoint3_ZERO.z;
    }
};

class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution* self) throw();
class BSPathingSolution {
public:
    long refCount;
    ~BSPathingSolution() { BSPathingSolution_dtor(this); }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;

};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* ptr;
    ~BSTSmartPointer() throw() { T* old = ptr; if (old && !_InterlockedDecrement(&old->refCount)) delete old; }
};
struct IMovementState {
    virtual void unresolved_vfunc_0();
    virtual unsigned DoGetNumericID() const;
    virtual void unresolved_vfunc_2();
    virtual void GetPosition(NiPoint3A&) const;
};
class IMovementControllerRegisterInterface;
struct PathFollowerStateUpdateData {
    NiPoint3A CurrentLocation;
    NiPoint3A CurrentRotation;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
    char movementParameters[0x28];
    PathFollowerStateUpdateData(const BSTSmartPointer<BSPathingRequest>&, const BSTSmartPointer<BSPathingSolution>&,
        const IMovementState&, IMovementControllerRegisterInterface*, const NiPoint3A&, float, float, float);
};
class IMovementQueryPathFollowing {
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual bool FindClosestPointOnPath(const NiPoint3A&, float&, NiPoint3A&, NiPoint3A&) const;
    virtual void unresolved_vfunc_17();
    virtual bool GetDistanceToStoppingPoint(float&) const;
};
class MovementAgent {
public:
    virtual void Activate();
    char movementAgentState[8];
    IMovementState* pMovementState;
};
class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };
class PathFollowerStateKeepLastDirection {
public:
    void Init(const NiPoint3A&);
    char keepDirectionState[0x30];
};
class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementPlannerAgent,
                                         public IMovementPathManagerAgent, public IMovementQueryPathFollowing {
public:
    void Activate();
private:
    void ResetLastMovementEuler();
    void StartMovingOnPathAfterRotation();
    void StartMovingTowardsHalfwayPoint(const PathFollowerStateUpdateData&) throw();
    char beforeKeepDirection[0xa0];
    PathFollowerStateKeepLastDirection KeepLastDirectionState;
    char beforeLastMovement[0x70];
    NiPoint3A LastMovementEuler;
    NiPoint3A LastPointOnPath;
    float fLastParameter;
    unsigned MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    char Lock[8];
    int eState;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
};
// src: PC_PDB_2019 0x1425045f0
void MovementAgentPathFollowerStandard::Activate() {
    MyID = pMovementState->DoGetNumericID();
    ResetLastMovementEuler();
    switch (eState) {
    case 3: {
        NiPoint3A currentPosition_WS;
        NiPoint3A unused;
        pMovementState->GetPosition(currentPosition_WS);
        FindClosestPointOnPath(currentPosition_WS, fLastParameter, LastPointOnPath, unused);
        float distanceToStoppingPoint = FLT_MAX;
        GetDistanceToStoppingPoint(distanceToStoppingPoint);
        PathFollowerStateUpdateData stateUpdateData(spRequest, spPath, *pMovementState, pRegisterInterface,
            LastPointOnPath, fLastParameter, distanceToStoppingPoint, 0.0f);
        StartMovingTowardsHalfwayPoint(stateUpdateData);
        break;
    }
    case 8: case 9: case 10: case 11: case 12:
        KeepLastDirectionState.Init(LastMovementEuler);
        break;
    case 16: case 17:
        StartMovingOnPathAfterRotation();
        break;
    }
}
}   // namespace f4m_1425045f0

// @f4 0x142504800
// MovementAgentPathFollowerStandard::Init   movementagentpathfollowerstandard.cpp:387
namespace f4m_142504810 {
// src: reasoned layout from this function: the load stream's virtual readers (slot 4 a 32-bit value)
class FollowerLoadStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void ReadUInt32(uint32_t* value);
};

// src: reasoned layout from this function: a blackboard value (slot 5 refreshes it)
class FollowerBlackboardValue {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05();
};

// src: reasoned layout from this function: the blackboard (slot 3 finds a key's value)
class FollowerBlackboard {
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual FollowerBlackboardValue* v03(const void* key);
};

// src: RTTI (.?AVMovementAgentPathFollowerStandard@@); fields from this function
struct MovementAgentPathFollowerStandardView {
    uint8_t unk000[0x198];
    FollowerBlackboard* blackboard;   // 198
    uint8_t unk1A0[8];
    int32_t state;                    // 1A8
    uint8_t unk1AC[0x14];
    void* pending;                    // 1C0
    uint8_t unk1C8[0x2c];
    uint32_t unk1F4;                  // 1F4
};

extern uint8_t IMovementSelectIdle_TypeString;            // the key refreshed after loading
void BSTSmartPointerIntrusiveRefCount_Release(void* pending);       // releases the pending request

// src: RTTI (slot 7 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Reads +0x1F4;
// in states 2 and 6 refreshes the blackboard value for IMovementSelectIdle_TypeString and drops the pending request at +0x1C0.
void MovementAgentPathFollowerStandard_Init(MovementAgentPathFollowerStandardView* agent, FollowerLoadStream* stream)
{
    {
        uint32_t value;
        stream->ReadUInt32(&value);
        agent->unk1F4 = value;
    }
    int32_t state = agent->state;
    if (state == 2 || state == 6) {
        if (agent->blackboard) {
            FollowerBlackboardValue* entry = agent->blackboard->v03(&IMovementSelectIdle_TypeString);
            if (entry) {
                entry->v05();
            }
        }
        void* pending = agent->pending;
        if (pending) {
            agent->pending = 0;
            BSTSmartPointerIntrusiveRefCount_Release(pending);
        }
    }
}
}   // namespace f4m_142504810

// @f4 0x142504890
// MovementAgentPathFollowerStandard::RegisterWithController   movementagentpathfollowerstandard.cpp:409
namespace f4m_1425048a0 {
class MovementAgentPathFollowerStandard;

extern const void* IMovementQueryPathFollowing_TypeString;  // an interface id
extern const void* IMovementSetPathFollowing_TypeString;  // an interface id

struct Registry_1425048a0 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Keeps the
// registry at +0x198 and asks it for its two interfaces, stored at +0x28 and +0x30.
void MovementAgentPathFollowerStandard_RegisterWithController(MovementAgentPathFollowerStandard* object, Registry_1425048a0* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_1425048a0**>(bytes + 0x198) = registry;
    registry->Find(&IMovementQueryPathFollowing_TypeString, bytes + 0x28);
    (*reinterpret_cast<Registry_1425048a0**>(bytes + 0x198))->Find(&IMovementSetPathFollowing_TypeString, bytes + 0x30);
}
}   // namespace f4m_1425048a0

// @f4 0x1425048e0
// MovementAgentPathFollowerStandard::UnregisterWithController   movementagentpathfollowerstandard.cpp:429
namespace f4m_1425048f0 {
class MovementAgentPathFollowerStandard;

extern const void* IMovementQueryPathFollowing_TypeString;  // an interface id
extern const void* IMovementSetPathFollowing_TypeString;  // an interface id

struct Registry_1425048f0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Withdraws its two interfaces from the
// registry kept at +0x198 and forgets the registry.
void MovementAgentPathFollowerStandard_UnregisterWithController(MovementAgentPathFollowerStandard* object)
{
    Registry_1425048f0*& registry = *reinterpret_cast<Registry_1425048f0**>(reinterpret_cast<char*>(object) + 0x198);
    if (registry) {
        registry->Remove(&IMovementQueryPathFollowing_TypeString);
        registry->Remove(&IMovementSetPathFollowing_TypeString);
        registry = 0;
    }
}
}   // namespace f4m_1425048f0

// @f4 0x142504930
// MovementAgentPathFollowerStandard::GetAgentType   movementagentpathfollowerstandard.cpp:461
namespace f4m_142504940 {
extern int DAT_1465948f8;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementAgentPathFollowerStandard_GetAgentType()
{
    if ((DAT_1465948f8 & 1) == 0)
    {
        DAT_1465948f8 = DAT_1465948f8 | 1;
        BSFixedString_ctor(typeString_f, "Path Follower");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_142504940

// @f4 0x142504990
// MovementAgentPathFollowerStandard::QClassAgentType   movementagentpathfollowerstandard.cpp:471
namespace f4m_1425049a0 {
extern int DAT_1465948f8;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementAgentPathFollowerStandard_QClassAgentType()
{
    if ((DAT_1465948f8 & 1) == 0)
    {
        DAT_1465948f8 = DAT_1465948f8 | 1;
        BSFixedString_ctor(typeString_f, "Path Follower");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_1425049a0

// @f4 0x1425049f0
// MovementAgentPathFollowerStandard::GetAgentSaveType   movementagentpathfollowerstandard.cpp:480
namespace f4m_142504a00 {
unsigned char MovementAgentPathFollowerStandard_GetAgentSaveType()
{
    return 13;
}
}   // namespace f4m_142504a00

// @f4 0x142504a00
// MovementAgentPathFollowerStandard::QClassAgentSaveType   movementagentpathfollowerstandard.cpp:488
namespace f4m_142504a10 {
// Returns a small constant tag.
unsigned char MovementAgentPathFollowerStandard_QClassAgentSaveType()
{
    return 0x0D;
}
}   // namespace f4m_142504a10

// @f4 0x142504a10
// MovementAgentPathFollowerStandard::GetPlannerAgentType   movementagentpathfollowerstandard.cpp:3000
namespace f4m_142504a20 {
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void MovementAgentPathFollowerStandard_GetPlannerAgentType(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}
}   // namespace f4m_142504a20

// @f4 0x142504a30
// MovementAgentPathFollowerStandard::GetPathManagerAgentType   movementagentpathfollowerstandard.cpp:3007
namespace f4m_142504a40 {
struct BSTArray_142504a40
{
    void* vftable; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
};

void MovementAgentPathFollowerStandard_GetPathManagerAgentType(BSTArray_142504a40* self)
{
    BSTArray_142504a40* other = (BSTArray_142504a40*)((uint8_t*)self - 0x20);
    ((void (**)(BSTArray_142504a40*))other->vftable)[1](other);
}
}   // namespace f4m_142504a40

// @f4 0x1425051b0
// MovementAgentPathFollowerStandard::UpdateLargeDelta   movementagentpathfollowerstandard.cpp:1135
namespace f4m_1425051c0 {
class MovementAgentPathFollowerStandard;

void MovementAgentPathFollowerStandard_UpdateLargeDelta(MovementAgentPathFollowerStandard*)
{
}
}   // namespace f4m_1425051c0

// @f4 0x1425056c0
// MovementAgentPathFollowerStandard::PathManagerUpdate   movementagentpathfollowerstandard.cpp:1253
namespace f4m_1425056d0 {
extern float DAT_1438a6090;

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

union Vec4_1425056d0
{
    __m128 packed;
    float lanes[4];
};

struct PathShape_1425056d0
{
    virtual void unk00_1425056d0();
    virtual void unk01_1425056d0();
    virtual void unk02_1425056d0();
    virtual void getPosition_1425056d0(Vec4_1425056d0* out);
    virtual void unk04_1425056d0();
    virtual void unk05_1425056d0();
    virtual void unk06_1425056d0();
    virtual void unk07_1425056d0();
    virtual void unk08_1425056d0();
    virtual void unk09_1425056d0();
    virtual void unk0a_1425056d0();
    virtual void unk0b_1425056d0();
    virtual void unk0c_1425056d0();
    virtual void unk0d_1425056d0();
    virtual void unk0e_1425056d0();
    virtual void unk0f_1425056d0();
    virtual void unk10_1425056d0();
    virtual void unk11_1425056d0();
    virtual void unk12_1425056d0();
    virtual void unk13_1425056d0();
    virtual void unk14_1425056d0();
    virtual int getShape_1425056d0();
};

struct ShapeHolder_1425056d0
{
    PathShape_1425056d0* shape;
};

struct PathRequest_1425056d0
{
    char pad[0xc0];
    float radius;
};

struct MovementPathManagerUpdateData
{
    float fTimeDelta;
    int eUpdateType;
};

struct MovementPathManagerAgentReturnData
{
    int eResult;
    char pad[56];
    float fFailureRadius;
};

struct Agent_1425056d0
{
    char pad0[0x160];
    Vec4_1425056d0 lastPointOnPath;
    char pad170[0x10];
    char lock[8];
    int state;
    char pad18c[4];
    void* pathRequest;
};

class MovementAgentPathFollowerStandard
{
public:
    virtual void PathManagerUpdate(MovementPathManagerUpdateData const& formal,
                                   MovementPathManagerAgentReturnData& arReturnData); // src: PC_PDB_2019 0x1425056d0
};

static float dot3_1425056d0(__m128 value)
{
    value = _mm_mul_ps(value, value);
    __m128 pair = _mm_shuffle_ps(value, value, 0x99);
    value = _mm_add_ss(value, pair);
    pair = _mm_shuffle_ps(pair, pair, 0x55);
    value = _mm_add_ss(value, pair);
    return _mm_cvtss_f32(_mm_shuffle_ps(value, value, 0));
}

void MovementAgentPathFollowerStandard::PathManagerUpdate(
    MovementPathManagerUpdateData const& formal,
    MovementPathManagerAgentReturnData& arReturnData)
{
    Agent_1425056d0* self = (Agent_1425056d0*)this;
    char* lock = self->lock;
    BSReadWriteLock_LockForRead(lock);

    arReturnData.eResult = 0;

    if (self->state == 4 || self->state == 13)
    {
        ShapeHolder_1425056d0* holder =
            (ShapeHolder_1425056d0*)((char*)self - 0x10);
        int shape = holder->shape->getShape_1425056d0();

        PathRequest_1425056d0* request =
            (PathRequest_1425056d0*)self->pathRequest;
        float limit = DAT_1438a6090 * request->radius;
        float limitSquared = limit * limit;

        Vec4_1425056d0 delta;
        holder->shape->getPosition_1425056d0(&delta);
        delta.packed = _mm_sub_ps(delta.packed, self->lastPointOnPath.packed);

        float distanceSquared = 0.0f;
        switch (shape)
        {
        case 0:
        case 6:
            distanceSquared = delta.lanes[1] * delta.lanes[1] +
                              delta.lanes[0] * delta.lanes[0];
            break;
        case 1:
            distanceSquared = 0.0f;
            break;
        case 2:
            distanceSquared = 0.0f;
            break;
        case 3:
        case 4:
        case 5:
            distanceSquared = dot3_1425056d0(delta.packed);
            break;
        }

        if (distanceSquared > limitSquared)
            arReturnData.eResult = 3;
    }

    if (lock)
        BSReadWriteLock_UnlockRead(lock);
}
}   // namespace f4m_1425056d0

// @f4 0x142505810
// MovementAgentPathFollowerStandard::AddRestrictionsForRepath   movementagentpathfollowerstandard.cpp:1320
namespace f4m_142505820 {
bool MovementAgentPathFollowerStandard_CanReachGoalAtRequestedSpeed(char* follower, void* point);

// src: RTTI (slot 4 of MovementAgentPathFollowerStandard's vtable, a secondary base at +0x20); the function's name is
// not known. When the full follower does not accept the point (MovementAgentPathFollowerStandard_CanReachGoalAtRequestedSpeed), clears the point's low two flag bits
// (+0x3B) and sets its distance (+0x40) to the largest float.
void MovementAgentPathFollowerStandard_AddRestrictionsForRepath(char* base, char** point)
{
    if (*point && !MovementAgentPathFollowerStandard_CanReachGoalAtRequestedSpeed(base - 0x20, *point)) {
        char* target = *point;
        target[0x3B] &= ~3;
        *reinterpret_cast<float*>(target + 0x40) = 3.402823466e+38f;
    }
}
}   // namespace f4m_142505820

// @f4 0x1425059b0
// MovementAgentPathFollowerStandard::GetTweenerAgentType   movementagentpathfollowerstandard.cpp:1387
namespace f4m_1425059c0 {
// MovementAgentPathFollowerStandard_GetTweenerAgentType -- virtual slot 1 thunk of MovementAgentPathFollowerStandard.
// The incoming object pointer sits 0x48 past the subobject that owns the vtable;
// adjust it back and tail-call that vtable's slot 1.
// src: RTTI (class key and virtual slot from the owner metadata).
struct MovementAgentPathFollowerStandard_Base {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
};

void MovementAgentPathFollowerStandard_GetTweenerAgentType(void* self) {
    MovementAgentPathFollowerStandard_Base* base =
        (MovementAgentPathFollowerStandard_Base*)((unsigned char*)self - 0x48);
    base->slot1();
}
}   // namespace f4m_1425059c0

// @f4 0x1425059d0
// MovementAgentPathFollowerStandard::Update   movementagentpathfollowerstandard.cpp:1394
namespace f4m_1425059e0 {
class MovementAgentPathFollowerStandard;

// src: RTTI (slot 2 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Copies the six
// 32-bit values at +0x108 (two points) into the output.
void MovementAgentPathFollowerStandard_Update(MovementAgentPathFollowerStandard* object, void* unused, uint32_t* out)
{
    const uint32_t* values = reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(object) + 0x108);
    out[0] = values[0];
    out[1] = values[1];
    out[2] = values[2];
    out[3] = values[3];
    out[4] = values[4];
    out[5] = values[5];
}
}   // namespace f4m_1425059e0

// @f4 0x142505a20
// MovementAgentPathFollowerStandard::QLastGoalReached   movementagentpathfollowerstandard.cpp:1401
namespace f4m_142505a30 {
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: reasoned layout. The path being followed: node count (+0x80) and the current node (+0x8C).
struct FollowedPath {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    uint32_t nodeCount;     // 80
    uint32_t unk84;
    uint32_t unk88;
    uint32_t currentNode;   // 8C
};

// src: RTTI (.?AVMovementAgentPathFollowerStandard@@); fields from this function
class MovementAgentPathFollowerStandard {
public:
    virtual ~MovementAgentPathFollowerStandard();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    BSReadWriteLock lock;   // 178
    uint32_t state;         // 180
    uint32_t unk184;
    void* request;          // 188
    FollowedPath* path;     // 190
};

// src: RTTI (slot 1 of MovementAgentPathFollowerStandard's vtable) and a reasoned name. Whether following is over:
// idle or done, or following a request whose path is on its last node.
bool IsFinished(MovementAgentPathFollowerStandard* follower)
{
    BSAutoReadLock locker(&follower->lock);
    uint32_t state = follower->state;
    bool finished = state == 0 || state == 12 ||
                    (state == 10 && follower->request && follower->path &&
                     follower->path->currentNode == follower->path->nodeCount - 1);
    return finished;
}
}   // namespace f4m_142505a30

// @f4 0x142505aa0
// MovementAgentPathFollowerStandard::QLastPathInterrupted   movementagentpathfollowerstandard.cpp:1419
namespace f4m_142505ab0 {
class MovementAgentPathFollowerStandard;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 2 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Under the read
// lock at +0x178, answers whether the state at +0x180 is 9.
bool MovementAgentPathFollowerStandard_QLastPathInterrupted(MovementAgentPathFollowerStandard* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x178));
    return *reinterpret_cast<uint32_t*>(bytes + 0x180) == 9;
}
}   // namespace f4m_142505ab0

// @f4 0x142505af0
// MovementAgentPathFollowerStandard::QCurrentPathParameter   movementagentpathfollowerstandard.cpp:1430
namespace f4m_142505b00 {
float MovementAgentPathFollowerStandard_QCurrentPathParameter(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x168);
}
}   // namespace f4m_142505b00

// @f4 0x142505b00
// MovementAgentPathFollowerStandard::IsPathing   movementagentpathfollowerstandard.cpp:1436
namespace f4m_142505b10 {
struct BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lock;
};

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct MovementAgentPathFollowerStandard {
    uint8_t headerBytes[0x178];
    BSReadWriteLock Lock;
    uint32_t eState;
};

// src: PC_PDB_2019 0x142505b10
bool fn_142505b10(const MovementAgentPathFollowerStandard* self) {
    BSAutoReadLock guard(const_cast<BSReadWriteLock*>(&self->Lock));
    uint32_t s = self->eState;
    bool res = (s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 ||
                s == 10 || s == 11 || s == 13 || s == 15 || s == 16 || s == 17);
    return res;
}
}   // namespace f4m_142505b10

// @f4 0x142505b60
// MovementAgentPathFollowerStandard::IsMoving   movementagentpathfollowerstandard.cpp:1486
namespace f4m_142505b70 {
// The engine's read/write lock.  src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    char m_pad000[8];
};

// A path-following movement agent.  src: PC_PDB_2019 (MovementAgentPathFollowerStandard)
class MovementAgentPathFollowerStandard
{
public:
    virtual bool IsMoving() const;

    char m_pad008[0x170];
    mutable BSReadWriteLock Lock;    // 0x178
    uint32_t eState;         // 0x180
};

// A scoped read lock.  src: reasoned
class BSLockRead
{
public:
    explicit BSLockRead(BSReadWriteLock* apLock) : m_pLock(apLock)
    {
        m_pLock->LockForRead();
    }

    ~BSLockRead()
    {
        if (m_pLock != NULL)
            m_pLock->UnlockRead();
    }

private:
    BSReadWriteLock* m_pLock;
};

// src: PC_PDB_2019 0x142505b70
bool MovementAgentPathFollowerStandard::IsMoving() const
{
    BSLockRead kLock(const_cast<BSReadWriteLock*>(&Lock));

    bool bMoving;
    switch (eState)
    {
    case 4:
    case 13:
    case 15:
        bMoving = true;
        break;
    default:
        bMoving = false;
        break;
    }
    return bMoving;
}
}   // namespace f4m_142505b70

// @f4 0x142505bc0
// MovementAgentPathFollowerStandard::GetCurrentRequest   movementagentpathfollowerstandard.cpp:1498
namespace f4m_142505bd0 {
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: modding community (BSIntrusiveRefCounted object with a virtual destructor: deleted when its count reaches 0)
class StandardPathObject {
public:
    virtual ~StandardPathObject();

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer: assignment takes the new reference first, deletes the old object at zero)
struct StandardPathPointer {
    StandardPathObject* object;

    StandardPathPointer& operator=(const StandardPathPointer& other) throw()
    {
        StandardPathObject* next = other.object;
        StandardPathObject* old = object;
        if (next != old) {
            if (next) {
                _InterlockedIncrement(&next->refCount);
            }
            object = next;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }
};

// src: RTTI (.?AVMovementAgentPathFollowerStandard@@); fields from this function
struct PathFollowerStandardGetView {
    uint8_t unk000[0x178];
    BSReadWriteLock lock;   // 178
    void* unk180;
    void* path;             // 188 (a BSTSmartPointer)
};

// src: RTTI (slot 6 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Under the
// follower's read lock, copies its path into the output and reports whether there is one.
bool MovementAgentPathFollowerStandard_GetCurrentRequest(PathFollowerStandardGetView* follower, StandardPathPointer& path)
{
    BSAutoReadLock locker(&follower->lock);
    StandardPathPointer& current = reinterpret_cast<StandardPathPointer&>(follower->path);
    path = current;
    return current.object != 0;
}
}   // namespace f4m_142505bd0

// @f4 0x142505f10
// MovementAgentPathFollowerStandard::CalculateAnticipatedLocation   movementagentpathfollowerstandard.cpp:1675
namespace f4m_142505f20 {
class BSPathingSolution;

struct MovementController
{
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void fn20();
    virtual void fn28();
    virtual void fn30();
    virtual float GetSpeed();
};

struct MovementAgentContext
{
    MovementController* pController;    // +0x00
};

class MovementAgentPathFollowerStandard
{
public:
    unsigned char m_unk000[0x160];      // +0x000 (the vfptr is the first eight bytes)
    float fLastParameter;               // +0x168
    unsigned char m_unk16C[0x0C];       // +0x16C
    BSReadWriteLock Lock;               // +0x178
    unsigned int eState;                // +0x180
    unsigned char m_unk184[0x0C];       // +0x184
    const BSPathingSolution* spPath;    // +0x190

    virtual bool CalculateAnticipatedLocation(float afTime, NiPoint3& arRetPoint) const;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* apLock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apLock);
void BSPathingSolution_ComputeApproxLocationForDistance(const BSPathingSolution* apPath, float afParameter, float afDistance, float& arResult, NiPoint3& arPoint);

// src: PC_PDB_2019 0x142505f20
bool MovementAgentPathFollowerStandard::CalculateAnticipatedLocation(float afTime, NiPoint3& arRetPoint) const
{
    struct LockRef
    {
        BSReadWriteLock* pLock;
    };

    LockRef lock = { const_cast<BSReadWriteLock*>(&Lock) };
    MovementAgentContext* context = (MovementAgentContext*)((char*)this - 0x18);

    BSReadWriteLock_LockForRead(lock.pLock);

    bool result = false;
    if (eState == 1 || eState == 2 || eState == 3 || eState == 4 || eState == 6 || eState == 7 ||
        eState == 8 || eState == 13 || eState == 15 || eState == 16 || eState == 17)
    {
        if (spPath != NULL && *(const unsigned int*)((const char*)spPath + 0xA0) != 0)
        {
            float fDistance = context->pController->GetSpeed() * afTime;
            float fignore = 0.0f;
            BSPathingSolution_ComputeApproxLocationForDistance(spPath, fLastParameter, fDistance, fignore, arRetPoint);
            result = true;
        }
    }

    if (lock.pLock != NULL)
        BSReadWriteLock_UnlockRead(lock.pLock);

    return result;
}
}   // namespace f4m_142505f20

// @f4 0x142506450
// MovementAgentPathFollowerStandard::FindPointOnPath   movementagentpathfollowerstandard.cpp:1737
namespace f4m_142506460 {
struct BSReadWriteLock_142506460
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_142506460
{
    explicit BSAutoWriteLock_142506460(BSReadWriteLock_142506460* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock_142506460() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_142506460* lock;
};

struct Point3_142506460
{
    float x, y, z;
};

struct PathCurve_142506460
{
    char unk00[0xA0];
    uint32_t pointCount;        // 0xa0
};

extern const float DAT_142c48d60;
extern const float DAT_142c4b1f0;

bool BSPathingSolution_FindPointOnPath(PathCurve_142506460* curve, float t, float length, bool flags, float* distance, Point3_142506460* point, float scale) throw();

class MovementAgentPathFollowerStandard_142506460
{
public:
    virtual void v0();
    bool MovementAgentPathFollowerStandard_FindPointOnPath(float length, Point3_142506460* outPoint);

    char pad08[0x168 - 0x8];
    float currentT;                         // 0x168
    char pad16c[0x178 - 0x16c];
    BSReadWriteLock_142506460 lock;         // 0x178
    uint32_t state;                         // 0x180
    char pad184[0x190 - 0x184];
    PathCurve_142506460* volatile curve;             // 0x190
};

bool MovementAgentPathFollowerStandard_142506460::MovementAgentPathFollowerStandard_FindPointOnPath(float length, Point3_142506460* outPoint)
{
    BSAutoWriteLock_142506460 guard(&lock);
    bool result = false;
    uint32_t s = state;
    if (s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 || s == 8
        || s == 13 || s == 15 || s == 16 || s == 17)
    {
        PathCurve_142506460* c = curve;
        if (c && c->pointCount != 0)
        {
            float distance = DAT_142c4b1f0;
            result = BSPathingSolution_FindPointOnPath(curve, currentT, length, true, &distance, outPoint, DAT_142c48d60);
        }
    }
    return result;
}
}   // namespace f4m_142506460

// @f4 0x142506770
// MovementAgentPathFollowerStandard::GetDistanceToCurrentGoal   movementagentpathfollowerstandard.cpp:1829
namespace f4m_142506780 {
extern "C" {
void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);
float MovementAgentPathFollowerStandard_ComputeDistanceToCurrentGoal(const void*, float);
}

struct BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lock;
};

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct PathingData {
    uint8_t m00[0xa0];
    uint32_t sizeA0;
};

struct MovementAgentPathFollowerStandard {
    uint8_t m00[0x190];
    float dist190;
    uint8_t m194[12];
    BSReadWriteLock lock1a0;
    uint32_t state1a8;
    uint8_t m1ac[12];
    PathingData* path1b8;
};

struct PathFollowerSub {
    uint8_t m00[0x168];
    float dist168;
    uint8_t m16c[12];
    BSReadWriteLock lock178;
    uint32_t state180;
    uint8_t m184[12];
    PathingData* path190;
    const MovementAgentPathFollowerStandard* Base() const {
        return (const MovementAgentPathFollowerStandard*)((const char*)this - 0x28);
    }
};

// src: PC_PDB_2019 0x142506780
bool fn_142506780(const PathFollowerSub* self, float* afDist) {
    BSAutoReadLock guard((BSReadWriteLock*)&self->lock178);
    const MovementAgentPathFollowerStandard* base = self->Base();
    uint32_t s = base->state1a8;
    bool res;
    if ((s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 || s == 8 || s == 13 || s == 15 || s == 16 || s == 17)
        && base->path1b8 && base->path1b8->sizeA0 && self->path190) {
        res = true;
        *afDist = MovementAgentPathFollowerStandard_ComputeDistanceToCurrentGoal(base, self->dist168);
    } else {
        res = false;
    }
    return res;
}
}   // namespace f4m_142506780

// @f4 0x142506820
// MovementAgentPathFollowerStandard::GetDistanceToStoppingPoint   movementagentpathfollowerstandard.cpp:1861
namespace f4m_142506830 {
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

class MovementAgentPathFollowerStandard;

bool MovementAgentPathFollowerStandard_GetDistanceToParameterImpl(MovementAgentPathFollowerStandard* follower, float time, void* result) throw();  // the unlocked version

// src: reasoned layout from this function: the path's settings (a 2-bit mode at +0x83)
struct StandardPathSettings {
    uint8_t unk00[0x83];
    uint8_t mode;  // 83 (low two bits)
};

// src: reasoned layout from this function: the followed path (its node count at +0xA0)
struct StandardPathNodes {
    uint8_t unk00[0xa0];
    uint32_t nodeCount;  // A0
};

// src: RTTI (MovementAgentPathFollowerStandard, its base at +0x28); fields from this function
struct PathFollowerStandardTimeView {
    uint8_t unk000[0x178];
    BSReadWriteLock lock;              // 178
    void* unk180;
    StandardPathSettings* settings;    // 188
    StandardPathNodes* path;           // 190
    uint8_t unk198[0x1b8 - 0x198];
    float time;                        // 1B8
};

// src: RTTI (slot 18 of MovementAgentPathFollowerStandard's vtable for its base at +0x28); the function's name is not
// known. Under the follower's read lock runs MovementAgentPathFollowerStandard_GetDistanceToParameterImpl at the follower's time, or at the last node for a path in
// mode 1.
bool MovementAgentPathFollowerStandard_GetDistanceToStoppingPoint(PathFollowerStandardTimeView* part, void* result)
{
    BSAutoReadLock locker(&part->lock);
    float time = part->time;
    if (part->settings && (part->settings->mode & 3) == 1) {
        time = static_cast<float>(part->path->nodeCount - 1);
    }
    return MovementAgentPathFollowerStandard_GetDistanceToParameterImpl(reinterpret_cast<MovementAgentPathFollowerStandard*>(reinterpret_cast<char*>(part) - 0x28), time, result);
}
}   // namespace f4m_142506830

// @f4 0x1425068c0
// MovementAgentPathFollowerStandard::GetStoppingPoint   movementagentpathfollowerstandard.cpp:1882
namespace f4m_1425068d0 {
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) throw() : pLock(lock) { pLock->LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class NiPoint3A
{
public:
    float x, y, z, w;
};

class BSPathingRequest
{
public:
    char pad00[0x83];
    uint8_t ucFlags;                // 0x83
};

class BSPathingSolution
{
public:
    bool ComputeLocationFromParameter(float afParameter, NiPoint3A& arLocation) const throw();

    char pad00[0xa0];
    uint32_t uiNumNodes;            // 0xa0
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    char pad08[0x10];
};

class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };

class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual bool GetStoppingPoint(NiPoint3A& arRetStoppingPoint, float& arfRetDistance) const = 0;
};

class MovementAgentPathFollowerStandard
    : public MovementAgent
    , public IMovementPlannerAgent
    , public IMovementPathManagerAgent
    , public IMovementQueryPathFollowing
{
public:
    virtual bool GetStoppingPoint(NiPoint3A& arRetStoppingPoint, float& arfRetDistance) const;

private:
    bool GetDistanceToParameterImpl(float afParameter, float& arfRetDistance) const throw();

public:
    char pad030[0x1a0 - 0x30];
    mutable BSReadWriteLock Lock;                       // 0x1a0
    uint32_t eState;                                    // 0x1a8
    BSTSmartPointer<BSPathingRequest> spRequest;        // 0x1b0
    BSTSmartPointer<BSPathingSolution> spPath;          // 0x1b8
    char pad1c0[0x1e0 - 0x1c0];
    float fPointOnRadiusParameter;                      // 0x1e0
};

// src: PC_PDB_2019 0x1425068d0
bool MovementAgentPathFollowerStandard::GetStoppingPoint(NiPoint3A& arRetStoppingPoint, float& arfRetDistance) const
{
    BSAutoReadLock lock(&Lock);
    float fParameter = fPointOnRadiusParameter;
    if (spRequest && (spRequest->ucFlags & 3) == 1)
        fParameter = (float)(spPath->uiNumNodes - 1);
    if (spPath
        && GetDistanceToParameterImpl(fParameter, arfRetDistance)
        && spPath->ComputeLocationFromParameter(fParameter, arRetStoppingPoint))
        return true;
    return false;
}
}   // namespace f4m_1425068d0

// @f4 0x1425069a0
// MovementAgentPathFollowerStandard::GetDistanceToParameter   movementagentpathfollowerstandard.cpp:1847
namespace f4m_1425069b0 {
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

class MovementAgentPathFollowerStandard;

bool MovementAgentPathFollowerStandard_GetDistanceToParameterImpl(MovementAgentPathFollowerStandard* follower, float time, void* result) throw();  // the unlocked version

// src: RTTI (MovementAgentPathFollowerStandard, its base at +0x28); fields from this function
struct PathFollowerStandardBaseView {
    uint8_t unk000[0x178];
    BSReadWriteLock lock;  // 178 (MovementAgentPathFollowerStandard + 1A0)
};

// src: RTTI (slot 17 of MovementAgentPathFollowerStandard's vtable for its base at +0x28); the function's name is not
// known. Runs MovementAgentPathFollowerStandard_GetDistanceToParameterImpl on the full follower under the follower's read lock.
bool MovementAgentPathFollowerStandard_GetDistanceToParameter(PathFollowerStandardBaseView* base, float time, void* result)
{
    BSAutoReadLock locker(&base->lock);
    return MovementAgentPathFollowerStandard_GetDistanceToParameterImpl(reinterpret_cast<MovementAgentPathFollowerStandard*>(reinterpret_cast<char*>(base) - 0x28), time, result);
}
}   // namespace f4m_1425069b0

// @f4 0x142506a10
// MovementAgentPathFollowerStandard::GetNextAction   movementagentpathfollowerstandard.cpp:2838
namespace f4m_142506a20 {
class MovementMessage;
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BSPathingLocation
{
public:
    uint64_t unk00[6];
    BSPathingLocation& operator=(const BSPathingLocation& rhs);
};

class BSPathingNode
{
public:
    BSPathingLocation Location;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;

    bool GetActionAtNode(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspOutAction) const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(data)[index];
    }
};

class BSPathingSolution
{
public:
    uint64_t unk00[18];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> NodesA;

    const BSPathingNode* GetNode(uint32_t index) const
    {
        return index < NodesA.size ? &NodesA[index] : 0;
    }
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    uint64_t unk08;
    uint64_t unk10;
};

class IMovementPlannerAgent
{
public:
    virtual ~IMovementPlannerAgent();
};

class IMovementPathManagerAgent
{
public:
    virtual ~IMovementPathManagerAgent();
};

class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing();
    virtual bool GetNextAction(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspOutAction, float& arfOutParameter, BSPathingLocation& arOutLocation) const = 0;
};

class MovementAgentPathFollowerStandard
    : public MovementAgent
    , public IMovementPlannerAgent
    , public IMovementPathManagerAgent
    , public IMovementQueryPathFollowing
{
public:
    enum PATH_FOLLOWER_STATE
    {
        kState0 = 0
    };

    virtual bool GetNextAction(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspOutAction, float& arfOutParameter, BSPathingLocation& arOutLocation) const;

    uint64_t unk30[47];
    PATH_FOLLOWER_STATE eState;
    uint32_t unk1AC;
    void* spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    uint64_t unk1C0[5];
    uint32_t unk1E8;
    uint32_t uiNextNodeWithAction;

    bool IsInPathState() const
    {
        uint32_t s = static_cast<uint32_t>(eState);
        return s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 || s == 8 || s == 13 || s == 15 || s == 16 || s == 17;
    }
    bool HasPath() const
    {
        return IsInPathState() && spPath.pPtr && spPath.pPtr->NodesA.size != 0;
    }
};

// src: PC_PDB_2019 0x142506a20
bool MovementAgentPathFollowerStandard::GetNextAction(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspOutAction, float& arfOutParameter, BSPathingLocation& arOutLocation) const
{
    if (HasPath() && uiNextNodeWithAction < spPath.pPtr->NodesA.size)
    {
        const BSPathingNode& node = spPath.pPtr->NodesA[uiNextNodeWithAction];
        bool bFound = node.GetActionAtNode(aspOutAction);
        if (bFound)
        {
            arfOutParameter = static_cast<float>(uiNextNodeWithAction);
            arOutLocation = node.Location;
        }
        return bFound;
    }
    return false;
}
}   // namespace f4m_142506a20

// @f4 0x142506c50
// MovementAgentPathFollowerStandard::GetCurrentPathDirection   movementagentpathfollowerstandard.cpp:3083
namespace f4m_142506c60 {
// The agent that owns the path follower; slot 3 writes its current position.
struct MovementAgent {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void GetPosition(__m128* position);
};

struct MovementPath {
    char unknown00[0xa0];
    int32_t pointCount;  // A0
};

struct MovementParameters {
    char unknown00[0xc0];
    float speed;  // C0
};

// A 16-byte aligned point (x, y, z, w).
struct PathPoint {
    float x, y, z, w;
};

// The offset between two points, as a 16-byte vector.
struct PathOffset {
    __m128 v;
};

inline PathOffset operator-(const PathPoint& a, const __m128& b)
{
    PathOffset result = { _mm_sub_ps(_mm_load_ps(&a.x), b) };
    return result;
}

// States 1-4, 6-8, 13 and 15-17 follow a path.
inline bool IsFollowingState(uint32_t state)
{
    return state == 1 || state == 2 || state == 3 || state == 4 || state == 6 || state == 7 || state == 8 ||
           state == 13 || state == 15 || state == 16 || state == 17;
}

// Follow the path from `start` towards `target`.
bool PathFollowerStateFollowPathToParameter_ComputeCurrentPathDirection(MovementPath* path, const PathOffset* offset, float speed, float radius, const PathPoint* target, void* result);

// The path-following interface of MovementAgentPathFollowerStandard (it sits 0x18 bytes into the object).
struct MovementAgentPathFollowerStandard {
    void* vftable;                   // 000
    char unknown008[0x150];
    PathPoint target;                // 158
    float radius;                    // 168
    char unknown16c[0x14];
    uint32_t state;                  // 180
    MovementParameters* parameters;  // 188
    MovementPath* path;              // 190

    bool MovementAgentPathFollowerStandard_GetCurrentPathDirection(void* result);
};

// src: RTTI - MovementAgentPathFollowerStandard, virtual function slot 26.
bool MovementAgentPathFollowerStandard::MovementAgentPathFollowerStandard_GetCurrentPathDirection(void* result)
{
    if (!IsFollowingState(state))
    {
        return false;
    }
    if (path == NULL || path->pointCount == 0)
    {
        return false;
    }
    MovementAgent* agent = *reinterpret_cast<MovementAgent**>(reinterpret_cast<char*>(this) - 0x18);
    __m128 position;
    agent->GetPosition(&position);
    float speed = parameters->speed;
    PathOffset offset = target - position;
    return PathFollowerStateFollowPathToParameter_ComputeCurrentPathDirection(path, &offset, speed, radius, &target, result);
}
}   // namespace f4m_142506c60

// @f4 0x142506d00
// MovementAgentPathFollowerStandard::GetNumNodesRemaining   movementagentpathfollowerstandard.cpp:3097
namespace f4m_142506d10 {
struct PathPoints
{
    uint8_t unk00[0xa0];
    uint32_t count;  // A0
};

struct PathFollower
{
    uint8_t unk00[0x168];
    float progress;  // 168
    uint8_t unk16C[0x190 - 0x16c];
    PathPoints* path;  // 190

    int32_t MovementAgentPathFollowerStandard_GetNumNodesRemaining() const;
};

// Returns how many points of the path are left after the current one, or -1 without a path.
int32_t PathFollower::MovementAgentPathFollowerStandard_GetNumNodesRemaining() const
{
    int32_t result = -1;
    if (path)
    {
        uint32_t current = static_cast<uint32_t>(progress);
        result = path->count - current - 1;
    }
    return result;
}
}   // namespace f4m_142506d10

// @f4 0x142506e70
// MovementAgentPathFollowerStandard::IsPathFollowerTurningInPlace   movementagentpathfollowerstandard.cpp:3139
namespace f4m_142506e80 {
extern char IMovementQueryState_TypeString;

class BSPathingFaceTarget
{
public:
    bool HasFaceTarget() const;
};

struct FaceTargetHolder_142506e80
{
    virtual ~FaceTargetHolder_142506e80();
    virtual BSPathingFaceTarget* Get();
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void v08();
    virtual void v10();
    virtual FaceTargetHolder_142506e80* GetData(const void* key);
};

struct MovementController_142506e80;
bool IMovementState_RequestedMoving(MovementController_142506e80* p);

class MovementAgent
{
public:
    virtual ~MovementAgent();
    void* unk08;
    MovementController_142506e80* pController;
};

class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };

class IMovementQueryPathFollowing
{
public:
    enum PATH_FOLLOWER_TURN_IN_PLACE_RESULT { kNone, kOne, kTwo, kThree, kFour };
    virtual ~IMovementQueryPathFollowing();
    virtual void v08() const;
    virtual void v10() const;
    virtual void v18() const;
    virtual bool IsFollowing() const = 0;
    virtual PATH_FOLLOWER_TURN_IN_PLACE_RESULT IsPathFollowerTurningInPlace() const = 0;
};

class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent, public IMovementQueryPathFollowing
{
public:
    virtual bool IsFollowing() const;
    virtual PATH_FOLLOWER_TURN_IN_PLACE_RESULT IsPathFollowerTurningInPlace() const;
    char pad30[0x198 - 0x30];
    IMovementControllerRegisterInterface* pRegisterInterface;
    char pad1a0[8];
    int eState;
};

// src: PC_PDB_2019 0x142506e80
IMovementQueryPathFollowing::PATH_FOLLOWER_TURN_IN_PLACE_RESULT MovementAgentPathFollowerStandard::IsPathFollowerTurningInPlace() const
{
    if (IsFollowing())
    {
        switch (eState)
        {
        case 3:
            return kOne;
        case 7:
            return kThree;
        case 16:
        case 17:
            return kTwo;
        }
    }
    else if (pRegisterInterface)
    {
        FaceTargetHolder_142506e80* h = pRegisterInterface->GetData(&IMovementQueryState_TypeString);
        if (h && h->Get()->HasFaceTarget() && !IMovementState_RequestedMoving(pController))
            return kFour;
    }
    return kNone;
}
}   // namespace f4m_142506e80

// @f4 0x142507140
// MovementAgentPathFollowerStandard::SaveGame   movementagentpathfollowerstandard.cpp:2446
namespace f4m_142507150 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02(__int64, __int64);
};
struct VObject3 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02(__int64, __int64);
};
struct VObject4 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02(__int64, __int64);
};
typedef void (*Callback)(__int64, int);
typedef void (*Callback2)(__int64, __int64);
typedef void (*Callback3)(__int64, float);
typedef void (*Callback4)(__int64, unsigned char);
typedef void (*Callback5)(__int64, __int64, __int64);
typedef int (*Callback6)(__int64);

extern unsigned char DAT_143030cb0[];
void BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);
void CheckEndReachedFunctorMapper_ctor(__int64, __int64, __int64, __int64);
void ICheckEndReachedFunctorMapper_dtor(__int64);
void PathIdleData_Write(__int64, __int64);

void MovementAgentPathFollowerStandard_SaveGame(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 unused1;
        int fourth;
        int unused2;
    } locals;
    ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 0x20))(obj2, (int)(unsigned int)*(int*)((char*)obj + 0x1a8));
    ((Callback2)*(__int64*)((char*)*(__int64*)obj2 + 0x60))(obj2, obj + 432);
    ((Callback2)*(__int64*)((char*)*(__int64*)obj2 + 0x68))(obj2, obj + 440);
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x170));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x174));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x178));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x180));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x184));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x188));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x190));
    __int64 ptr = obj + 56;
    __int64 ptr2 = ptr;
    if (ptr != 0) {
        *(__int64*)ptr;
        ((VObject*)ptr)->Unk_02();
    }
    ((Callback2)*(__int64*)((char*)*(__int64*)obj2 + 0x70))(obj2, (__int64)&ptr2);
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x1e0));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x1e4));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x1e8));
    ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 0x50))(obj2, (int)(unsigned int)*(unsigned char*)((char*)obj + 0x1f8));
    ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 0x20))(obj2, (int)(unsigned int)*(int*)((char*)obj + 0x1ec));
    ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 0x20))(obj2, (int)(unsigned int)*(int*)((char*)obj + 0x1f4));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x150));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x154));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x158));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x15c));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x160));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x164));
    ((Callback4)*(__int64*)((char*)*(__int64*)obj2 + 0x50))(obj2, (unsigned char)(*(__int64*)((char*)obj + 0x1c0) != 0));
    __int64 value = *(__int64*)((char*)obj + 0x1c0);
    if (value != 0) {
        PathIdleData_Write(value, obj2);
    }
    ((Callback2)*(__int64*)((char*)*(__int64*)((char*)obj + 0x128) + 0x10))(obj + 296, obj2);
    ((Callback2)*(__int64*)((char*)*(__int64*)((char*)obj + 0x138) + 0x10))(obj + 312, obj2);
    ((Callback2)*(__int64*)((char*)*(__int64*)((char*)obj + 0x148) + 0x10))(obj + 328, obj2);
    CheckEndReachedFunctorMapper_ctor((__int64)&locals, obj + 296, obj + 312, obj + 328);
    ((Callback5)*(__int64*)((char*)*(__int64*)((char*)obj + 0x50) + 0x10))(obj + 80, obj2, (__int64)&locals);
    __int64 ptr3 = obj + 144;
    __int64 value2 = (__int64)&locals;
    *(__int64*)ptr3;
    ((VObject2*)ptr3)->Unk_02(obj2, value2);
    ((Callback5)*(__int64*)((char*)*(__int64*)((char*)obj + 0x68) + 0x10))(obj + 104, obj2, (__int64)&locals);
    __int64 ptr4 = obj + 208;
    __int64 value3 = (__int64)&locals;
    *(__int64*)ptr4;
    ((VObject3*)ptr4)->Unk_02(obj2, value3);
    __int64 ptr5 = obj + 256;
    __int64 value4 = (__int64)&locals;
    *(__int64*)ptr5;
    ((VObject4*)ptr5)->Unk_02(obj2, value4);
    locals.first = (__int64)DAT_143030cb0;
    if (locals.third != 0) {
        BSScrapArrayAllocator_Deallocate((__int64)&locals.second);
        locals.fourth = 0;
    }
    BSTArrayBase_dtor((__int64)&locals.fourth);
    ICheckEndReachedFunctorMapper_dtor((__int64)&locals);
    __int64 ptr6 = ptr2;
    if (ptr6 != 0) {
        if ((unsigned int)((Callback6)*(__int64*)((char*)*(__int64*)ptr6 + 0x18))(ptr6) == 0) {
            ((Callback)*(__int64*)*(__int64*)ptr6)(ptr6, 1);
        }
    }
}
}   // namespace f4m_142507150

// @f4 0x142507930
// MovementAgentPathFollowerStandard::FinishLoadGame   movementagentpathfollowerstandard.cpp:2578
namespace f4m_142507940 {
extern unsigned char IMovementSelectIdle_TypeString[];

struct PathIdleData_142507940
{
    unsigned char gap00[0xa0];
    void* fieldA0;
    unsigned char gapA8[0xc8];
    void* field170;
    unsigned int field178;
};

struct IdleResult_142507940;

struct IdleResultVtbl_142507940
{
    void* unk00;
    void* unk08;
    bool (*invoke)(IdleResult_142507940*, unsigned int, void*, unsigned int*, void*);
};

struct IdleResult_142507940
{
    IdleResultVtbl_142507940* vtbl;
};

struct RegisterInterface_142507940
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual IdleResult_142507940* getInterface(void* type) = 0;
};

struct StoredIdle_142507940
{
    PathIdleData_142507940* ptr;
};

struct Follower_142507940
{
    unsigned char gap00[0x90];
    void* state90;
    unsigned char gap98[0x100];
    RegisterInterface_142507940* registerInterface;
    unsigned char gap1a0[8];
    unsigned int state;
    unsigned char gap1ac[0x14];
    StoredIdle_142507940 storedIdle;
};

void BSTSmartPointerIntrusiveRefCount_Release(PathIdleData_142507940* idle);
void PathFollowerStateFollowPathToParameter_SetAnimationAtEndOnLoad(void* state, StoredIdle_142507940* idleSlot);

void MovementAgentPathFollowerStandard_FinishLoadGame(Follower_142507940* owner)
{
    RegisterInterface_142507940* reg = owner->registerInterface;
    if (reg == nullptr)
        return;

    if (owner->storedIdle.ptr == nullptr)
        return;

    IdleResult_142507940* result = reg->getInterface(&IMovementSelectIdle_TypeString);
    if (result == nullptr)
        return;

    IdleResultVtbl_142507940* const vtbl = result->vtbl;
    StoredIdle_142507940& stored = owner->storedIdle;
    unsigned int flags = 2;
    if (owner->state == 1)
        flags = 0;

    bool accepted = vtbl->invoke(result, stored.ptr->field178, &stored.ptr->field170, &flags, &stored.ptr->fieldA0);
    if (!accepted)
    {
        PathIdleData_142507940* previous = stored.ptr;
        if (previous != nullptr)
        {
            stored.ptr = nullptr;
            BSTSmartPointerIntrusiveRefCount_Release(previous);
        }
    }

    if (owner->state == 13)
        PathFollowerStateFollowPathToParameter_SetAnimationAtEndOnLoad(&owner->state90, &stored);
}
}   // namespace f4m_142507940

// @f4 0x142507a10
// MovementAgentPathFollowerStandard::GetHandlerAgentType   movementagentpathfollowerstandard.cpp:2993
namespace f4m_142507a20 {
// The record that holds this part at 0x40 (virtual 0x08).
class FUN_142507a20_Outer
{
public:
    virtual void Unk00();
    virtual void Run();
};

struct FUN_142507a20_Inner
{
    void MovementAgentPathFollowerStandard_GetHandlerAgentType();
};

void FUN_142507a20_Inner::MovementAgentPathFollowerStandard_GetHandlerAgentType()
{
    reinterpret_cast<FUN_142507a20_Outer*>(reinterpret_cast<char*>(this) - 0x40)->Run();
}
}   // namespace f4m_142507a20

// @f4 0x142507a30
// MovementAgentPathFollowerStandard::UpdateSmallDelta   movementagentpathfollowerstandard.cpp:3015
namespace f4m_142507a40 {

// src: reasoned 0x142507a40 - the update delta for the small-delta path follower tick.
extern float DAT_142c4b1b8;

struct MovementHandlerUpdateDataSmallDelta;

struct MovementHandlerOutputDataSmallDelta
{
    unsigned int unk00;                             // +0x00
};

struct MovementHandlerAgentUpdateDataSmallDelta
{
    MovementHandlerUpdateDataSmallDelta& rUpdateData;       // +0x00
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;  // +0x08
};

struct MovementHandlerUpdateDataSmallDelta
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2C;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3C;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4C;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5C;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6C;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7C;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8C;
    float fUnk90;                       // +0x90
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9C;
    unsigned int unkA0;
    unsigned int unkA4;
    unsigned int unkA8;
    bool bUnkAC;                        // +0xac
    unsigned char unkAD[3];             // +0xad
    float fUnkB0;                       // +0xb0
    unsigned int unkB4;
    unsigned int unkB8;
    unsigned int unkBC;
    unsigned int unkC0;
    unsigned int unkC4;
    unsigned int unkC8;
    float fUnkCC;                       // +0xcc
    unsigned int unkD0;
    unsigned int unkD4;
    float fUnkD8;                       // +0xd8
    float fUnkDC;                       // +0xdc
};

struct RotationQueryResult
{
    unsigned int unk00;     // +0x00
    unsigned int unk04;     // +0x04
    float fRotation;        // +0x08
    unsigned int unk0C;     // +0x0c
};

struct MovementController
{
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void fn20();
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void QueryRotation(RotationQueryResult* apResult);
};

struct MovementPathUpdater
{
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void fn20();
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual bool ComputeRotationSpeed(float afSpeed, float afRotation, float afDC, float afCC, float afD8, float afB0, float* apResult);
};

struct MovementAgentUpdateContext
{
    MovementController* pController;        // +0x00
    unsigned int unk08;                     // +0x08
    unsigned int unk10;                     // +0x10
    MovementPathUpdater Updater;            // +0x18
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    virtual void fn08();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);
};

class MovementAgentPathFollowerStandard : public MovementAgent
{
public:
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);
};

// src: PC_PDB_2019 0x142507a40
void MovementAgentPathFollowerStandard::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData)
{
    float result = 0.0f;
    RotationQueryResult queryResult;

    MovementAgentUpdateContext* context = (MovementAgentUpdateContext*)((char*)this - 0x30);
    context->pController->QueryRotation(&queryResult);

    if (arUpdateData.rUpdateData.bUnkAC && arUpdateData.rUpdateData.fUnk90 >= DAT_142c4b1b8)
    {
        MovementPathUpdater* updater = (MovementPathUpdater*)((char*)this - 0x18);
        if (updater->ComputeRotationSpeed(arUpdateData.rUpdateData.fUnk90, queryResult.fRotation,
                                          arUpdateData.rUpdateData.fUnkDC, arUpdateData.rUpdateData.fUnkCC,
                                          arUpdateData.rUpdateData.fUnkD8, arUpdateData.rUpdateData.fUnkB0,
                                          &result))
        {
            if (!(result >= arUpdateData.rUpdateData.fUnk90))
            {
                arUpdateData.rUpdateData.fUnk90 = result > DAT_142c4b1b8 ? result : DAT_142c4b1b8;
            }
        }
    }
}
}   // namespace f4m_142507a40

// @f4 0x142507b10
// MovementAgentPathFollowerStandard::UpdateLargeDelta   movementagentpathfollowerstandard.cpp:3033
namespace f4m_142507b20 {
class MovementAgentPathFollowerStandard;

void MovementAgentPathFollowerStandard_UpdateLargeDelta_2(MovementAgentPathFollowerStandard*)
{
}
}   // namespace f4m_142507b20

// @f4 0x142507b20
// MovementAgentPathFollowerStandard::RecalculateNextActionNode   movementagentpathfollowerstandard.cpp:3219
namespace f4m_142507b30 {
class MovementAgentPathFollowerStandard;

// src: reasoned layout from this function: the followed path (its node count at +0xA0)
struct StandardFollowedPath {
    uint8_t unk00[0xa0];
    uint32_t nodeCount;  // A0
};

// src: reasoned layout: the path's speed source (slot 1 gives the current speed)
class StandardPathSpeed {
public:
    virtual void Slot00();
    virtual float GetSpeed();  // slot 1
};

// src: reasoned layout: the follower's path data (its speed source at +0x100)
struct StandardPathData {
    uint8_t unk000[0x100];
    StandardPathSpeed* speed;  // 100
};

float MovementAgentPathFollowerStandard_GetCurrentNormalizedSpeedAtGoal(MovementAgentPathFollowerStandard* follower);  // the speed at the end of the path
void MovementAgentPathFollowerStandard_SetNextActionParameter(MovementAgentPathFollowerStandard* follower);   // moves the follower to its current node

// src: RTTI (MovementAgentPathFollowerStandard, its base at +0x28); fields from this function
struct PathFollowerStandardPartView {
    uint8_t unk000[0x188];
    StandardPathData* pathData;    // 188
    StandardFollowedPath* path;    // 190
    uint8_t unk198[0x1c0 - 0x198];
    float speed;                   // 1C0
    uint32_t currentNode;          // 1C4
    uint8_t unk1C8[8];
    bool speedValid;               // 1D0
};

// src: RTTI (slot 28 of MovementAgentPathFollowerStandard's vtable for its base at +0x28); the function's name is not
// known. Jumps to the node for the given position, then takes the speed from the path (or the end speed on the last
// node).
void MovementAgentPathFollowerStandard_RecalculateNextActionNode(PathFollowerStandardPartView* part, float position)
{
    if (part->path->nodeCount == 0) {
        return;
    }
    MovementAgentPathFollowerStandard* follower = reinterpret_cast<MovementAgentPathFollowerStandard*>(reinterpret_cast<char*>(part) - 0x28);
    part->currentNode = static_cast<uint32_t>(position);
    MovementAgentPathFollowerStandard_SetNextActionParameter(follower);
    float speed;
    if (part->path && part->currentNode < part->path->nodeCount - 1) {
        speed = part->pathData->speed->GetSpeed();
    } else {
        speed = MovementAgentPathFollowerStandard_GetCurrentNormalizedSpeedAtGoal(follower);
    }
    part->speed = speed;
    part->speedValid = true;
}
}   // namespace f4m_142507b30

// @f4 0x142507bb0
// MovementAgentPathFollowerStandard::StartRotatingTowardsGoal   movementagentpathfollowerstandard.cpp:853
namespace f4m_142507bc0 {
struct Vec3 { float x, y, z; };
extern Vec3 NiPoint3_INFINITY_POINT3;
struct Params { unsigned int state; Vec3 dir; float offset; float minA; float minB; };
struct Sub { void PathFollowerStateTurnToAngle_Init(Params*); };
struct Obj {
    char pad[0x68]; Sub sub; char pad2[0x1a8 - 0x69]; unsigned int mode; char pad3[0x2c]; Sub* active;
    void MovementAgentPathFollowerStandard_GetCurrentGoalFaceTarget(Params*);
    void MovementAgentPathFollowerStandard_StartRotatingTowardsGoal();
};
void Obj::MovementAgentPathFollowerStandard_StartRotatingTowardsGoal() {
    Params p;
    p.state = 0;
    p.dir.x = NiPoint3_INFINITY_POINT3.x;
    p.dir.y = NiPoint3_INFINITY_POINT3.y;
    p.dir.z = NiPoint3_INFINITY_POINT3.z;
    p.offset = 0.0f;
    p.minA = 3.402823466e+38f;
    p.minB = 3.402823466e+38f;
    MovementAgentPathFollowerStandard_GetCurrentGoalFaceTarget(&p);
    sub.PathFollowerStateTurnToAngle_Init(&p);
    active = &sub;
    mode = 7;
}
}   // namespace f4m_142507bc0

// @f4 0x142507d90
// MovementAgentPathFollowerStandard::StartMovingTowardsIdlePoint   movementagentpathfollowerstandard.cpp:1036
namespace f4m_142507da0 {
struct Block_142507da0 {
    uint8_t unk00[0x40];
};

struct Object_142507da0 {
    uint8_t unk00[0x90];
    uint8_t embedded90[0x38];
    uint8_t unkC8[0x60];
    uint8_t unk128[8];
    float unk130;
    uint8_t unk134[0x74];
    uint32_t unk1a8;
    uint8_t unk1ac[0x2c];
    void* unk1d8;
    uint8_t unk1e0[4];
    float unk1e4;
    float unk1e8;
    uint8_t unk1ec[0xc];
    uint8_t unk1f8;
};

void PathFollowerStateFollowPathToParameter_Init(void* target, void* arg, void* source, float scale, uint8_t flag, float value, void* output, uint8_t extra);

void MovementAgentPathFollowerStandard_StartMovingTowardsIdlePoint(Object_142507da0* self, void* arg, uint8_t extra)
{
    self->unk130 = self->unk1e4;
    PathFollowerStateFollowPathToParameter_Init(self->embedded90, arg, (uint8_t*)self + 0x1c0, self->unk1e8, self->unk1f8, self->unk1e4, self->unk128, extra);
    self->unk1d8 = self->embedded90;
    self->unk1a8 = 0xd;
}
}   // namespace f4m_142507da0

// @f4 0x142508030
// MovementAgentPathFollowerStandard::StartLoadedPathCompleteState   movementagentpathfollowerstandard.cpp:826
namespace f4m_142508040 {
struct Object;
struct Type1_1b0;

struct Memberd0_Object
{
	char data[0x78];
};

struct Member148_Object
{
	char data[0x28];
};

struct Member170_Object
{
	char data[0x38];
};

struct Object
{
	char pad00[0xd0];
	Memberd0_Object kd0;
	Member148_Object k148;
	Member170_Object k170;
	unsigned int u1a8;
	char pad1ac[0x4];
	Type1_1b0* p1b0;
	char pad1b8[0x20];
	void* p1d8;
};

struct Type1_1b0
{
	char pad00[0x90];
	float f90;
};

unsigned __int64 PathFollowerStateKeepLastDirection_Init(void*, void*, float, void*);

void MovementAgentPathFollowerStandard_StartLoadedPathCompleteState(Object* apThis)
{
	Type1_1b0* v0 = apThis->p1b0;
	unsigned __int64 r0 = PathFollowerStateKeepLastDirection_Init(&apThis->kd0, &apThis->k170, apThis->p1b0->f90, &apThis->k148);
	unsigned __int64 v1 = r0;
	apThis->p1d8 = &apThis->kd0;
	apThis->u1a8 = 0xa;
}
}   // namespace f4m_142508040

// @f4 0x142508090
// MovementAgentPathFollowerStandard::StartWaitingForFullStopState   movementagentpathfollowerstandard.cpp:839
namespace f4m_1425080a0 {
struct Object;

struct Memberd0_Object
{
	char data[0x78];
};

struct Member148_Object
{
	char data[0x28];
};

struct Member170_Object
{
	char data[0x38];
};

struct Object
{
	char pad00[0xd0];
	Memberd0_Object kd0;
	Member148_Object k148;
	Member170_Object k170;
	unsigned int u1a8;
	char pad1ac[0x2c];
	void* p1d8;
};

unsigned __int64 PathFollowerStateKeepLastDirection_Init(void*, void*, float, void*);

void MovementAgentPathFollowerStandard_StartWaitingForFullStopState(Object* apThis)
{
	unsigned __int64 r0 = PathFollowerStateKeepLastDirection_Init(&apThis->kd0, &apThis->k170, 0.0f, &apThis->k148);
	unsigned __int64 v0 = r0;
	apThis->p1d8 = &apThis->kd0;
	apThis->u1a8 = 8;
}
}   // namespace f4m_1425080a0

// @f4 0x1425080e0
// MovementAgentPathFollowerStandard::StartPlayStartIdleState   movementagentpathfollowerstandard.cpp:865
namespace f4m_1425080f0 {
// Reference-counted interface: slot 2 adds a reference, slot 3 drops one and returns the count left.
struct RefCountedInterface
{
    virtual ~RefCountedInterface();
    virtual void Unk01();
    virtual void AddRef();
    virtual int Release();
};

// Holder for a counted reference, released by hand.
struct InterfacePtr
{
    RefCountedInterface* object;

    void Reset()
    {
        RefCountedInterface* current = object;
        if (current && current->Release() == 0)
            delete current;
    }
};

struct Track;
struct Range;
struct Source;

void PathFollowerStatePlayIdle_Init(Track* track, Source* source, Range* range, const InterfacePtr& owner);

struct Controller
{
    // The reference-counted interface lives at +0x38.
    RefCountedInterface* AsInterface()
    {
        uint8_t* base = reinterpret_cast<uint8_t*>(this);
        if (base)
            base += 0x38;
        return reinterpret_cast<RefCountedInterface*>(base);
    }
    Track* GetTrack() { return reinterpret_cast<Track*>(reinterpret_cast<uint8_t*>(this) + 0x50); }
    Range* GetRange() { return reinterpret_cast<Range*>(reinterpret_cast<uint8_t*>(this) + 0x1c0); }
    uint32_t& State() { return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x1a8); }
    Track*& ActiveTrack() { return *reinterpret_cast<Track**>(reinterpret_cast<uint8_t*>(this) + 0x1d8); }

    void MovementAgentPathFollowerStandard_StartPlayStartIdleState(Source* source);
};

// Passes the member at +0x50, the source and the range at +0x1c0 to PathFollowerStatePlayIdle_Init while holding a
// reference to this object, then records that member as active and sets the state to 2.
void Controller::MovementAgentPathFollowerStandard_StartPlayStartIdleState(Source* source)
{
    InterfacePtr self;
    self.object = AsInterface();
    if (self.object)
        self.object->AddRef();
    Track* track = GetTrack();
    PathFollowerStatePlayIdle_Init(track, source, GetRange(), self);
    ActiveTrack() = track;
    State() = 2;
    self.Reset();
}
}   // namespace f4m_1425080f0

// @f4 0x142508a80
// MovementAgentPathFollowerStandard::StartPathInterruptedState   movementagentpathfollowerstandard.cpp:1107
namespace f4m_142508a90 {
struct Component;
struct VectorParameters;
struct ComponentContext;

void PathFollowerStateKeepLastDirection_Init(Component* component, const VectorParameters* vector, float initialValue,
                   ComponentContext* context);

struct ComponentOwner
{
    void MovementAgentPathFollowerStandard_StartPathInterruptedState();

    template<class T>
    T& FieldAt(size_t offset)
    {
        return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset);
    }
};

void ComponentOwner::MovementAgentPathFollowerStandard_StartPathInterruptedState()
{
    const size_t componentOffset = 0xd0;
    const size_t contextOffset = 0x148;
    const size_t vectorOffset = 0x170;
    const size_t modeOffset = 0x1a8;
    const size_t activeComponentOffset = 0x1d8;

    Component& component = FieldAt<Component>(componentOffset);
    PathFollowerStateKeepLastDirection_Init(&component, &FieldAt<VectorParameters>(vectorOffset), 0.0f,
                  &FieldAt<ComponentContext>(contextOffset));
    FieldAt<Component*>(activeComponentOffset) = &component;
    FieldAt<uint32_t>(modeOffset) = 9;
}
}   // namespace f4m_142508a90

// @f4 0x142508ad0
// MovementAgentPathFollowerStandard::StartWaitForPathUpdateState   movementagentpathfollowerstandard.cpp:1116
namespace f4m_142508ae0 {
struct Object;

struct Memberd0_Object
{
	char data[0x78];
};

struct Member148_Object
{
	char data[0x28];
};

struct Member170_Object
{
	char data[0x38];
};

struct Object
{
	char pad00[0xd0];
	Memberd0_Object kd0;
	Member148_Object k148;
	Member170_Object k170;
	unsigned int u1a8;
	char pad1ac[0x2c];
	void* p1d8;
};

unsigned __int64 PathFollowerStateKeepLastDirection_Init(void*, void*, float, void*);

void MovementAgentPathFollowerStandard_StartWaitForPathUpdateState(Object* apThis)
{
	unsigned __int64 r0 = PathFollowerStateKeepLastDirection_Init(&apThis->kd0, &apThis->k170, 0.0f, &apThis->k148);
	unsigned __int64 v0 = r0;
	apThis->p1d8 = &apThis->kd0;
	apThis->u1a8 = 0xb;
}
}   // namespace f4m_142508ae0

// @f4 0x142508b60
// MovementAgentPathFollowerStandard::StartMovingOnPathAfterRotation   movementagentpathfollowerstandard.cpp:1087
namespace f4m_142508b70 {
extern "C" void PathFollowerStateFollowPathToParameter_Init_2(void* self);

extern "C" void MovementAgentPathFollowerStandard_StartMovingOnPathAfterRotation(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t value = 0xD;
    if (*reinterpret_cast<uint32_t*>(p + 0x1A8) == 0x10) {
        value = 4;
    }
    void* ptr = p + 0x90;
    *reinterpret_cast<uint32_t*>(p + 0x1A8) = value;
    PathFollowerStateFollowPathToParameter_Init_2(ptr);
    *reinterpret_cast<void**>(p + 0x1D8) = ptr;
}
}   // namespace f4m_142508b70

// @f4 0x14250a0f0
// MovementAgentPathFollowerStandard::ShouldRotateAtGoal   movementagentpathfollowerstandard.cpp:2291
namespace f4m_14250a100 {
extern uint8_t IMovementQueryState_TypeString;

struct InterfaceD_14250a100 {
    virtual void unk00();
    virtual void* unk08();
};

struct InterfaceC_14250a100 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual InterfaceD_14250a100* unk18(void* arg);
};

struct InterfaceA_14250a100 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual bool unkc0();
};

struct SubObjectB_14250a100 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool unk50();
};

struct Object_14250a100 {
    uint64_t unk00;                       
    uint64_t unk08;                       
    InterfaceA_14250a100* unk10;          
    uint64_t unk18;                       
    uint64_t unk20;                       
    SubObjectB_14250a100 unk28;           
    uint8_t unk30[0x168];                 
    InterfaceC_14250a100* unk198;         
};

float MovementAgentPathFollowerStandard_GetCurrentNormalizedSpeedAtGoal(Object_14250a100* obj);
bool BSPathingFaceTarget_HasFaceTarget(void* arg);

bool MovementAgentPathFollowerStandard_ShouldRotateAtGoal(Object_14250a100* obj)
{
    if (obj->unk10->unkc0()) {
        InterfaceC_14250a100* holder = obj->unk198;
        InterfaceD_14250a100* item = 0;
        bool flag = holder != 0 && (item = holder->unk18(&IMovementQueryState_TypeString)) != 0 &&
                    BSPathingFaceTarget_HasFaceTarget(item->unk08());
        float value = MovementAgentPathFollowerStandard_GetCurrentNormalizedSpeedAtGoal(obj);
        bool positive = value > 0.0f;
        if (obj->unk28.unk50() && !positive && !flag)
            return true;
        return false;
    }
    return false;
}
}   // namespace f4m_14250a100

// @f4 0x14250a6d0
// MovementAgentPathFollowerStandard::GetCurrentNormalizedSpeedAtGoal   movementagentpathfollowerstandard.cpp:2808
namespace f4m_14250a6e0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount {};

class BSPathingNode {
public:
    bool IsTeleportDoorNode() const;

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
};

class BSPathingSolution {
public:
    BSPathingNode* GetLastNode() {
        const uint32_t uiSize = NodeArray.size;
        return uiSize ? &NodeArray[uiSize - 1] : nullptr;
    }

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    uint32_t uiUnknown80;
    uint32_t uiUnknown84;
    uint32_t uiUnknown88;
    uint32_t uiUnknown8C;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> NodeArray;
    uint32_t uiUnknownA8;
    bool bUnknownAC;
};

class BSPathingRequest {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    float fUnknown90;
};

class MovementAgentPathFollowerStandard {
public:
    enum PATH_FOLLOWER_STATE {
    };

    virtual void VirtualSlot00();

    static bool IsStateWithGoalSpeed(PATH_FOLLOWER_STATE aeState) {
        return aeState == 1 || aeState == 2 || aeState == 3 || aeState == 4 || aeState == 6 || aeState == 7 ||
               aeState == 8 || aeState == 13 || aeState == 15 || aeState == 16 || aeState == 17;
    }

private:
    float GetCurrentNormalizedSpeedAtGoal() const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    float fLastParameter;
    unsigned int MyID;
    void* pRegisterInterface;
    void* Lock;
    PATH_FOLLOWER_STATE eState;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
};

// src: PC_PDB_2019 0x14250a6e0
float MovementAgentPathFollowerStandard::GetCurrentNormalizedSpeedAtGoal() const {
    if (IsStateWithGoalSpeed(eState) && spPath && spPath->NodeArray.size != 0) {
        BSPathingNode* pLastNode = spPath->GetLastNode();
        if (pLastNode && (spPath->bUnknownAC || spPath->uiUnknown8C != spPath->uiUnknown80 - 1 ||
                          pLastNode->IsTeleportDoorNode())) {
            return 0.0f;
        }
        return spRequest->fUnknown90;
    }
    return 0.0f;
}
}   // namespace f4m_14250a6e0

// @f4 0x14250a930
// MovementAgentPathFollowerStandard::PlayActionAtNode   movementagentpathfollowerstandard.cpp:2936
namespace f4m_14250a940 {
// src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155
template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSPathingSolution;
class IMovementState;
class IMovementMessageInterface;

// src: PDB 1.10.155
struct IPathFollowerAction
{
    void** __vftable;               // 0x00
};

class MovementMessage;
struct PathFollowerStateUpdateData;

// src: PDB 1.10.155
class BSPathingNode
{
public:
    char pad_0x00[0x10];
    const void* pNavMesh;           // 0x10
    char pad_0x18[0x10];
    unsigned __int16 usTriangle;    // 0x28
    char pad_0x2a[0x1e];

    bool GetActionAtNode(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& arMessage) const;
};

// src: PDB 1.10.155
struct BSPathingSolution
{
    void** __vftable;               // 0x00
    char pad_0x08[0x88];
    BSPathingNode* pBuffer;         // 0x90
    unsigned __int64 capacity;      // 0x98
    unsigned int iSize;             // 0xa0
};

// src: PDB 1.10.155
class MovementMessage
{
public:
    void** __vftable;               // 0x00
    long uiRefCount;                // 0x08
};

// src: PDB 1.10.155
struct PathFollowerActionExecuteData
{
    float fNextParameter;           // 0x00
};

// src: PDB 1.10.155
class IMovementInterface
{
public:
    virtual ~IMovementInterface() = 0;                                          // 00
};

// src: PDB 1.10.155
class IMovementState : public IMovementInterface
{
public:
    virtual unsigned int DoGetNumericID() const = 0;                             // 01
    virtual void DoGetPathingLocation(BSPathingLocation& arPathingLocation) = 0; // 02
};

// src: PDB 1.10.155
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface() = 0;                        // 00
    virtual bool RegisterInterface(const BSFixedString* acsTypeString, IMovementInterface* apInterface) = 0; // 01
    virtual IMovementInterface* GetInterface(const BSFixedString* acsTypeString) = 0; // 02
    virtual IMovementMessageInterface* GetInterface_2(const BSFixedString* acsTypeString) = 0; // 03
};

// src: PDB 1.10.155
class IMovementMessageInterface : public IMovementInterface
{
public:
    virtual void UnusedSlot() = 0;                                              // 01
    virtual void SendMessage(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& arMessage) = 0; // 02
};

// src: PDB 1.10.155
class MovementAgentPathFollowerStandard
{
public:
    char pad_0x00[0x10];
    IMovementState* pMovementState;                             // 0x10
    char pad_0x18[0x178];
    float fLastParameter;                                       // 0x190
    IMovementControllerRegisterInterface* pRegisterInterface;   // 0x198
    char pad_0x1a0[0x18];
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath; // 0x1b8

    void PlayActionAtNode(const PathFollowerStateUpdateData& arUpdateData, unsigned int auiNodeIndex);
};

extern unsigned char IMovementMessageInterface_TypeString[]; // IMovementMessageInterface::TypeString
extern void BSPathingLocation_ctor(BSPathingLocation* self);   // BSPathingLocation::BSPathingLocation
extern void BSPathingLocation_dtor(BSPathingLocation* self);   // BSPathingLocation::~BSPathingLocation

// MovementAgentPathFollowerStandard::PlayActionAtNode  // src: PC_PDB_2019 0x14250a940
void MovementAgentPathFollowerStandard::PlayActionAtNode(const PathFollowerStateUpdateData& arUpdateData,
                                                         unsigned int auiNodeIndex)
{
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spactionAtNode;
    spactionAtNode.pPtr = nullptr;

    {
        BSPathingLocation location;
        BSPathingLocation_ctor(&location);
        PathFollowerActionExecuteData executeData;

        pMovementState->DoGetPathingLocation(location);

        BSPathingNode* const pBufferLocal = spPath.pPtr->pBuffer;
        (void)pBufferLocal;
        if (pBufferLocal[auiNodeIndex].GetActionAtNode(spactionAtNode)) {
            if (spPath.pPtr->pBuffer[auiNodeIndex].pNavMesh == location.pNavMesh ||
                (spPath.pPtr->pBuffer[auiNodeIndex].usTriangle == 0xffff && location.usTriangle == 0xffff)) {
                IMovementControllerRegisterInterface* pRegisterInterface = this->pRegisterInterface;
                if (pRegisterInterface != nullptr) {
                    IMovementMessageInterface* pInterface = pRegisterInterface->GetInterface_2(
                        (const BSFixedString*)IMovementMessageInterface_TypeString);
                    if (pInterface != nullptr) {
                        IPathFollowerAction* pAction = (IPathFollowerAction*)((void*(__fastcall*)(MovementMessage*))
                            spactionAtNode.pPtr->__vftable[6])(spactionAtNode.pPtr);
                        if (pAction != nullptr) {
                            void** pActionVtable = pAction->__vftable;
                            executeData.fNextParameter = 0.0f;
                            if (((bool(__fastcall*)(IPathFollowerAction*, const PathFollowerStateUpdateData&,
                                                    PathFollowerActionExecuteData*))pActionVtable[3])(
                                    pAction, arUpdateData, &executeData)) {
                                BSPathingSolution* pPath = spPath.pPtr;
                                fLastParameter = executeData.fNextParameter;
                                float maxParameter = (float)(pPath->iSize - 1);
                                if (executeData.fNextParameter > maxParameter)
                                    fLastParameter = maxParameter;
                            }
                        }
                        pInterface->SendMessage(spactionAtNode);
                    }
                }
            }
        }
        BSPathingLocation_dtor(&location);
    }

    MovementMessage* pMessage = spactionAtNode.pPtr;
    if (pMessage != nullptr && _InterlockedDecrement(&pMessage->uiRefCount) == 0)
        ((void(__fastcall*)(MovementMessage*, int))pMessage->__vftable[0])(pMessage, 1);
}
}   // namespace f4m_14250a940

// @f4 0x14250aac0
// MovementAgentPathFollowerStandard::OnPlayIdleResult   movementagentpathfollowerstandard.cpp:2985
namespace f4m_14250aad0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void PathFollowerStatePlayIdle_OnPlayIdleResult(void*);

void MovementAgentPathFollowerStandard_OnPlayIdleResult(Object* apArg1)
{
    PathFollowerStatePlayIdle_OnPlayIdleResult(&apArg1->m18);
}
}   // namespace f4m_14250aad0

// @f4 0x14250aad0
// MovementAgentPathFollowerStandard::SelectIdleResultIncRef   movementagentpathfollowerstandard.cpp:2595
namespace f4m_14250aae0 {
// The counted object's header sits at a fixed distance before the part this sees.
struct RefCounted {
    long     count;    // 0x00
    uint32_t unk04;    // 0x04
    uint64_t unk08;    // 0x08
    uint64_t unk10;    // 0x10
    uint64_t unk18;    // 0x18
    uint64_t unk20;    // 0x20
    uint64_t unk28;    // 0x28
    uint8_t  owner;    // 0x30
};

void MovementAgentPathFollowerStandard_SelectIdleResultIncRef(uint8_t* ownerTail)
{
    RefCounted* object = (RefCounted*)(ownerTail - 0x30);
    _InterlockedIncrement(&object->count);
}
}   // namespace f4m_14250aae0

// @f4 0x14250aae0
// MovementAgentPathFollowerStandard::SelectIdleResultDecRef   movementagentpathfollowerstandard.cpp:2602
namespace f4m_14250aaf0 {
typedef volatile long atomic_long;
extern "C" long _InterlockedDecrement(atomic_long* target);

// src: RTTI
struct MovementAgentPathFollowerStandard {
    // Virtual slot 3: atomically decrement a counter in the enclosing object.
    long MovementAgentPathFollowerStandard_SelectIdleResultDecRef();
};

long MovementAgentPathFollowerStandard::MovementAgentPathFollowerStandard_SelectIdleResultDecRef() {
    return _InterlockedDecrement((atomic_long*)((char*)this - 0x30));
}
}   // namespace f4m_14250aaf0

// @f4 0x14250ab00
// MovementAgentPathFollowerStandard::IsUsingDetailedPath   movementagentpathfollowerstandard.cpp:1461
namespace f4m_14250ab10 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct UnknownData
{
    uint8_t unknown000[0xa0];
    uint32_t unknown0a0;
};

struct MovementAgentPathFollowerStandard
{
    uint8_t unknown000[0x1a8];
    uint32_t unknown1a8;
    uint8_t unknown1ac[0x0c];
    UnknownData* unknown1b8;
};

bool MovementAgentPathFollowerStandard_IsUsingDetailedPath(const MovementAgentPathFollowerStandard* agent)
{
    uint32_t state = agent->unknown1a8;
    if (state == 1 || state == 2 || state == 3 || state == 4 ||
        state == 6 || state == 7 || state == 8 || state == 13 ||
        state == 15 || state == 16 || state == 17)
    {
        if (agent->unknown1b8 != NULL && agent->unknown1b8->unknown0a0 != 0)
            return true;
    }
    return false;
}
}   // namespace f4m_14250ab10

// @f4 0x14250ab40
// MovementAgentPathFollowerStandard::GetCurrentGoalFaceTarget   movementagentpathfollowerstandard.cpp:1572
namespace f4m_14250ab50 {
class NiAVObject;

// Face target of a pathing goal.
struct BSPathingFaceTarget {
    enum FACE_TARGET_TYPE {
        FACE_TARGET_NONE = 0,
        FACE_TARGET_ANGLE = 1
    };

    FACE_TARGET_TYPE eType;  // +0x00
    NiPoint3 Point;          // +0x04
    float fAngle;            // +0x10
    float fAngleToleranceCCW;  // +0x14
    float fAngleToleranceCW;   // +0x18
};

// Interface that reports a heading for a teleport door.
class IPathingDoorHeading {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual bool GetDoorHeading(float& arHeading) const;  // +0x60
};

struct BSPathingDoorData {
    uint64_t unk0;
    uint64_t unk8;
    IPathingDoorHeading* pDoor;  // +0x10
};

// One node of a path (0x48 bytes).
class BSPathingNode {
public:
    bool IsTeleportDoorNode() const;

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    BSPathingDoorData* pDoorData;  // +0x30
    NiPoint3 Direction;            // +0x38
    uint32_t unk44;
};

class BSPathingSolution {
public:
    const BSPathingNode* GetLastNode() const {
        if (uiNodeCount == 0) {
            return 0;
        }
        return &pNodes[uiNodeCount - 1];
    }

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint32_t uiSegmentCount;    // +0x80
    uint32_t unk84;
    uint32_t unk88;
    uint32_t uiCurrentSegment;  // +0x8c
    BSPathingNode* pNodes;      // +0x90
    uint32_t uiNodeCapacity;    // +0x98
    uint32_t unk9c;
    uint32_t uiNodeCount;       // +0xa0
    uint32_t unka4;
    uint32_t unka8;
    bool bComplete;             // +0xac
};

class BSPathingGoal {
public:
    void ExtractFaceTarget(BSPathingFaceTarget& arOutFaceTarget) const;
};

class BSPathingRequest {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    BSPathingGoal Goal;      // +0x48
    uint8_t unk49;
    uint8_t unk4a;
    uint8_t unk4b;
    uint32_t unk4c;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint8_t unk80;
    uint8_t unk81;
    uint8_t unk82;
    uint8_t ucGoalFlags;     // +0x83
};

namespace MovementUtils {
    float ComputeHeadingFromVector(const NiPoint3& arVector);
}

extern float DAT_1438a60a8;
extern float DEG_TO_RAD;
extern NiPoint3 NiPoint3_ZERO;

class MovementAgentPathFollowerStandard {
public:
    enum PATH_FOLLOWER_STATE {
        STATE_0 = 0
    };

    bool GetCurrentGoalFaceTarget(BSPathingFaceTarget& arOutFaceTarget) const;

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    PATH_FOLLOWER_STATE eState;   // +0x1a8
    BSPathingRequest* spRequest;  // +0x1b0
    BSPathingSolution* spPath;    // +0x1b8
};

// src: PC_PDB_2019 0x14250ab50
bool MovementAgentPathFollowerStandard::GetCurrentGoalFaceTarget(BSPathingFaceTarget& arOutFaceTarget) const
{
    if (eState == 1 || eState == 2 || eState == 3 || eState == 4 || eState == 6 || eState == 7 || eState == 8 ||
        eState == 13 || eState == 15 || eState == 16 || eState == 17) {
        if (spPath && spPath->uiNodeCount != 0) {
            const BSPathingNode* pNode = spPath->GetLastNode();
            if (pNode && (spPath->bComplete ||
                          (spPath->uiCurrentSegment != spPath->uiSegmentCount - 1 && pNode->IsTeleportDoorNode()))) {
                arOutFaceTarget.eType = BSPathingFaceTarget::FACE_TARGET_ANGLE;
                if (pNode->IsTeleportDoorNode() && pNode->pDoorData &&
                    pNode->pDoorData->pDoor->GetDoorHeading(arOutFaceTarget.fAngle)) {
                    arOutFaceTarget.fAngle += 3.1415927f;
                } else {
                    arOutFaceTarget.fAngle = MovementUtils::ComputeHeadingFromVector(pNode->Direction);
                }
                arOutFaceTarget.fAngleToleranceCCW = arOutFaceTarget.fAngleToleranceCW = DEG_TO_RAD * DAT_1438a60a8;
                arOutFaceTarget.Point.x = NiPoint3_ZERO.x;
                arOutFaceTarget.Point.y = NiPoint3_ZERO.y;
                arOutFaceTarget.Point.z = NiPoint3_ZERO.z;
                return true;
            }
        }
    }

    if (spRequest && (spRequest->ucGoalFlags & 0xc)) {
        spRequest->Goal.ExtractFaceTarget(arOutFaceTarget);
        return true;
    }
    return false;
}
}   // namespace f4m_14250ab50

// @f4 0x14250ace0
// MovementAgentPathFollowerStandard::SetNextActionParameter   movementagentpathfollowerstandard.cpp:3040
namespace f4m_14250acf0 {
struct Entry_14250acf0
{
    char pad[0x30];
    void* handle;
    char pad2[0x48 - 0x38];
};

struct List_14250acf0
{
    char pad[0x90];
    Entry_14250acf0* entries;
    char pad2[0xa0 - 0x98];
    uint32_t count;
};

class Obj_14250acf0
{
public:
    void MovementAgentPathFollowerStandard_SetNextActionParameter();

    char pad[0x1b8];
    List_14250acf0* list;
    char pad2[0x1e0 - 0x1c0];
    uint32_t defaultValue;
    float value;
    uint32_t pad3;
    uint32_t index;
};

void Obj_14250acf0::MovementAgentPathFollowerStandard_SetNextActionParameter()
{
    uint32_t found = 0xffffffff;
    uint32_t i = index + 1;
    while (i < list->count && found == 0xffffffff)
    {
        if (*(void**)((char*)list->entries + (uint64_t)i * 0x48 + 0x30))
            found = i;
        ++i;
    }
    index = found;
    if (list && found < list->count - 1)
        value = (float)found;
    else
        *(uint32_t*)&value = defaultValue;
}
}   // namespace f4m_14250acf0

// @f4 0x14250ad70
// MovementAgentPathFollowerStandard::GetNextNodeWithAction   movementagentpathfollowerstandard.cpp:3057
namespace f4m_14250ad80 {
struct Node_14250ad80 {
    char unused0[0x30];
    void* marker;
    char unused38[0x10];
};

// Returns the index of the first path node after `index` that has a marker (+0x30), or -1.
int MovementAgentPathFollowerStandard_GetNextNodeWithAction(const char* follower, uint32_t index)
{
    const char* path = *reinterpret_cast<const char* const*>(follower + 0x1B8);
    uint32_t count = *reinterpret_cast<const uint32_t*>(path + 0xA0);
    int found = -1;
    for (uint32_t i = index + 1; i < count && found == -1; ++i) {
        if ((*reinterpret_cast<const Node_14250ad80* const*>(path + 0x90))[i].marker) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_14250ad80

// @f4 0x14250adc0
// MovementAgentPathFollowerStandard::FlushStoredIdle   movementagentpathfollowerstandard.cpp:3070
namespace f4m_14250add0 {
extern "C" void* IMovementSelectIdle_TypeString;
extern "C" void BSTSmartPointerIntrusiveRefCount_Release(void* self);

struct Cls_14250add0 {
    uint8_t unk00[0x198];
    void* ptr198;
    uint8_t unk1a0[0x20];
    void* ptr1c0;
};

extern "C" void MovementAgentPathFollowerStandard_FlushStoredIdle(Cls_14250add0* self)
{
    void* p = self->ptr198;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void* (__fastcall *Fn18)(void*, void*);
        void* r = reinterpret_cast<Fn18>(vt[3])(p, &IMovementSelectIdle_TypeString);
        if (r != nullptr) {
            void** vt2 = *reinterpret_cast<void***>(r);
            typedef void (__fastcall *Fn28)(void*);
            reinterpret_cast<Fn28>(vt2[5])(r);
        }
    }
    void* q = self->ptr1c0;
    if (q != nullptr) {
        self->ptr1c0 = nullptr;
        BSTSmartPointerIntrusiveRefCount_Release(q);
    }
}
}   // namespace f4m_14250add0

// @f4 0x14250ae20
// MovementAgentPathFollowerStandard::GetDistanceToParameterImpl   movementagentpathfollowerstandard.cpp:1902
namespace f4m_14250ae30 {
// src: PC_PDB_2019 0x14250ae30

class BSPathingSolution {
public:
    char pad00[0xa0];
    uint32_t detailedNodesCount;

    float ComputeDistanceBetweenParameters(float afFrom, float afTo) const;
};

class MovementAgentPathFollowerStandard {
private:
    char pad00[0x190];
    float fLastParameter;
    char pad194[0x14];
    uint32_t eState;
    void* pad1b0;
    BSPathingSolution* spPath;

    bool IsUsingDetailedPath() const {
        uint32_t s = (eState <= 17 ? eState : 0);
        return ((s == 1 || s == 2 || s == 3 || s == 4 || s == 6 ||
                 s == 7 || s == 8 || s == 13 || s == 15 || s == 16 || s == 17) &&
                spPath && spPath->detailedNodesCount != 0);
    }

    bool GetDistanceToParameterImpl(float afParameter, float& arfRetDistance) const;
};

bool MovementAgentPathFollowerStandard::GetDistanceToParameterImpl(float afParameter, float& arfRetDistance) const
{
    if (IsUsingDetailedPath()) {
        if (!(fLastParameter >= afParameter)) {
            arfRetDistance = spPath->ComputeDistanceBetweenParameters(fLastParameter, afParameter);
        } else {
            arfRetDistance = 0.0f;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14250ae30

// @f4 0x14250afd0
// Find<ICheckEndReachedFunctor const *,ArrayEqualFunctor<ICheckEndReachedFunctor const *,ICheckEndReachedFunctor const *>,BSScrapArrayAllocator,ICheckEndReachedFunctor const *>   bstarrayalg.h:197
namespace f4m_14250afe0 {
int32_t Find_f(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_14250afe0

// @f4 0x14250b020
// Find<ICheckEndReachedFunctor const *,BSScrapArrayAllocator,ICheckEndReachedFunctor const *>   bstarrayalg.h:220
namespace f4m_14250b030 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_2(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_14250b030

// @f4 0x14250b090
// BSPathingStreamRead::Read<NiPoint3A>   bspathingstream.h:122
namespace f4m_14250b0a0 {
struct Stream_14250b0a0 {
    virtual void Unused0();
    virtual void Transfer(void* value);
};

// Passes the three 32-bit values of the point through the stream's second virtual function; answers true.
bool BSPathingStreamRead_Read(Stream_14250b0a0* stream, uint32_t* point)
{
    stream->Transfer(point);
    stream->Transfer(point + 1);
    stream->Transfer(point + 2);
    return true;
}
}   // namespace f4m_14250b0a0

// @f4 0x14250b0d0
// BSPathingStreamRead::ReadEnum<enum MovementAgentPathFollowerStandard::CANNED_TURN_STATE>   bspathingstream.h:142
namespace f4m_14250b0e0 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source14250b0e0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum(Source14250b0e0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_14250b0e0

// @f4 0x14250b0f0
// BSPathingStreamRead::ReadEnum<enum MovementAgentPathFollowerStandard::PATH_FOLLOWER_STATE>   bspathingstream.h:142
namespace f4m_14250b100 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source14250b100 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_2(Source14250b100* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_14250b100

// @f4 0x14250b120
// BSPathingStreamWrite::Write<NiPoint3A>   bspathingstream.h:215
namespace f4m_14250b130 {
struct FUN_140281900_Struct
{
    void** vtable;
};

typedef void (*FUN_140281900_VFunc)(void*, float);

extern "C" bool BSPathingStreamWrite_Write(FUN_140281900_Struct* self, float* values)
{
    FUN_140281900_VFunc fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[0]);
    fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[1]);
    fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[2]);
    return true;
}
}   // namespace f4m_14250b130

// @f4 0x14250b180
// AutoRegisterCreator<MovementAgentPathFollowerStandard,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementAgentPathFollowerStandard,BSTCreateFactoryManager<BSFixedSt   bstcreatefactory.h:124
namespace f4m_14250b190 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementAgentPathFollowerStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementAgentPathFollowerStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementAgentPathFollowerStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_14250b190

// @f4 0x14250b1d0
// AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementAgentPat   bstfactory.h:205
namespace f4m_14250b1e0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementAgentPathFollowerStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_14250b1e0

// @f4 0x14250b220
// AutoRegisterMovementAgentCreator<MovementAgentPathFollowerStandard>::AutoRegisterMovementAgentCreator<MovementAgentPathFollowerStandard>   movementagent.h:166
namespace f4m_14250b230 {
// Vtables stored into the object during construction.
extern void* DAT_143030c40;
extern void* DAT_143030c80;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_143030c40;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_143030c80;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_14250b230

// @f4 0x14250b290
// BSScrapArray<ICheckEndReachedFunctor const *>::BSScrapArray<ICheckEndReachedFunctor const *>   bsscraparray.inl:35
namespace f4m_14250b2a0 {
class ICheckEndReachedFunctor;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<ICheckEndReachedFunctor*>: a BSTArray<ICheckEndReachedFunctor*, BSScrapArrayAllocator>.
class ICheckEndReachedFunctorPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    ICheckEndReachedFunctorPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ICheckEndReachedFunctorPtrScrapArray* ICheckEndReachedFunctorPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(ICheckEndReachedFunctor*));
    return this;
}
}   // namespace f4m_14250b2a0

// @f4 0x14250b300
// BSTArray<ICheckEndReachedFunctor const *,BSScrapArrayAllocator>::BSTArray<ICheckEndReachedFunctor const *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_14250b310 {
class ICheckEndReachedFunctor;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<ICheckEndReachedFunctor*, BSScrapArrayAllocator>
class ICheckEndReachedFunctorPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    ICheckEndReachedFunctorPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ICheckEndReachedFunctorPtrScrapBSTArray* ICheckEndReachedFunctorPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(ICheckEndReachedFunctor*));
    return this;
}
}   // namespace f4m_14250b310

// @f4 0x14250b380
// BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:116
namespace f4m_14250b390 {
extern "C" {
    void FUN_14250b390_Callee(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* BSTSmartPointer_ctor(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        
        
        
        
        
        void** vtable = *(void***)value;
        void (*func)(void*) = (void (*)(void*))vtable[2]; 
        func(value);
    }
    return self;
}
}   // namespace f4m_14250b390

// @f4 0x14250b3c0
// `anonymous namespace'::CheckEndReachedFunctorMapper::CheckEndReachedFunctorMapper   movementagentpathfollowerstandard.cpp:2408
namespace f4m_14250b3d0 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" bool BSTArrayBase_InitialReserve(void* self, void* functor, unsigned int count, unsigned int elemSize);
extern "C" unsigned int BSTArrayBase_AddUninitialized(void* self, void* functor, unsigned int count, unsigned int elemSize);
extern "C" char DAT_143030cb0[];
extern "C" char DAT_142c49db8[];

struct Functor {
    void* m_vtable;
    void* m_owner;
    Functor(void* owner, const char* vt) : m_vtable((void*)vt), m_owner(owner) {}
};

struct Mapper {
    char m_data[0x100];

    // src: PC_PDB_2019 0x14250b3d0
    Mapper(const void* apFirst, const void* apSecond, const void* apThird);
};

// src: PC_PDB_2019 0x14250b3d0
Mapper::Mapper(const void* apFirst, const void* apSecond, const void* apThird) {
    const void* first = apFirst;
    const void* second = apSecond;
    const void* third = apThird;
    char* self = (char*)this;
    char* arr = self + 8;
    *(void**)self = DAT_143030cb0;
    *(void**)(arr + 0) = 0;
    *(void**)(arr + 8) = 0;
    *(int*)(arr + 0x10) = 0;
    BSTArrayBase_ctor(arr + 0x18);

    const char* vt = DAT_142c49db8;
    {
        Functor f(arr, vt);
        BSTArrayBase_InitialReserve(arr + 0x18, &f, 3, 8);
    }
    {
        Functor f(arr, vt);
        unsigned int idx = BSTArrayBase_AddUninitialized(arr + 0x18, &f, *(unsigned int*)(arr + 0x10), 8);
        if (idx != 0xffffffffu) {
            void** slot = *(void***)(arr + 8) + idx;
            if (slot) *slot = (void*)first;
        }
    }
    {
        Functor f(arr, vt);
        unsigned int idx = BSTArrayBase_AddUninitialized(arr + 0x18, &f, *(unsigned int*)(arr + 0x10), 8);
        if (idx != 0xffffffffu) {
            void** slot = *(void***)(arr + 8) + idx;
            if (slot) *slot = (void*)second;
        }
    }
    {
        Functor f(arr, vt);
        unsigned int idx = BSTArrayBase_AddUninitialized(arr + 0x18, &f, *(unsigned int*)(arr + 0x10), 8);
        if (idx != 0xffffffffu) {
            void** slot = *(void***)(arr + 8) + idx;
            if (slot) *slot = (void*)third;
        }
    }
}
}   // namespace f4m_14250b3d0

// @f4 0x14250b610
// BSScrapArray<ICheckEndReachedFunctor const *>::~BSScrapArray<ICheckEndReachedFunctor const *>
namespace f4m_14250b620 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14250b620

// @f4 0x14250b640
// BSTArray<ICheckEndReachedFunctor const *,BSScrapArrayAllocator>::~BSTArray<ICheckEndReachedFunctor const *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14250b650 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14250b650

// @f4 0x14250b680
// BSTSmartPointer<PathIdleData,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<PathIdleData,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_14250b690 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MovementCorrection_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14250b690 {
    volatile long refCount;
    uint8_t unk04[0x16c];
    uint8_t unk170[0x8];
};

extern "C" void BSTSmartPointer_dtor(Cls_14250b690** self)
{
    Cls_14250b690* obj = *self;
    if (obj == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&obj->refCount) != 0) {
        return;
    }
    BSFixedString_dtor(obj->unk170);
    MovementCorrection_dtor(obj->unk04);
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
}
}   // namespace f4m_14250b690

// @f4 0x14250b6f0
// `anonymous namespace'::CheckEndReachedFunctorMapper::~CheckEndReachedFunctorMapper   movementagentpathfollowerstandard.cpp:2416
namespace f4m_14250b700 {
extern char DAT_143030cb0[];

void BSScrapArrayAllocator_Deallocate(void*);
void BSTArrayBase_dtor(void*);
void ICheckEndReachedFunctorMapper_dtor(void*);

struct CheckEndReachedFunctorMapperItems : public BSScrapArrayAllocator
{
    uint32_t size;

    ~CheckEndReachedFunctorMapperItems()
    {
        if (this->data != 0) {
            BSScrapArrayAllocator_Deallocate(this);
            this->size = 0;
        }
        BSTArrayBase_dtor(&this->size);
    }
};

class CheckEndReachedFunctorMapper
{
public:
    void* vftable;
    CheckEndReachedFunctorMapperItems items;

    void CheckEndReachedFunctorMapper_dtor();
};

void CheckEndReachedFunctorMapper::CheckEndReachedFunctorMapper_dtor()
{
    ((void**)this)[0] = (void*)&DAT_143030cb0;
    this->items.~CheckEndReachedFunctorMapperItems();
    ICheckEndReachedFunctorMapper_dtor(this);
}
}   // namespace f4m_14250b700

// @f4 0x14250b760
// PathFollowerStateUpdateData::~PathFollowerStateUpdateData
namespace f4m_14250b770 {
extern "C" void BSPathingSolution_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_14250b770 {
    volatile long refCount;
};

struct VtblRef_14250b770 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_14250b770 {
    uint8_t unk00[0x20];
    VtblRef_14250b770* unk20;
    uint8_t unk28[1];
};

extern "C" void PathFollowerStateUpdateData_dtor(Cls_14250b770* self)
{
    RefCounted_14250b770* rdi = *reinterpret_cast<RefCounted_14250b770**>(reinterpret_cast<uint8_t*>(self) + 0x28);
    if (rdi != nullptr) {
        if (_InterlockedDecrement(&rdi->refCount) == 0) {
            BSPathingSolution_dtor(rdi);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
        }
    }
    VtblRef_14250b770* rcx = self->unk20;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
}
}   // namespace f4m_14250b770

// @f4 0x14250b7e0
// PathIdleData::~PathIdleData
namespace f4m_14250b7f0 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x4 and +0x170.  src: reasoned name
struct Owner {
    char unknown000[0x4];
    First first;
    char unknown005[0x16b];
    Second second;

    void PathIdleData_dtor();
};

void BSFixedString_dtor(Second* second);
void MovementCorrection_dtor(First* first);

// Tears the members down, last first.
void Owner::PathIdleData_dtor()
{
    BSFixedString_dtor(&second);
    MovementCorrection_dtor(&first);
}
}   // namespace f4m_14250b7f0

// @f4 0x14250b810
// BSTSmartPointer<PathIdleData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_14250b820 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void BSTSmartPointerIntrusiveRefCount_Release(RefObject* object);

RefPtr* BSTSmartPointer_op_assign(RefPtr* self, RefObject* source)
{
    RefObject* previous = self->object;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->object = source;
        BSTSmartPointerIntrusiveRefCount_Release(previous);
    }
    return self;
}
}   // namespace f4m_14250b820

// @f4 0x14250b940
// AutoRegisterCreator<MovementAgentPathFollowerStandard,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_14250b950 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14250b950

// @f4 0x14250b990
// AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_14250b9a0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class MovementAgent;

template<class Object>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    IBSTCreator* AutoRegisterFactory_scalar_deleting_destructor(uint32_t deleteFlags);
};

template<>
IBSTCreator<MovementAgent>* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_destructor(uint32_t deleteFlags)
{
    this->IBSTCreator::~IBSTCreator();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14250b9a0

// @f4 0x14250b9e0
// AutoRegisterMovementAgentCreator<MovementAgentPathFollowerStandard>::`scalar deleting destructor'
namespace f4m_14250b9f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14250b9f0

// @f4 0x14250ba30
// BSTDerivedCreator<MovementAgentPathFollowerStandard,MovementAgent>::`scalar deleting destructor'
namespace f4m_14250ba40 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementAgentPathFollowerStandard_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14250ba40

// @f4 0x14250ba80
// `anonymous namespace'::CheckEndReachedFunctorMapper::`scalar deleting destructor'
namespace f4m_14250ba90 {
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void MemoryManager_UpdateInitState(char*, unsigned int*);
    void MemoryManager_Deallocate(char*, void*, bool);
    void BSTArrayBase_dtor(void*);
    void BSScrapArrayAllocator_Deallocate(void*);
    void ICheckEndReachedFunctorMapper_dtor(void*);
    extern char DAT_143030cb0[];
}

typedef struct {
    void* scrapHeap;
    void* data;
    unsigned int capacity;
    char pad[4];
} Alloc;

typedef struct {
    void* vptr;
    Alloc alloc;
    unsigned int size;
} Obj;

// src: PC_PDB_2019 0x14250ba90
void* CheckEndReachedFunctorMapper_scalar_deleting_destructor(Obj* obj, unsigned int flags)
{
    void** pv = &obj->vptr;
    unsigned int* pSize = &obj->size;
    *pv = DAT_143030cb0;
    if (obj->alloc.data != 0) {
        BSScrapArrayAllocator_Deallocate(&obj->alloc);
        *pSize = 0;
    }
    BSTArrayBase_dtor(pSize);
    ICheckEndReachedFunctorMapper_dtor(obj);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, obj, false);
    }
    return obj;
}
}   // namespace f4m_14250ba90

// @f4 0x14250bb10
// CheckGoalReachedFunctor::`scalar deleting destructor'
namespace f4m_14250bb20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void ICheckEndReachedFunctor_dtor(void* object);

// src: RTTI (CheckGoalReachedFunctor, vtable slot 0 is its scalar deleting destructor)
class CheckGoalReachedFunctor
{
public:
	virtual ~CheckGoalReachedFunctor() { ICheckEndReachedFunctor_dtor(this); }

	void* CheckGoalReachedFunctor_scalar_deleting_destructor(unsigned int flags);
};

void* CheckGoalReachedFunctor::CheckGoalReachedFunctor_scalar_deleting_destructor(unsigned int flags)
{
	this->CheckGoalReachedFunctor::~CheckGoalReachedFunctor();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14250bb20

// @f4 0x14250bb70
// CheckParameterReachedFunctor::`scalar deleting destructor'
namespace f4m_14250bb80 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void ICheckEndReachedFunctor_dtor(void* object);

// src: RTTI (CheckParameterReachedFunctor, vtable slot 0 is its scalar deleting destructor)
class CheckParameterReachedFunctor
{
public:
	virtual ~CheckParameterReachedFunctor() { ICheckEndReachedFunctor_dtor(this); }

	void* CheckParameterReachedFunctor_scalar_deleting_destructor(unsigned int flags);
};

void* CheckParameterReachedFunctor::CheckParameterReachedFunctor_scalar_deleting_destructor(unsigned int flags)
{
	this->CheckParameterReachedFunctor::~CheckParameterReachedFunctor();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14250bb80

// @f4 0x14250bbd0
// CheckStoppedMovingFunctor::`scalar deleting destructor'
namespace f4m_14250bbe0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void ICheckEndReachedFunctor_dtor(void* object);

// src: RTTI (CheckStoppedMovingFunctor, vtable slot 0 is its scalar deleting destructor)
class CheckStoppedMovingFunctor
{
public:
	virtual ~CheckStoppedMovingFunctor() { ICheckEndReachedFunctor_dtor(this); }

	void* CheckStoppedMovingFunctor_scalar_deleting_destructor(unsigned int flags);
};

void* CheckStoppedMovingFunctor::CheckStoppedMovingFunctor_scalar_deleting_destructor(unsigned int flags)
{
	this->CheckStoppedMovingFunctor::~CheckStoppedMovingFunctor();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14250bbe0

// @f4 0x14250bc30
// ICheckEndReachedFunctorMapper::`scalar deleting destructor'
namespace f4m_14250bc40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ICheckEndReachedFunctorMapper_dtor(void*, int);

void* ICheckEndReachedFunctorMapper_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ICheckEndReachedFunctorMapper_dtor(apArg1, apArg2);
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
}   // namespace f4m_14250bc40

// @f4 0x14250bc90
// IMovementPlannerAgent::`scalar deleting destructor'
namespace f4m_14250bca0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IPipelineStageInterface_dtor(void*, int);

void* IMovementPlannerAgent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IPipelineStageInterface_dtor(apArg1, apArg2);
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
}   // namespace f4m_14250bca0

// @f4 0x14250bcf0
// IMovementQueryPathFollowing::`scalar deleting destructor'
namespace f4m_14250bd00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryPathFollowing, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryPathFollowing
{
public:
	virtual ~IMovementQueryPathFollowing() { IMovementInterface_dtor(this); }

	void* IMovementQueryPathFollowing_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementQueryPathFollowing::IMovementQueryPathFollowing_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementQueryPathFollowing::~IMovementQueryPathFollowing();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14250bd00

// @f4 0x14250bd50
// IMovementSetPathFollowing::`scalar deleting destructor'
namespace f4m_14250bd60 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetPathFollowing, vtable slot 0 is its scalar deleting destructor)
class IMovementSetPathFollowing
{
public:
	virtual ~IMovementSetPathFollowing() { IMovementInterface_dtor(this); }

	void* IMovementSetPathFollowing_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementSetPathFollowing::IMovementSetPathFollowing_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementSetPathFollowing::~IMovementSetPathFollowing();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14250bd60

// @f4 0x14250bdb0
// IMovementQueryPathFollowing::INodeVisitor::`scalar deleting destructor'
namespace f4m_14250bdc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030638[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* IMovementQueryPathFollowing_INodeVisitor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143030638;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14250bdc0

// @f4 0x14250be00
// IPathFollowerAction::`scalar deleting destructor'
namespace f4m_14250be10 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Path-follower action interface.  src: RTTI
class IPathFollowerAction
{
public:
    virtual ~IPathFollowerAction() {}

    IPathFollowerAction* IPathFollowerAction_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: tears down the interface and frees the object when asked to.
IPathFollowerAction* IPathFollowerAction::IPathFollowerAction_scalar_deleting_destructor(uint32_t flags)
{
    this->IPathFollowerAction::~IPathFollowerAction();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14250be10

// @f4 0x14250be50
// MovementAgentPathFollowerStandard::`scalar deleting destructor'
namespace f4m_14250be60 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

class MovementAgentPathFollowerStandard
{
public:
    MovementAgentPathFollowerStandard* MovementAgentPathFollowerStandard_scalar_deleting_destructor(uint32_t flags);
};

void MovementAgentPathFollowerStandard_dtor(MovementAgentPathFollowerStandard* object);

// Deleting destructor: runs the destructor and frees the object when asked to.
MovementAgentPathFollowerStandard* MovementAgentPathFollowerStandard::MovementAgentPathFollowerStandard_scalar_deleting_destructor(uint32_t flags)
{
    MovementAgentPathFollowerStandard_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14250be60

// @f4 0x14250beb0
// PathIdleData::`scalar deleting destructor'
namespace f4m_14250bec0 {
// BSFixedString_dtor releases a tracked form handle held by an object.
extern "C" void BSFixedString_dtor(void* form);
// MovementCorrection_dtor tears down the subobject stored just after the header.
extern "C" void MovementCorrection_dtor(void* subobject);
extern "C" void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
extern "C" void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

extern char DAT_1438cc980[];
extern BSSpinLock DAT_1438cce00;

// ReleaseSubobjectsAndFree: tears down the two owned subobjects of a tracked
// allocation and, when the caller requests it, returns that allocation to the
// global block manager.  // src: reasoned name
void* ReleaseSubobjectsAndFree(void* object, uint32_t flags)
{
    char* self = static_cast<char*>(object);
    BSFixedString_dtor(self + 0x170);
    MovementCorrection_dtor(self + 4);
    if (flags & 1) {
        if (DAT_1438cce00.owningThread != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14250bec0

// @f4 0x14250bf30
// BSTArray<ICheckEndReachedFunctor const *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14250bf40 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_14250bf40

// @f4 0x14250bf90
// BSTArray<ICheckEndReachedFunctor const *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14250bfa0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_14250bfa0

// @f4 0x14250bfd0
// BSTArray<ICheckEndReachedFunctor const *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14250bfe0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14250bfe0

// @f4 0x14250c050
// BSTDerivedCreator<MovementAgentPathFollowerStandard,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_14250c060 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementAgentPathFollowerStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementAgentPathFollowerStandard_ctor(void* memory);  // MovementAgentPathFollowerStandard's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementAgentPathFollowerStandard on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x200, 0, false);
    if (memory) {
        return MovementAgentPathFollowerStandard_ctor(memory);
    }
    return 0;
}
}   // namespace f4m_14250c060

// @f4 0x14250c0a0
// BSTDerivedCreator<MovementAgentPathFollowerStandard,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_14250c0b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_14250c0b0
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x14250c0c0
// BSTArray<ICheckEndReachedFunctor const *,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14250c0d0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_14250c0d0

// @f4 0x14250c0d0
// `anonymous namespace'::CheckEndReachedFunctorMapper::GetCheckEndReachedFunctorFromIndex   movementagentpathfollowerstandard.cpp:2427
namespace f4m_14250c0e0 {
// CheckEndReachedFunctorMapper_GetCheckEndReachedFunctorFromIndex: entry a_index of the pointer array at +0x10, or null when a_index is not below the count at +0x20.
// src: reasoned (name unknown)
struct Object_14250c0e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void**   data;  // 10
    uint32_t capacity;  // 18
    uint32_t unk1C;  // 1C
    uint32_t count;  // 20

    void* CheckEndReachedFunctorMapper_GetCheckEndReachedFunctorFromIndex(uint32_t a_index);
};

void* Object_14250c0e0::CheckEndReachedFunctorMapper_GetCheckEndReachedFunctorFromIndex(uint32_t a_index)
{
    return a_index < count ? data[a_index] : 0;
}
}   // namespace f4m_14250c0e0

// @f4 0x14250c0f0
// `anonymous namespace'::CheckEndReachedFunctorMapper::GetCheckEndReachedFunctorIndex   movementagentpathfollowerstandard.cpp:2421
namespace f4m_14250c100 {
struct CheckEndReachedFunctorMapper;

// src: RTTI (slot 1 of the anonymous-namespace CheckEndReachedFunctorMapper's vtable); the function's name is not
// known. Returns the index of the key in the mapper's pointer table (+0x10, count at +0x20), or -1.
int CheckEndReachedFunctorMapper_GetCheckEndReachedFunctorIndex(CheckEndReachedFunctorMapper* object, void* key)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    uint32_t count = *reinterpret_cast<const uint32_t*>(bytes + 0x20);
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i) {
        if ((*reinterpret_cast<void* const* const*>(bytes + 0x10))[i] == key) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_14250c100

// @f4 0x14250c130
// BSPathingRequest::GetGoalZDelta   bspathingrequest.h:154
namespace f4m_14250c140 {
float BSPathingRequest_GetGoalZDelta(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x88);
}
}   // namespace f4m_14250c140

// @f4 0x14250c140
// BSPathingNode::HasActionAtNode   bspathingnode.h:197
namespace f4m_14250c150 {
struct Object_14250c150
{
    bool BSPathingNode_HasActionAtNode() const;

    uint8_t unk00[0x30];
    void* value; // 0x30
};

// Compares the field with zero.
bool Object_14250c150::BSPathingNode_HasActionAtNode() const
{
    return value != NULL;
}
}   // namespace f4m_14250c150

// @f4 0x14250c150
// BSTArray<ICheckEndReachedFunctor const *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14250c160 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14250c160 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14250c160::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14250c160

// @f4 0x14250c210
// BSPathingStream::Trait<NiPoint3A>::Read   bspathingstreamhelper.h:339
namespace f4m_14250c220 {
struct Stream_14250c220 {
    virtual void Unused0();
    virtual void Transfer(void* value);
};

// Hands each of the point's three 32-bit values to the stream's second virtual function in turn; answers true.
bool BSPathingStream_Trait_Read(Stream_14250c220* stream, uint32_t* point)
{
    stream->Transfer(point);
    stream->Transfer(point + 1);
    stream->Transfer(point + 2);
    return true;
}
}   // namespace f4m_14250c220

// @f4 0x14250c250
// IMovementQueryPathFollowing::RecalculateNextActionNode   imovementquerypathfollowing.h:167
namespace f4m_14250c260 {
class IMovementQueryPathFollowing;

void IMovementQueryPathFollowing_RecalculateNextActionNode(IMovementQueryPathFollowing*)
{
}
}   // namespace f4m_14250c260

// @f4 0x14250c260
// BSTSmartPointerIntrusiveRefCount<PathIdleData>::Release   bstsmartpointer.h:428
namespace f4m_14250c270 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MovementCorrection_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14250c270 {
    volatile long refCount;
    uint8_t unk04[0x16c];
    uint8_t unk170[0x8];
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release(Cls_14250c270* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        BSFixedString_dtor(self->unk170);
        MovementCorrection_dtor(const_cast<long*>(&self->refCount) + 1);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_14250c270

// @f4 0x14250c2d0
// BSPathingStream::Trait<NiPoint3A>::Write   bspathingstreamhelper.h:332
namespace f4m_14250c2e0 {
struct FUN_140281900_Struct
{
    void** vtable;
};

typedef void (*FUN_140281900_VFunc)(void*, float);

extern "C" bool BSPathingStream_Trait_Write(FUN_140281900_Struct* self, float* values)
{
    FUN_140281900_VFunc fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[0]);
    fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[1]);
    fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[2]);
    return true;
}
}   // namespace f4m_14250c2e0

// @f4 0x142b3acf0
// `dynamic initializer for 'IMovementQueryPathFollowing::TypeString''   movementagentpathfollowerstandard.cpp:255
namespace f4m_142b3ad00 {
class BSFixedString;

extern BSFixedString IMovementQueryPathFollowing_TypeString;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryPathFollowingFixedString()
{
    BSFixedString_ctor(&IMovementQueryPathFollowing_TypeString, "IMovementQueryPathFollowing");
    atexit_f(destroy_TypeString);
}
}   // namespace f4m_142b3ad00

// @f4 0x142b3ad20
// `dynamic initializer for 'IMovementSetPathFollowing::TypeString''   movementagentpathfollowerstandard.cpp:254
namespace f4m_142b3ad30 {
class BSFixedString;

extern BSFixedString IMovementSetPathFollowing_TypeString;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TypeString_2();

// src: The initializer's string literal supplies the name.
void InitializeIMovementSetPathFollowingFixedString()
{
    BSFixedString_ctor(&IMovementSetPathFollowing_TypeString, "IMovementSetPathFollowing");
    atexit_f(destroy_TypeString_2);
}
}   // namespace f4m_142b3ad30

// @f4 0x142b3ad50
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b3ad60 {
extern float DEG_1_f;
extern float DAT_142c5617c;
extern float DEG_120_f;

void init_DEG_120()
{
	DEG_120_f = DAT_142c5617c * DEG_1_f;
}
}   // namespace f4m_142b3ad60

// @f4 0x142b3ad70
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3ad80 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3ad80

// @f4 0x142b3ad90
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3ada0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3ada0

// @f4 0x142b3adb0
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b3adc0 {
extern float DEG_1_f;
extern float DAT_142c6756c;
extern float DEG_30_f;

void init_DEG_30()
{
	DEG_30_f = DAT_142c6756c * DEG_1_f;
}
}   // namespace f4m_142b3adc0

// @f4 0x142b3add0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b3ade0 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b3ade0

// @f4 0x142b3adf0
// `anonymous namespace'::`dynamic initializer for 'MaxAllowableStrafingAngleErrorSC''   movementagentpathfollowerstandard.cpp:77
namespace f4m_142b3ae00 {
extern float DEG_30_f;
extern float MaxAllowableStrafingAngleErrorSC_f;

void init_MaxAllowableStrafingAngleErrorSC()
{
    MaxAllowableStrafingAngleErrorSC_f = DEG_30_f;
}
}   // namespace f4m_142b3ae00

// @f4 0x142b3ae10
// `anonymous namespace'::`dynamic initializer for 'MaxAngleToConsiderFacingPathWhileMovingSC''   movementagentpathfollowerstandard.cpp:78
namespace f4m_142b3ae20 {
extern float DEG_120_f;
extern float MaxAngleToConsiderFacingPathWhileMovingSC_f;

void init_MaxAngleToConsiderFacingPathWhileMovingSC()
{
    MaxAngleToConsiderFacingPathWhileMovingSC_f = DEG_120_f;
}
}   // namespace f4m_142b3ae20

// @f4 0x142b3af50
// `anonymous namespace'::`dynamic initializer for 'bShouldTryPathEndIdlesS''   movementagentpathfollowerstandard.cpp:75
namespace f4m_142b3af60 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1438a6118;   // INISetting "bShouldTryPathEndIdles:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bShouldTryPathEndIdlesS();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bShouldTryPathEndIdles:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bShouldTryPathEndIdles:Pathfinding" (the key of the setting at DAT_1438a6118)
void InitINISetting_bShouldTryPathEndIdles_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438a6118);
    etMemContextS = uiSaved;
    atexit_f(destroy_bShouldTryPathEndIdlesS);
}
}   // namespace f4m_142b3af60

// @f4 0x142b3afb0
// `anonymous namespace'::`dynamic initializer for 'bShouldTurnBackToPathDuringFollowS''   movementagentpathfollowerstandard.cpp:74
namespace f4m_142b3afc0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1438a6100;   // INISetting "bShouldTurnBackToPathDuringFollow:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bShouldTurnBackToPathDuringFollowS();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bShouldTurnBackToPathDuringFollow:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bShouldTurnBackToPathDuringFollow:Pathfinding" (the key of the setting at DAT_1438a6100)
void InitINISetting_bShouldTurnBackToPathDuringFollow_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438a6100);
    etMemContextS = uiSaved;
    atexit_f(destroy_bShouldTurnBackToPathDuringFollowS);
}
}   // namespace f4m_142b3afc0

// @f4 0x142b3b080
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3b090 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3b090

// @f4 0x142b3b260
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3b270 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3b270

// @f4 0x142b3b280
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3b290 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3b290

// @f4 0x142c02810
// `dynamic atexit destructor for 'IMovementQueryPathFollowing::TypeString''
namespace f4m_142c02820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryPathFollowing_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString() { BSFixedString_dtor(&IMovementQueryPathFollowing_TypeString); }
}   // namespace f4m_142c02820

// @f4 0x142c02820
// `dynamic atexit destructor for 'IMovementSetPathFollowing::TypeString''
namespace f4m_142c02830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetPathFollowing_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString_2() { BSFixedString_dtor(&IMovementSetPathFollowing_TypeString); }
}   // namespace f4m_142c02830

// @f4 0x142c02830
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementAgentPathFollowerStandard''
namespace f4m_142c02840 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_1465948e8;

void destroy_autoRegisterMovementAgentPathFollowerStandard()
{
    DAT_1465948e8 = &DAT_142c69048;
}
}   // namespace f4m_142c02840

// @f4 0x142c02840
// `anonymous namespace'::`dynamic atexit destructor for 'bShouldTryPathEndIdlesS''
namespace f4m_142c02850 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438a6118;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bShouldTryPathEndIdles:Pathfinding" (the key of the setting at DAT_1438a6118)
void DestroyINISetting_bShouldTryPathEndIdles_Pathfinding()
{
	DAT_1438a6118 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a6118));
	Setting_dtor(&DAT_1438a6118);
}
}   // namespace f4m_142c02850

// @f4 0x142c02880
// `anonymous namespace'::`dynamic atexit destructor for 'bShouldTurnBackToPathDuringFollowS''
namespace f4m_142c02890 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438a6100;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bShouldTurnBackToPathDuringFollow:Pathfinding" (the key of the setting at DAT_1438a6100)
void DestroyINISetting_bShouldTurnBackToPathDuringFollow_Pathfinding()
{
	DAT_1438a6100 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a6100));
	Setting_dtor(&DAT_1438a6100);
}
}   // namespace f4m_142c02890

// @f4 0x142c028c0
// `anonymous namespace'::`dynamic atexit destructor for 'fAvoidanceDistanceRadiusMultS''
namespace f4m_142c028d0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438a60d0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAvoidanceDistanceRadiusMult:Pathfinding" (the key of the setting at DAT_1438a60d0)
void DestroyINISetting_fAvoidanceDistanceRadiusMult_Pathfinding()
{
	DAT_1438a60d0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a60d0));
	Setting_dtor(&DAT_1438a60d0);
}
}   // namespace f4m_142c028d0

// @f4 0x142c02940
// `anonymous namespace'::`dynamic atexit destructor for 'fPathEndIdlePickLocationDistanceMultS''
namespace f4m_142c02950 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438a60e8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPathEndIdlePickLocationDistanceMult:Pathfinding" (the key of the setting at DAT_1438a60e8)
void DestroyINISetting_fPathEndIdlePickLocationDistanceMult_Pathfinding()
{
	DAT_1438a60e8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a60e8));
	Setting_dtor(&DAT_1438a60e8);
}
}   // namespace f4m_142c02950

// @f4 0x142c02a40
// `MovementAgentPathFollowerStandard::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c02a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c02a50
