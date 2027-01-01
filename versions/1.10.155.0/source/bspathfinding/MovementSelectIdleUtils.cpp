#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x1424f3b30
// IMovementPlayIdleResult::~IMovementPlayIdleResult   movementselectidleutils.cpp:55
namespace f4m_1424f3b40 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302f208[];
}

void IMovementPlayIdleResult_dtor(void* self)
{
    *(void**)self = DAT_14302f208;
}
}   // namespace f4m_1424f3b40

// @f4 0x1424f3b50
// IMovementPlayIdleResult::SelectIdleResultIncRef   movementselectidleutils.cpp:60
namespace f4m_1424f3b60 {
class StubOwner {
public:
    void IMovementPlayIdleResult_SelectIdleResultIncRef(void* entry, int index);
};

// The entry slot needs no cleanup; the call is kept as a virtual-shaped hook.
void StubOwner::IMovementPlayIdleResult_SelectIdleResultIncRef(void* entry, int index)
{
    (void)entry;
    (void)index;
}
}   // namespace f4m_1424f3b60

// @f4 0x1424f3b60
// IMovementPlayIdleResult::SelectIdleResultDecRef   movementselectidleutils.cpp:65
namespace f4m_1424f3b70 {
class IMovementPlayIdleResult;

unsigned int IMovementPlayIdleResult_SelectIdleResultDecRef(const IMovementPlayIdleResult*)
{
    return 1u;
}
}   // namespace f4m_1424f3b70

// @f4 0x1424f3b70
// ISelectIdleFilter::~ISelectIdleFilter   movementselectidleutils.cpp:80
namespace f4m_1424f3b80 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302f230[];
}

void ISelectIdleFilter_dtor(void* self)
{
    *(void**)self = DAT_14302f230;
}
}   // namespace f4m_1424f3b80

// @f4 0x1424f3b90
// IMovementSelectIdle::PlayIdle   movementselectidleutils.cpp:72
namespace f4m_1424f3ba0 {
extern char* DAT_146593dc0;  // a manager singleton

struct Self_1424f3ba0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Run(void* first, void* second, void* third, void* context);
};

// Calls the object's fourth virtual function with its three arguments and the member at +0x28 of DAT_146593dc0.
void IMovementSelectIdle_PlayIdle(Self_1424f3ba0* object, void* first, void* second, void* third)
{
    object->Run(first, second, third, DAT_146593dc0 + 0x28);
}
}   // namespace f4m_1424f3ba0

// @f4 0x1424f3bc0
// MovementSelectIdleUtils::PickPathStartIdle   movementselectidleutils.cpp:401
namespace f4m_1424f3bd0 {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {};

struct IMovementState {
  virtual ~IMovementState();
  virtual void v1();
  virtual void v2();
  virtual void DoGetLocation(NiPoint3 &arLocation) const;
  virtual void DoGetRotation(NiPoint3 &arRotation) const;
};
class IMovementQueryPathFollowing {};
class MovementCorrection;
struct IdleResultMovementData;
struct __declspec(align(16)) IdleSelectionMovementData {
  char data[0xf0];
  IdleSelectionMovementData();
};

namespace MovementSelectIdleUtils {
class SelectClosestIdleToPath {
public:
  SelectClosestIdleToPath(const IMovementState &arState,
                          const IMovementQueryPathFollowing &arPathFollowing,
                          float afDeceleration, float afDistanceToGoal,
                          float afSpeedAtGoal, bool abIdleRequired,
                          bool abShouldApplyMotionCorrection)
      : pState(&arState), pPathFollowing(&arPathFollowing),
        fDeceleration(afDeceleration), fDistanceToGoal(afDistanceToGoal),
        fSpeedAtGoal(afSpeedAtGoal), bIdleRequired(abIdleRequired),
        bShouldApplyMotionCorrection(abShouldApplyMotionCorrection) {}
  virtual void Filter();
  const IMovementState *pState;
  const IMovementQueryPathFollowing *pPathFollowing;
  float fDeceleration, fDistanceToGoal, fSpeedAtGoal;
  bool bIdleRequired, bShouldApplyMotionCorrection;
};

class PathStartIdleSelector {
public:
  PathStartIdleSelector(const IMovementState &arState,
                        const IMovementQueryPathFollowing &arPathFollowing,
                        float afTargetSpeed, float afDistanceToGoal)
      : pState(&arState), pPathFollowing(&arPathFollowing) {
    pState->DoGetLocation(StartLocation);
    pState->DoGetRotation(StartRotation);
    fTargetSpeed = afTargetSpeed;
    fDistanceToGoal = afDistanceToGoal;
  }
  bool BuildSelectionData(IdleSelectionMovementData &arRetData);
  bool BuildCorrectionData(const IdleResultMovementData &arResultData,
                           MovementCorrection &arOutCorrection);
  const IMovementState *pState;
  const IMovementQueryPathFollowing *pPathFollowing;
  NiPoint3A StartLocation;
  NiPoint3A StartRotation;
  float fTargetSpeed, fDistanceToGoal;
};
} // namespace MovementSelectIdleUtils

class IMovementSelectIdle {
public:
  virtual ~IMovementSelectIdle();
  virtual bool SelectIdle(const IdleSelectionMovementData &arData,
                          MovementSelectIdleUtils::SelectClosestIdleToPath &arFilter,
                          IdleResultMovementData &arOut);
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
};

namespace MovementSelectIdleUtils {
// src: PC_PDB_2019 0x1424f3bd0
bool PickPathStartIdle(const IMovementState &arState,
                       IMovementSelectIdle &arSelectIdleInterface,
                       const IMovementQueryPathFollowing &arPathFollowingInterface,
                       float afDesiredSpeeed, float afDeceleration,
                       float afDistanceToGoal, float afSpeedAtGoal,
                       bool abShouldApplyMotionCorrection,
                       IdleResultMovementData &arOutIdleData,
                       MovementCorrection &arOutCorrection,
                       bool abIdleRequired) {
  PathStartIdleSelector selector(arState, arPathFollowingInterface,
                                 afDesiredSpeeed, afDistanceToGoal);
  IdleSelectionMovementData selectIdleData;
  bool bResult = false;
  if (selector.BuildSelectionData(selectIdleData)) {
    SelectClosestIdleToPath filter(arState, arPathFollowingInterface,
                                   afDeceleration, afDistanceToGoal,
                                   afSpeedAtGoal, abIdleRequired,
                                   abShouldApplyMotionCorrection);
    if (arSelectIdleInterface.SelectIdle(selectIdleData, filter, arOutIdleData)) {
      bResult = !abShouldApplyMotionCorrection ||
                selector.BuildCorrectionData(arOutIdleData, arOutCorrection);
      if (!bResult)
        arSelectIdleInterface.v5();
    }
  }
  return bResult;
}
} // namespace MovementSelectIdleUtils
}   // namespace f4m_1424f3bd0

// @f4 0x1424f3d20
// MovementSelectIdleUtils::PickLargeDeltaWithPathIdle   movementselectidleutils.cpp:653
namespace f4m_1424f3d30 {
extern __m128 DirectX_g_XMInfinity;
extern float DAT_142c48d60;
extern float DAT_1438a8868;

bool MovementUtils_ComputeSpeedForDistanceAndTargetSpeed(float distance, float speed, float speedFactor, float targetSpeed, float adjustment, float& outA, float& outB, bool flag);

struct ObjectA_1424f3d30;
struct ObjectB_1424f3d30;
struct ObjectC_1424f3d30;

struct ObjectD_1424f3d30
{
    virtual void unk00();
    virtual bool unk08(void* data, void* selection, void* result);
};

struct ObjectE_1424f3d30
{
    float position[3];             
    uint32_t unk0c;                
    uint8_t unk10[0x20];           
    float velocity[3];             
    uint32_t unk3c;                
};

namespace MovementSelectIdleUtils
{
    // src: PC_PDB_2019 MovementSelectIdleUtils::SelectClosestIdleToMovementSelectionData
    struct SelectClosestIdleToMovementSelectionData
    {
        virtual void unk00();
        virtual bool unk08();

        ObjectC_1424f3d30* rIdleSelectionMovementDataC;
        ObjectA_1424f3d30* rStateC;
        ObjectB_1424f3d30* pPathFollowingInterfaceC;
        float fDistanceToGoalC;
        bool bCheckFinalHeadingC;
        bool bCheckFinalMovementRotationC;
    };
}

static inline float Length_1424f3d30(const float* values, __m128 mask)
{
    __m128 a = _mm_load_ps(values);
    __m128 sum = _mm_mul_ps(a, a);
    __m128 pair = _mm_shuffle_ps(sum, sum, 0x66);
    sum = _mm_add_ss(sum, pair);
    pair = _mm_shuffle_ps(pair, pair, 0x55);
    sum = _mm_add_ss(sum, pair);
    sum = _mm_shuffle_ps(sum, sum, 0x00);
    __m128 root = _mm_sqrt_ps(sum);
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(mask, root), root));
}

static inline float ScaledLength_1424f3d30(const float* values, __m128 mask)
{
    return Length_1424f3d30(values, mask) * (DAT_142c48d60 - DAT_1438a8868);
}

bool MovementSelectIdleUtils_PickLargeDeltaWithPathIdle(
    ObjectA_1424f3d30* state,
    ObjectD_1424f3d30* selector,
    ObjectB_1424f3d30* query,
    ObjectC_1424f3d30* data,
    float speed,
    float maxDistance,
    float targetDistance,
    bool flag1,
    bool flag2,
    ObjectE_1424f3d30& result)
{
    MovementSelectIdleUtils::SelectClosestIdleToMovementSelectionData selection;
    selection.rIdleSelectionMovementDataC = data;
    selection.rStateC = state;
    selection.pPathFollowingInterfaceC = query;
    selection.fDistanceToGoalC = maxDistance;
    selection.bCheckFinalHeadingC = flag1;
    selection.bCheckFinalMovementRotationC = flag2;

    bool accepted = selector->unk08(data, &selection, &result);
    if (accepted)
    {
        __m128 mask = _mm_load_ps(DirectX_g_XMInfinity.m128_f32);
        float lengthA = Length_1424f3d30(&result.position[0], mask);
        float outA = 0.0f;
        float threshold = ScaledLength_1424f3d30(&result.velocity[0], DirectX_g_XMInfinity);
        float adjusted = maxDistance - lengthA;
        float outB = threshold;
        MovementUtils_ComputeSpeedForDistanceAndTargetSpeed(speed, speed, threshold, targetDistance, adjusted, outA, outB, true);
        accepted = outB >= threshold;
    }
    return accepted;
}
}   // namespace f4m_1424f3d30

// @f4 0x1424f4280
// MovementSelectIdleUtils::PickAndPlayLargeDeltaWithoutPathIdle   movementselectidleutils.cpp:755
namespace f4m_1424f4290 {
extern const float DAT_142c48d68;
extern void BSFixedString_ctor(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);
extern const __m128 DirectX_g_XMInfinity;
template <unsigned i> static inline __m128 sum3(__m128 p) {
  __m128 rest = _mm_shuffle_ps(p, p, i);
  p = _mm_add_ss(p, rest);
  rest = _mm_shuffle_ps(rest, rest, 85);
  __m128 sum = _mm_add_ss(p, rest);
  return _mm_shuffle_ps(sum, sum, 0);
}
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  __forceinline void Normalize() {
    __m128 v = vector();
    __m128 len = _mm_sqrt_ps(sum3<0x99>(_mm_mul_ps(v, v)));
    set(_mm_and_ps(
        _mm_and_ps(_mm_div_ps(v, len), _mm_cmpneq_ps(len, _mm_setzero_ps())),
        _mm_cmpneq_ps(len, DirectX_g_XMInfinity)));
  }
  __m128 vector() const { return _mm_load_ps(&x); }
  void set(__m128 value) { _mm_store_ps(&x, value); }
};

struct CurrentMovementData {
  NiPoint3A MovementSpeed, RotationSpeed;
};
struct DesiredMovementData {
  NiPoint3A Position, Orientation, MovementSpeed, RotationSpeed;
};
struct IdleSelectionMovementData {
  int eType;
  CurrentMovementData CurrentMovement;
  DesiredMovementData DesiredMovement;
  float Speeds[28];
  bool bRequestQuickTurn;
};
struct IdleMovementData {
  NiPoint3A Translation, Rotation, StartVelocity, EndVelocity, StartRotSpeed,
      EndRotSpeed, AverageRotSpeed;
  NiPoint3A TranslationUntilAllowRotation, VelocityAtAllowRotation,
      RotSpeedAtAllowRotation;
  float fDuration, fTweenStart, fTweenEnd, fRotationTweenStart,
      fRotationTweenEnd, SyncAnimTimes[4];
  bool bUsesAllowRotation;
  IdleMovementData() throw();
};
struct IdleResultMovementData {
  IdleMovementData MovementData;
  BSFixedString DynamicAnimationFilename;
  unsigned IdleFormID;
  IdleResultMovementData() throw() {
    BSFixedString_ctor(&DynamicAnimationFilename);
    IdleFormID = 0;
  }
  ~IdleResultMovementData() throw() {
    BSFixedString_dtor(&DynamicAnimationFilename);
  }
};
class NiMatrix3 {
public:
  __m128 columns[3];
  __m128 rotate(__m128 a) const {
    return _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(a, a, 0), columns[0]),
                   _mm_mul_ps(_mm_shuffle_ps(a, a, 85), columns[1])),
        _mm_mul_ps(_mm_shuffle_ps(a, a, 170), columns[2]));
  }
};
struct IMovementState {
  void GetCCRotation(NiMatrix3 &) const;
  virtual ~IMovementState();
  virtual unsigned DoGetNumericID() const = 0;
  virtual void DoGetPathingLocation(void *) const = 0;
  virtual void DoGetLocation(NiPoint3 &) const = 0;
};

class IMovementQueryPathFollowing {};
class MovementCorrection {
public:
  int eCorrectionType;
  NiPoint3 Parameters[10];
  float fCorrectionStartTime, fCorrectionEndTime, fStartRotateTime,
      fEndRotateTime, fTotalTime;
  void SetupCorrectionFixedDelta(const IdleResultMovementData &,
                                 const NiPoint3 &, const NiPoint3 &);
  MovementCorrection();
  ~MovementCorrection();
};
extern const __m128 DirectX_g_XMInfinity;
class IMovementPlayIdleResult;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
  T *ptr;
};
typedef BSTSmartPointer<IMovementPlayIdleResult,
                        BSTSmartPointerIntrusiveRefCount>
    IdleResultPtr;
struct MovementDefaults {
  void *arbitrators[5];
  IdleResultPtr idle;
};
extern MovementDefaults *DAT_146593dc0;

namespace MovementUtils {
void WrapEulerAngleVector(NiPoint3A &);
void ComputeRotationFromEulerAngles(float, float, float, NiMatrix3 &);
} // namespace MovementUtils

static inline __m128 magnitude(__m128 v) {
  __m128 len = _mm_sqrt_ps(sum3<0x66>(_mm_mul_ps(v, v)));
  return _mm_and_ps(len, _mm_cmpneq_ps(len, DirectX_g_XMInfinity));
}

template <unsigned int Align> struct BSTObjectArenaScrapAlignAlloc;
template <class T, class Allocator, unsigned Count> class BSTObjectArena;
typedef BSTObjectArena<IdleResultMovementData,
                       BSTObjectArenaScrapAlignAlloc<16>, 32>
    IdleResultArena;
struct ISelectIdleFilter {
public:
  virtual ~ISelectIdleFilter() {}
  virtual const IdleResultMovementData *operator()(const IdleResultArena &) = 0;
};
class IMovementSelectIdle {
public:
  virtual ~IMovementSelectIdle();
  virtual bool SelectIdle(const IdleSelectionMovementData &,
                          ISelectIdleFilter &, IdleResultMovementData &);
  enum MOVEMENT_IDLE_TYPE;
  virtual bool RetrieveIdleData(unsigned, const BSFixedString &,
                                const MOVEMENT_IDLE_TYPE &,
                                IdleMovementData &) const;
  virtual void PlayIdle(unsigned, const BSFixedString &,
                        const MovementCorrection &, const IdleResultPtr &);
};
namespace MovementSelectIdleUtils {
class SelectClosestIdleToMovementSelectionData : public ISelectIdleFilter {
public:
  const IdleSelectionMovementData &rIdleSelectionMovementDataC;
  const IMovementState &rStateC;
  const IMovementQueryPathFollowing *pPathFollowingInterfaceC;
  const float fDistanceToGoalC;
  const bool bCheckFinalHeadingC, bCheckFinalMovementRotationC;
  SelectClosestIdleToMovementSelectionData(
      const IdleSelectionMovementData &data, const IMovementState &state)
      : rIdleSelectionMovementDataC(data), rStateC(state),
        pPathFollowingInterfaceC(0), fDistanceToGoalC(DAT_142c48d68),
        bCheckFinalHeadingC(false), bCheckFinalMovementRotationC(false) {}
  virtual const IdleResultMovementData *operator()(const IdleResultArena &);
};
// src: PC_PDB_2019 0x1424f4290
bool PickAndPlayLargeDeltaWithoutPathIdle(
    const IMovementState &arState, IMovementSelectIdle &arSelectIdleInterface,
    const IdleSelectionMovementData &arMovementData) throw() {
  IdleResultMovementData resultData;
  SelectClosestIdleToMovementSelectionData filter(arMovementData, arState);
  bool picked = false;
  if (arSelectIdleInterface.SelectIdle(arMovementData, filter, resultData)) {
    NiMatrix3 actorCCRot;
    arState.GetCCRotation(actorCCRot);
    NiPoint3A idleEndLoc;
    arState.DoGetLocation(idleEndLoc);
    const IdleMovementData &motion = resultData.MovementData;
    idleEndLoc.set(_mm_add_ps(actorCCRot.rotate(motion.Translation.vector()),
                              idleEndLoc.vector()));
    NiPoint3A orientationAngleCorrection;
    orientationAngleCorrection.set(
        _mm_sub_ps(arMovementData.DesiredMovement.Orientation.vector(),
                   motion.Rotation.vector()));
    MovementUtils::WrapEulerAngleVector(orientationAngleCorrection);
    orientationAngleCorrection.y = 0;
    NiMatrix3 desiredOrientationChange;
    MovementUtils::ComputeRotationFromEulerAngles(
        motion.Rotation.z, motion.Rotation.x, motion.Rotation.y,
        desiredOrientationChange);
    NiPoint3A desiredDirection;
    desiredDirection.set(desiredOrientationChange.rotate(
        arMovementData.DesiredMovement.MovementSpeed.vector()));
    desiredDirection.Normalize();
    float distance = _mm_cvtss_f32(magnitude(motion.Translation.vector()));
    desiredDirection.set(
        _mm_mul_ps(desiredDirection.vector(), _mm_set1_ps(distance)));
    MovementCorrection correction;
    NiPoint3A translation;
    translation.set(actorCCRot.rotate(
        _mm_sub_ps(desiredDirection.vector(), motion.Translation.vector())));
    correction.SetupCorrectionFixedDelta(resultData, translation,
                                         orientationAngleCorrection);
    arSelectIdleInterface.PlayIdle(resultData.IdleFormID,
                                   resultData.DynamicAnimationFilename,
                                   correction, DAT_146593dc0->idle);
    picked = true;
  }
  return picked;
}
} // namespace MovementSelectIdleUtils
}   // namespace f4m_1424f4290

// @f4 0x1424f4520
// IdleResultMovementData::Write   movementselectidleutils.cpp:87
namespace f4m_1424f4530 {
struct Stream_1424f4530 {
    virtual void Write(void* value);
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void WriteValue(uint32_t value);
};

// Writes the object's member at +0xD0 (the stream's first virtual function) and its 32-bit value at +0xD8.
void IdleResultMovementData_Write(char* object, Stream_1424f4530* stream)
{
    stream->Write(object + 0xD0);
    stream->WriteValue(*reinterpret_cast<uint32_t*>(object + 0xD8));
}
}   // namespace f4m_1424f4530

// @f4 0x1424f4560
// IdleResultMovementData::Read   movementselectidleutils.cpp:94
namespace f4m_1424f4570 {
struct Stream_1424f4570 {
    virtual void Read(void* value);
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void ReadValue(void* value);
};

// Reads the object's member at +0xD0 (the stream's first virtual function) and its value at +0xD8 (the fifth).
void IdleResultMovementData_Read(char* object, Stream_1424f4570* stream)
{
    stream->Read(object + 0xD0);
    stream->ReadValue(object + 0xD8);
}
}   // namespace f4m_1424f4570

// @f4 0x1424f4600
// MovementSelectIdleUtils::PathEventIdleSelector::PathEventIdleSelector   movementselectidleutils.cpp:115
namespace f4m_1424f4610 {
struct Source_1424f4610 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void ReadFirst(void* target);
    virtual void ReadSecond(void* target);
};

// Binds the reader to its source and context, then fills the parts at +0x10 and +0x20 from the source; returns the
// reader.
void** MovementSelectIdleUtils_PathEventIdleSelector_ctor(void** reader, Source_1424f4610* source, void* context)
{
    reader[0] = source;
    reader[1] = context;
    source->ReadFirst(reader + 2);
    static_cast<Source_1424f4610*>(reader[0])->ReadSecond(reader + 4);
    return reader;
}
}   // namespace f4m_1424f4610

// @f4 0x1424f4640
// MovementSelectIdleUtils::PathStartIdleSelector::PathStartIdleSelector   movementselectidleutils.cpp:153
namespace f4m_1424f4650 {
struct Cls_1424f4650 {
    void* ptr00;
    void* ptr08;
    uint8_t unk10[0x10];
    uint8_t unk20[0x10];
    float f30;
    float f34;
};

extern "C" Cls_1424f4650* MovementSelectIdleUtils_PathStartIdleSelector_ctor(Cls_1424f4650* self, void* a, void* b, float f, float g)
{
    self->ptr00 = a;
    self->ptr08 = b;
    void** vt = *reinterpret_cast<void***>(a);
    typedef void (*Fn18)(void*, void*);
    Fn18 fn18 = reinterpret_cast<Fn18>(vt[3]);
    fn18(a, &self->unk10);
    void** vt2 = *reinterpret_cast<void***>(self->ptr00);
    typedef void (*Fn20)(void*, void*);
    Fn20 fn20 = reinterpret_cast<Fn20>(vt2[4]);
    fn20(self->ptr00, &self->unk20);
    self->f30 = f;
    self->f34 = g;
    return self;
}
}   // namespace f4m_1424f4650

// @f4 0x1424f58e0
// IMovementPlayIdleResult::`scalar deleting destructor'
namespace f4m_1424f58f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMovementPlayIdleResult, vtable slot 0 is its scalar deleting destructor)
class IMovementPlayIdleResult
{
public:
	virtual ~IMovementPlayIdleResult() {}

	void* IMovementPlayIdleResult_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementPlayIdleResult::IMovementPlayIdleResult_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementPlayIdleResult::~IMovementPlayIdleResult();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f58f0

// @f4 0x1424f5930
// ISelectIdleFilter::`scalar deleting destructor'
namespace f4m_1424f5940 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISelectIdleFilter, vtable slot 0 is its scalar deleting destructor)
class ISelectIdleFilter
{
public:
	virtual ~ISelectIdleFilter() {}

	void* ISelectIdleFilter_scalar_deleting_destructor(unsigned int flags);
};

void* ISelectIdleFilter::ISelectIdleFilter_scalar_deleting_destructor(unsigned int flags)
{
	this->ISelectIdleFilter::~ISelectIdleFilter();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f5940

// @f4 0x1424f5980
// MovementSelectIdleUtils::SelectClosestIdleToMovementSelectionData::`scalar deleting destructor'
namespace f4m_1424f5990 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISelectIdleFilter, vtable slot 0 is its scalar deleting destructor)
class ISelectIdleFilter
{
public:
	virtual ~ISelectIdleFilter() {}

	void* MovementSelectIdleUtils_SelectClosestIdleToMovementSelectionData_scalar_deleting_destructo(unsigned int flags);
};

void* ISelectIdleFilter::MovementSelectIdleUtils_SelectClosestIdleToMovementSelectionData_scalar_deleting_destructo(unsigned int flags)
{
	this->ISelectIdleFilter::~ISelectIdleFilter();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f5990

// @f4 0x1424f59d0
// MovementSelectIdleUtils::SelectClosestIdleToPath::`scalar deleting destructor'
namespace f4m_1424f59e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISelectIdleFilter, vtable slot 0 is its scalar deleting destructor)
class ISelectIdleFilter
{
public:
	virtual ~ISelectIdleFilter() {}

	void* MovementSelectIdleUtils_SelectClosestIdleToPath_scalar_deleting_destructor(unsigned int flags);
};

void* ISelectIdleFilter::MovementSelectIdleUtils_SelectClosestIdleToPath_scalar_deleting_destructor(unsigned int flags)
{
	this->ISelectIdleFilter::~ISelectIdleFilter();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f59e0

// @f4 0x1424f5a20
// BSTObjectArena<IdleResultMovementData,BSTObjectArenaScrapAlignAlloc<16>,32>::Begin   bstobjectarena.h:554
namespace f4m_1424f5a30 {
struct Page
{
    unsigned char data[0x1c00];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}
    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1c00 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin() const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_1424f5a30

// @f4 0x1424f5a90
// MovementSelectIdleUtils::PathStartIdleSelector::BuildCorrectionData   movementselectidleutils.cpp:203
namespace f4m_1424f5aa0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float nx, float ny, float nz) : x(nx), y(ny), z(nz) {}
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  __m128 vector() const { return _mm_load_ps(&x); }
  void set(__m128 value) { _mm_store_ps(&x, value); }
};
extern const NiPoint3 NiPoint3_ZERO;
extern const float DAT_142c8951c;
extern __declspec(align(16)) const float DirectX_g_XMInfinity[4];
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;

struct IdleMovementData {
  NiPoint3A Translation, Rotation;
};
struct IdleResultMovementData {
  IdleMovementData MovementData;
};
class MovementCorrection;

extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);
extern float MovementUtils_ComputeHeadingFromVector(const NiPoint3 &aVector);
extern void MovementCorrection_SetupCorrectionFixedDelta(MovementCorrection *self,
                          const IdleResultMovementData &arAnimData,
                          const NiPoint3 &arTranslation,
                          const NiPoint3 &arRotation);

struct RotationZ {
  __m128 r[3];
  RotationZ(float Angle) {
    float fSinAngle, fCosAngle;
    DirectX_XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);
    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, 0xe1);
    r[1] = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
    r[2] = DirectX_g_XMIdentityR2;
  }
  __m128 TransformNormal(__m128 V) const {
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(V, V, 0), r[0]),
                                 _mm_mul_ps(_mm_shuffle_ps(V, V, 0x55), r[1])),
                      _mm_mul_ps(_mm_shuffle_ps(V, V, 0xaa), r[2]));
  }
};

static inline __m128 Length3(__m128 v) {
  __m128 sq = _mm_mul_ps(v, v);
  __m128 rest = _mm_shuffle_ps(sq, sq, 0x66);
  sq = _mm_add_ss(sq, rest);
  rest = _mm_shuffle_ps(rest, rest, 0x55);
  sq = _mm_add_ss(sq, rest);
  sq = _mm_shuffle_ps(sq, sq, 0);
  __m128 len = _mm_sqrt_ps(sq);
  return _mm_and_ps(_mm_cmpneq_ps(_mm_load_ps(DirectX_g_XMInfinity), len), len);
}

class IMovementQueryPathFollowing {
public:
  virtual void vf00();
  virtual void vf08();
  virtual void vf10();
  virtual void vf18();
  virtual void vf20();
  virtual void vf28();
  virtual void vf30();
  virtual void vf38();
  virtual void vf40();
  virtual void vf48();
  virtual void vf50();
  virtual void vf58();
  virtual void vf60();
  virtual void vf68();
  virtual bool GetPathPointAtDistance(float afDistance, NiPoint3 &arPoint,
                                      NiPoint3 &arTangent,
                                      const float &afStartHeading) const;
};

namespace MovementSelectIdleUtils {
class PathEventIdleSelector {
public:
  void *vtable;
  IMovementQueryPathFollowing *pPathFollowing;
  NiPoint3A StartLocation;
  float pad20[2];
  float fStartHeading;
  float pad2c[1];
};
class PathStartIdleSelector : public PathEventIdleSelector {
public:
  float fTargetSpeed;
  float fDistanceToGoal;
  float pad38[2];
  bool BuildCorrectionData(const IdleResultMovementData &arResultData,
                           MovementCorrection &arOutCorrection);
};

// src: PC_PDB_2019 0x1424f5aa0
bool PathStartIdleSelector::BuildCorrectionData(
    const IdleResultMovementData &arResultData,
    MovementCorrection &arOutCorrection) {
  __m128 translation = arResultData.MovementData.Translation.vector();
  float fLength = _mm_cvtss_f32(Length3(translation));
  bool bResult = false;
  if (!(fLength > fDistanceToGoal)) {
    RotationZ rot(-fStartHeading);
    NiPoint3A tangentAtPoint;
    NiPoint3A closestPointOnPath;
    tangentAtPoint.set(
        _mm_add_ps(rot.TransformNormal(translation), StartLocation.vector()));
    bResult = pPathFollowing->GetPathPointAtDistance(
        fLength, closestPointOnPath, tangentAtPoint, -1.0f);
    if (bResult) {
      float fHeading = fStartHeading;
      if (tangentAtPoint.y * tangentAtPoint.y +
              tangentAtPoint.x * tangentAtPoint.x >
          DAT_142c8951c)
        fHeading = MovementUtils_ComputeHeadingFromVector(tangentAtPoint);
      MovementCorrection_SetupCorrectionFixedDelta(&arOutCorrection, arResultData, NiPoint3_ZERO,
                    NiPoint3(0, 0,
                             fHeading - fStartHeading -
                                 arResultData.MovementData.Rotation.z));
    }
  }
  return bResult;
}
} // namespace MovementSelectIdleUtils
}   // namespace f4m_1424f5aa0

// @f4 0x1424f5c50
// MovementSelectIdleUtils::PathStartIdleSelector::BuildSelectionData   movementselectidleutils.cpp:160
namespace f4m_1424f5c60 {
// src: RTTI and the aligned movement vectors
class NiPoint3A
{
public:
    union
    {
        NiPoint3 point;
        __m128 vector;
    };
};

// src: PC_PDB_2019 and movement data usage
struct CurrentMovementData
{
    NiPoint3A velocity;
    NiPoint3A angularVelocity;
};

struct DesiredMovementData
{
    NiPoint3A worldVelocity;
    NiPoint3A rotationDelta;
    NiPoint3A localVelocity;
    NiPoint3A angularVelocity;
};

class IMovementSelectIdle
{
public:
    // src: PC_PDB_2019 type and path-start selection
    enum MOVEMENT_IDLE_TYPE
    {
        kPathStart
    };
};

// src: PC_PDB_2019, fields used by path-start selection
struct IdleSelectionMovementData
{
    IMovementSelectIdle::MOVEMENT_IDLE_TYPE eType;
    CurrentMovementData CurrentMovement;
    DesiredMovementData DesiredMovement;
};

// src: PC_PDB_2019 overrides and movement state queries
struct IMovementState
{
    virtual ~IMovementState();
    virtual void UnidentifiedQuery1() const = 0;
    virtual void UnidentifiedQuery2() const = 0;
    virtual void UnidentifiedQuery3() const = 0;
    virtual void UnidentifiedQuery4() const = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual void UnidentifiedQuery6() const = 0;
    virtual void UnidentifiedQuery7() const = 0;
    virtual void DoGetRotationSpeed(NiPoint3& rotationSpeed) const = 0;
    virtual void DoGetMovementRotation(NiPoint3& rotation) const = 0;
};

// src: PC_PDB_2019 override for the closest-point query
class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing();
    virtual void UnidentifiedQuery1() const = 0;
    virtual void UnidentifiedQuery2() const = 0;
    virtual void UnidentifiedQuery3() const = 0;
    virtual void UnidentifiedQuery4() const = 0;
    virtual void UnidentifiedQuery5() const = 0;
    virtual void UnidentifiedQuery6() const = 0;
    virtual void UnidentifiedQuery7() const = 0;
    virtual void UnidentifiedQuery8() const = 0;
    virtual void UnidentifiedQuery9() const = 0;
    virtual void UnidentifiedQuery10() const = 0;
    virtual void UnidentifiedQuery11() const = 0;
    virtual void UnidentifiedQuery12() const = 0;
    virtual void UnidentifiedQuery13() const = 0;
    virtual void UnidentifiedQuery14() const = 0;
    virtual void UnidentifiedQuery15() const = 0;
    virtual bool FindClosestPointOnPath(const NiPoint3A& location, float& pathParameter,
        NiPoint3A& closestPoint, NiPoint3A& tangent) const = 0;
};

namespace MovementUtils
{
    // src: PC_PDB_2019
    void ComputeDirectionFromEulerAngles(const NiPoint3& angles, NiPoint3& direction);
    float ComputeHeadingFromVector(const NiPoint3& direction);
}

namespace MovementSelectIdleUtils
{
    // src: PC_PDB_2019 base type, fields inferred from the path queries
    struct PathEventIdleSelector
    {
        const IMovementState* pMovementState;
        const IMovementQueryPathFollowing* pPath;
        NiPoint3A pathStart;
        float fStartSpeed;
        float fCurrentSpeed;
        float fCurrentHeading;
        float fMinimumSpeed;
    };

    // src: PC_PDB_2019
    struct PathStartIdleSelector : PathEventIdleSelector
    {
        float fTargetSpeed;
        float fDistanceToGoal;

        bool BuildSelectionData(IdleSelectionMovementData& arRetData);
    };
}

// src: components of the default movement vector
extern const float NiPoint3_ZERO;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

// src: PC_PDB_2019 0x1424f5c60
bool MovementSelectIdleUtils::PathStartIdleSelector::BuildSelectionData(IdleSelectionMovementData& arRetData)
{
    arRetData.eType = IMovementSelectIdle::kPathStart;

    NiPoint3A movRot;
    pMovementState->DoGetMovementRotation(movRot.point);
    MovementUtils::ComputeDirectionFromEulerAngles(movRot.point, arRetData.CurrentMovement.velocity.point);
    const float speed = pMovementState->DoGetMovementSpeed();
    float* const velocity = arRetData.CurrentMovement.velocity.vector.m128_f32;
    _mm_store_ps(velocity, _mm_mul_ps(_mm_load_ps(velocity), _mm_set1_ps(speed)));
    pMovementState->DoGetRotationSpeed(arRetData.CurrentMovement.angularVelocity.point);

    arRetData.DesiredMovement.localVelocity.point.x = 0.0f;
    arRetData.DesiredMovement.localVelocity.point.y = fTargetSpeed;
    arRetData.DesiredMovement.localVelocity.point.z = 0.0f;
    arRetData.DesiredMovement.angularVelocity.point.x = NiPoint3_ZERO;
    arRetData.DesiredMovement.angularVelocity.point.y = DAT_145c08da4;
    arRetData.DesiredMovement.angularVelocity.point.z = DAT_145c08da8;
    arRetData.DesiredMovement.worldVelocity.point.x = NiPoint3_ZERO;
    arRetData.DesiredMovement.worldVelocity.point.y = DAT_145c08da4;
    arRetData.DesiredMovement.worldVelocity.point.z = DAT_145c08da8;

    NiPoint3A tangent;
    NiPoint3A ignorePoint3;
    float pathParameter = 0.0f;
    if (pPath->FindClosestPointOnPath(pathStart, pathParameter, ignorePoint3, tangent))
    {
        float heading = MovementUtils::ComputeHeadingFromVector(tangent.point);
        arRetData.DesiredMovement.rotationDelta.point.x = 0.0f;
        arRetData.DesiredMovement.rotationDelta.point.y = 0.0f;
        arRetData.DesiredMovement.rotationDelta.point.z = heading;
        arRetData.DesiredMovement.rotationDelta.point.z -= fCurrentHeading;
    }
    else
    {
        arRetData.DesiredMovement.rotationDelta.point.x = NiPoint3_ZERO;
        arRetData.DesiredMovement.rotationDelta.point.y = DAT_145c08da4;
        arRetData.DesiredMovement.rotationDelta.point.z = DAT_145c08da8;
    }
    return true;
}
}   // namespace f4m_1424f5c60

// @f4 0x1424f5de0
// IMovementQueryPathFollowing::FindPointOnPath   imovementquerypathfollowing.h:103
namespace f4m_1424f5df0 {
class NiPoint3;
class NiPoint3A;

class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing();
    virtual bool IsFinished() const = 0;
    virtual void ReservedPathQuery2() const = 0;
    virtual void ReservedPathQuery3() const = 0;
    virtual void ReservedPathQuery4() const = 0;
    virtual bool IsMoving() const = 0;
    virtual void ReservedPathQuery6() const = 0;
    virtual void ReservedPathQuery7() const = 0;
    virtual bool GetCurrentGoalAndRadius(NiPoint3& point, float& radius) const = 0;
    virtual void ReservedPathQuery9() const = 0;
    virtual bool HasCurrentGoalAngle() const;
    virtual bool CalculateAnticipatedLocation(float distance, NiPoint3& point) const;
    virtual bool CalculateAnticipatedLocationAndDirection(float distance, NiPoint3& point, NiPoint3& direction) const;
    virtual void ReservedPathQuery13() const;
    virtual bool FindPointOnPath(float distance, NiPoint3A& point, NiPoint3A& tangent, float& distanceAlongPath) const;

    bool FindPointOnPath(float afDistance, NiPoint3A& arRetPoint, NiPoint3A& arRetTangent) const;
};

// src: PC_PDB_2019 0x1424f5df0
bool IMovementQueryPathFollowing::FindPointOnPath(float afDistance, NiPoint3A& arRetPoint, NiPoint3A& arRetTangent) const
{
    float unusedParameter = -1.0f;
    return FindPointOnPath(afDistance, arRetPoint, arRetTangent, unusedParameter);
}
}   // namespace f4m_1424f5df0

// @f4 0x1424f5e20
// ISelectIdleFilter::QTweenabilityRequired   imovementselectidle.h:96
namespace f4m_1424f5e30 {
class ISelectIdleFilter;

bool ISelectIdleFilter_QTweenabilityRequired(const ISelectIdleFilter*)
{
    return true;
}
}   // namespace f4m_1424f5e30

// @f4 0x1424f5e30
// MovementSelectIdleUtils::SelectClosestIdleToPath::QTweenabilityRequired   movementselectidleutils.cpp:362
namespace f4m_1424f5e40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
    uint8_t unk25;
};

unsigned int MovementSelectIdleUtils_SelectClosestIdleToPath_QTweenabilityRequired(UnkObject* self) {
    return self->unk25;
}
}   // namespace f4m_1424f5e40

// @f4 0x1424f5e40
// BSTObjectArena<IdleResultMovementData,BSTObjectArenaScrapAlignAlloc<16>,32>::begin   bstobjectarena.h:555
namespace f4m_1424f5e50 {
struct Page
{
    unsigned char data[0x1c00];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}
    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1c00 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin() const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_1424f5e50

// @f4 0x142b39ad0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b39ae0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b39ae0

// @f4 0x142b39af0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b39b00 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b39b00

// @f4 0x142b39b10
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b39b20 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142b39b20

// @f4 0x142b39b30
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b39b40 {
extern float DEG_1_f;
extern float DAT_142c4b1b8;
extern float DEG_5_f;

void init_DEG_5()
{
	DEG_5_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142b39b40

// @f4 0x142b39b50
// `anonymous namespace'::`dynamic initializer for 'fIdleSelectMaxAngleDifferenceInPathSC''   movementselectidleutils.cpp:35
namespace f4m_142b39b60 {
extern float DEG_5_f;
extern float fIdleSelectMaxAngleDifferenceInPathSC_f;

void init_fIdleSelectMaxAngleDifferenceInPathSC()
{
    fIdleSelectMaxAngleDifferenceInPathSC_f = DEG_5_f;
}
}   // namespace f4m_142b39b60

// @f4 0x142b39b70
// `anonymous namespace'::`dynamic initializer for 'fIdleSelectMovementAngleMaxDifferenceSC''   movementselectidleutils.cpp:34
namespace f4m_142b39b80 {
extern float DEG_45_f;
extern float fIdleSelectMovementAngleMaxDifferenceSC_f;

void init_fIdleSelectMovementAngleMaxDifferenceSC()
{
    fIdleSelectMovementAngleMaxDifferenceSC_f = DEG_45_f;
}
}   // namespace f4m_142b39b80

// @f4 0x142b39c70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b39c80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b39c80

// @f4 0x142b39d70
// `anonymous namespace'::`dynamic initializer for 'fPathSelectRotationAngleEpsilonSC''   movementselectidleutils.cpp:33
namespace f4m_142b39d80 {
extern float DEG_15_f;
extern float fPathSelectRotationAngleEpsilonSC_f;

void init_fPathSelectRotationAngleEpsilonSC()
{
    fPathSelectRotationAngleEpsilonSC_f = DEG_15_f;
}
}   // namespace f4m_142b39d80

// @f4 0x142b39e00
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b39e10 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b39e10

// @f4 0x142b39e20
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b39e30 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b39e30

// @f4 0x142c02350
// `anonymous namespace'::`dynamic atexit destructor for 'fMaxAcceptablePercentDesiredSpeedS''
namespace f4m_142c02360 {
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
extern void* DAT_1438a4940;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxAcceptablePercentDesiredSpeed:Pathfinding" (the key of the setting at DAT_1438a4940)
void DestroyINISetting_fMaxAcceptablePercentDesiredSpeed_Pathfinding()
{
	DAT_1438a4940 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a4940));
	Setting_dtor(&DAT_1438a4940);
}
}   // namespace f4m_142c02360

// @f4 0x142c02390
// `anonymous namespace'::`dynamic atexit destructor for 'fMaxAcceptablePercentStartSpeedS''
namespace f4m_142c023a0 {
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
extern void* DAT_1438a4958;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxAcceptablePercentStartSpeed:Pathfinding" (the key of the setting at DAT_1438a4958)
void DestroyINISetting_fMaxAcceptablePercentStartSpeed_Pathfinding()
{
	DAT_1438a4958 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a4958));
	Setting_dtor(&DAT_1438a4958);
}
}   // namespace f4m_142c023a0

// @f4 0x142c023d0
// `anonymous namespace'::`dynamic atexit destructor for 'fMaxOffsetFromPathToIgnoreSqrSC''
namespace f4m_142c023e0 {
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
extern void* DAT_1438a4910;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxOffsetFromPathToIgnoreSqr:Pathfinding" (the key of the setting at DAT_1438a4910)
void DestroyINISetting_fMaxOffsetFromPathToIgnoreSqr_Pathfinding()
{
	DAT_1438a4910 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a4910));
	Setting_dtor(&DAT_1438a4910);
}
}   // namespace f4m_142c023e0

// @f4 0x142c02410
// `anonymous namespace'::`dynamic atexit destructor for 'fMaxPercentDesiredOrientationAngleToTweenS''
namespace f4m_142c02420 {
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
extern void* DAT_1438a4928;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxPercentDesiredOrientationAngleToTween:Pathfinding" (the key of the setting at DAT_1438a4928)
void DestroyINISetting_fMaxPercentDesiredOrientationAngleToTween_Pathfinding()
{
	DAT_1438a4928 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a4928));
	Setting_dtor(&DAT_1438a4928);
}
}   // namespace f4m_142c02420

// @f4 0x142c02450
// `anonymous namespace'::`dynamic atexit destructor for 'fPathToAnimLengthMaxMultiplierSC''
namespace f4m_142c02460 {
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
extern void* DAT_1438a48f8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPathToAnimLengthMaxMultiplier:Pathfinding" (the key of the setting at DAT_1438a48f8)
void DestroyINISetting_fPathToAnimLengthMaxMultiplier_Pathfinding()
{
	DAT_1438a48f8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a48f8));
	Setting_dtor(&DAT_1438a48f8);
}
}   // namespace f4m_142c02460

// @f4 0x142c02490
// `anonymous namespace'::`dynamic atexit destructor for 'fWeightOfMovementAnglePercentageToTiesS''
namespace f4m_142c024a0 {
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
extern void* DAT_1438a4988;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWeightOfMovementAnglePercentageToTies:Pathfinding" (the key of the setting at DAT_1438a4988)
void DestroyINISetting_fWeightOfMovementAnglePercentageToTies_Pathfinding()
{
	DAT_1438a4988 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a4988));
	Setting_dtor(&DAT_1438a4988);
}
}   // namespace f4m_142c024a0

// @f4 0x142c024d0
// `anonymous namespace'::`dynamic atexit destructor for 'fWeightOfOrientationPercentageToTiesS''
namespace f4m_142c024e0 {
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
extern void* DAT_1438a4970;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWeightOfOrientationPercentageToTies:Pathfinding" (the key of the setting at DAT_1438a4970)
void DestroyINISetting_fWeightOfOrientationPercentageToTies_Pathfinding()
{
	DAT_1438a4970 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a4970));
	Setting_dtor(&DAT_1438a4970);
}
}   // namespace f4m_142c024e0

// @f4 0x142c02510
// `anonymous namespace'::`dynamic atexit destructor for 'fWeightOfSpeedPercentageToTiesS''
namespace f4m_142c02520 {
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
extern void* DAT_1438a49a0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWeightOfSpeedPercentageToTies:Pathfinding" (the key of the setting at DAT_1438a49a0)
void DestroyINISetting_fWeightOfSpeedPercentageToTies_Pathfinding()
{
	DAT_1438a49a0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a49a0));
	Setting_dtor(&DAT_1438a49a0);
}
}   // namespace f4m_142c02520

// @f4 0x142c02550
// `anonymous namespace'::`dynamic atexit destructor for 'fWrongRotationalDirectionAdditiveToTiesS''
namespace f4m_142c02560 {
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
extern void* DAT_1438a49b8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWrongRotationalDirectionAdditiveToTies:Pathfinding" (the key of the setting at DAT_1438a49b8)
void DestroyINISetting_fWrongRotationalDirectionAdditiveToTies_Pathfinding()
{
	DAT_1438a49b8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a49b8));
	Setting_dtor(&DAT_1438a49b8);
}
}   // namespace f4m_142c02560
