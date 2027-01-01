#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include "Setting.h"

// @f4 0x142568090
// PathFollowerStateFollowPathToParameter::PathFollowerStateFollowPathToParameter   pathfollowerstatefollowtoparameter.cpp:56
namespace f4m_1425680a0 {
extern uint8_t DAT_143036718[];
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern void IPathFollowerState_ctor(void);

uint64_t * PathFollowerStateFollowPathToParameter_ctor(uint64_t *argument1)
{
  IPathFollowerState_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_143036718);
  *(float *)(argument1 + 2) = NiPoint3_ZERO;
  *(float *)((int64_t)argument1 + 0x14) = DAT_145c08da4;
  *(float *)(argument1 + 3) = DAT_145c08da8;
  argument1[4] = 0;
  argument1[5] = 0;
  argument1[6] = 0;
  *(uint16_t *)(argument1 + 7) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x3a) = 0;
  return argument1;
}
}   // namespace f4m_1425680a0

// @f4 0x142568100
// PathFollowerStateFollowPathToParameter::~PathFollowerStateFollowPathToParameter   pathfollowerstatefollowtoparameter.cpp:62
namespace f4m_142568110 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MovementCorrection_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void IPathFollowerState_dtor(void* self);
extern "C" void* DAT_143036718;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct RefCounted_142568110 {
    volatile long refCount;
};

struct Cls_142568110 {
    void* vtable;
    uint8_t unk08[0x20];
    RefCounted_142568110* unk28;
};

extern "C" void PathFollowerStateFollowPathToParameter_dtor(Cls_142568110* self)
{
    RefCounted_142568110* rbx = self->unk28;
    self->vtable = &DAT_143036718;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(rbx) + 0x170);
            MovementCorrection_dtor(reinterpret_cast<uint8_t*>(rbx) + 4);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
        }
    }
    IPathFollowerState_dtor(self);
}
}   // namespace f4m_142568110

// @f4 0x142568180
// PathFollowerStateFollowPathToParameter::Init   pathfollowerstatefollowtoparameter.cpp:79
namespace f4m_142568190 {
struct TargetData_142567f20;

struct Obj_142568190 {
    uint8_t unk00[0x10];      
    uint8_t unk10[0x10];      
    uint64_t unk20;           
    void* unk28;              
    float unk30;              
    float unk34;              
    uint8_t unk38;            
    uint8_t unk39;            
    uint8_t unk3a;            
};

struct Ctx_142568190 {
    uint8_t unk00[0x28];      
    void* unk28;              
};
void BSTSmartPointerIntrusiveRefCount_Release(TargetData_142567f20*);
bool BSPathingSolution_ComputeLocationFromParameter(void* first, float value, void* data);

void PathFollowerStateFollowPathToParameter_Init(Obj_142568190* obj, Ctx_142568190* context, float arg3, uint8_t arg4, float arg5, uint64_t arg6, bool arg7)
{
    void* old = obj->unk28;
    int found = 0;
    uint8_t flags = arg4;

    if (old) {
        obj->unk28 = 0;
        BSTSmartPointerIntrusiveRefCount_Release(reinterpret_cast<TargetData_142567f20*>(old));
    }
    obj->unk30 = arg3;
    obj->unk20 = arg6;
    obj->unk34 = arg5;
    found = arg7 && BSPathingSolution_ComputeLocationFromParameter(context->unk28, arg5, obj->unk10);
    obj->unk3a = flags;
    obj->unk39 = found;
    obj->unk38 = 0;
}
}   // namespace f4m_142568190

// @f4 0x142568220
// PathFollowerStateFollowPathToParameter::Init   pathfollowerstatefollowtoparameter.cpp:100
namespace f4m_142568230 {
// 142 B: constructor-style initializer — refcounted pointer assign (incref new,
// store, release old via helper), two field stores, then a `&&`-gated init call
// whose bool result and two more bytes land at +0x39/+0x3a/+0x38.
struct R {
    volatile long refs;
};

struct A {
    unsigned char pad[0x28];
    void* field28;
};

struct S {
    unsigned char pad[0x10];
    unsigned char out[0x10];
    void* field20;
    R* field28;
    float f30;
    float f34;
    unsigned char field38;
    unsigned char field39;
    unsigned char field3a;
};

extern void BSTSmartPointerIntrusiveRefCount_Release(R* old);
extern char BSPathingSolution_ComputeLocationFromParameter(void* a, float f, unsigned char* out);

// src: reasoned name (config constructor with refcounted source assign)
void PathFollowerStateFollowPathToParameter_Init_2(S* self, A* a2, R** a3, float f, bool b1, float f2, void* p, bool b2)
{
    R* n = *a3;
    R* o = self->field28;
    if (n != o) {
        if (n)
            _InterlockedIncrement(&n->refs);
        self->field28 = n;
        BSTSmartPointerIntrusiveRefCount_Release(o);
    }
    self->field20 = p;
    self->f30 = f;
    self->f34 = f2;
    int r = (b2 && BSPathingSolution_ComputeLocationFromParameter(a2->field28, f2, self->out) != 0);
    self->field39 = (unsigned char)r;
    self->field3a = b1;
    self->field38 = 0;
}
}   // namespace f4m_142568230

// @f4 0x1425682c0
// PathFollowerStateFollowPathToParameter::Init   pathfollowerstatefollowtoparameter.cpp:117
namespace f4m_1425682d0 {
struct Self1425682d0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    bool value38;
};

void PathFollowerStateFollowPathToParameter_Init_3(Self1425682d0* self) {
    self->value38 = false;
}
}   // namespace f4m_1425682d0

// @f4 0x142568840
// PathFollowerStateFollowPathToParameter::SaveGame   pathfollowerstatefollowtoparameter.cpp:403
namespace f4m_142568850 {
class Writer_142568850 {
public:
    virtual void unk00();
    virtual void unk08(float value);
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(int value);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50(uint8_t value);
};

class Reader_142568850 {
public:
    virtual void unk00();
    virtual int unk08(void* value);
};

struct Settings_142568850 {
    uint8_t unk00[0x10];
    float value10;
    float value14;
    float value18;
    uint8_t unk1c[0x4];
    void* value20;
    uint8_t unk28[0x8];
    float value30;
    float value34;
    uint8_t unk38;
    uint8_t unk39;
    uint8_t unk3a;
};

void PathFollowerStateFollowPathToParameter_SaveGame(Settings_142568850* self, Writer_142568850* writer, Reader_142568850* reader)
{
    writer->unk08(self->value30);
    writer->unk50(self->unk3a);
    writer->unk08(self->value34);
    int value = reader->unk08(self->value20);
    writer->unk20(value);
    writer->unk50(self->unk38);
    writer->unk50(self->unk39);
    writer->unk08(self->value10);
    writer->unk08(self->value14);
    writer->unk08(self->value18);
}
}   // namespace f4m_142568850

// @f4 0x142568900
// PathFollowerStateFollowPathToParameter::LoadGame   pathfollowerstatefollowtoparameter.cpp:419
namespace f4m_142568910 {
// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<float>::Read,
// PathingStreamLoadGame::GetDynamicDataVersionNumber at vtable slot 0x98)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool ReadUInt32(uint32_t& arValue);
    virtual bool Unknown28();
    virtual bool Unknown30();
    virtual bool Unknown38();
    virtual bool Unknown40();
    virtual bool Unknown48();
    virtual bool ReadBool(bool& arValue);
    virtual bool Unknown58();
    virtual bool Unknown60();
    virtual bool Unknown68();
    virtual bool Unknown70();
    virtual bool Unknown78();
    virtual bool Unknown80();
    virtual bool Unknown88();
    virtual bool Unknown90();
    virtual uint32_t GetDynamicDataVersionNumber() const;
};

// Checks whether a path follower reached the end of its path.  src: RTTI (ICheckEndReachedFunctor)
struct ICheckEndReachedFunctor;

// Turns end-reached functors into ids for save games and back.  src: RTTI (ICheckEndReachedFunctorMapper)
struct ICheckEndReachedFunctorMapper {
    virtual ~ICheckEndReachedFunctorMapper();
    virtual uint32_t Unknown08(const ICheckEndReachedFunctor* apFunctor) const;
    virtual const ICheckEndReachedFunctor* Unknown10(uint32_t auiID) const;
};

// A 16-byte aligned point.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// Reads and writes values on pathing streams.  src: f4decomp_symbols.json (BSPathingStream::Trait)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<NiPoint3A> {
        static bool Read(BSPathingStreamRead& arStream, NiPoint3A& arValue)
        {
            Trait<float>::Read(arStream, arValue.x);
            Trait<float>::Read(arStream, arValue.y);
            return Trait<float>::Read(arStream, arValue.z);
        }
    };
}

// The reference-count policy of an intrusively counted smart pointer.  src: f4decomp_symbols.json (BSTSmartPointerIntrusiveRefCount::Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObject);
    static void Release(T* apObject);
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* apObject)
    {
        T* old = pObject;
        if (old != apObject) {
            if (apObject) {
                RefCount<T>::Acquire(apObject);
            }
            pObject = apObject;
            if (old) {
                RefCount<T>::Release(old);
            }
        }
        return *this;
    }

    T* pObject;
};

class PathIdleData;

// A state of a path follower.  src: PC_PDB_2019 IPathFollowerState
class IPathFollowerState {
public:
    virtual ~IPathFollowerState();
    virtual void LoadGame(BSPathingStreamRead& arStream, const ICheckEndReachedFunctorMapper& arFunctorMapper);
};

// Follows a path to a parameter along it.  src: PC_PDB_2019 PathFollowerStateFollowPathToParameter
class PathFollowerStateFollowPathToParameter : public IPathFollowerState {
public:
    virtual void LoadGame(BSPathingStreamRead& arStream, const ICheckEndReachedFunctorMapper& arFunctorMapper);

    NiPoint3A GoalPosition;
    const ICheckEndReachedFunctor* pEndReachedFunctor;
    BSTSmartPointer<PathIdleData> spAnimationAtEndParameter;
    float fNextNodeSpeed;
    float fNextNodeParameter;
    bool bActorVectorToPathContributing;
    bool bPassedParameterIsGoal;
    bool bNextNodeSpeedNormalized;
};

// Reads the speed, the parameter, the end-reached functor by its id, the flags and the goal from a save game.
// src: PC_PDB_2019 0x142568910
void PathFollowerStateFollowPathToParameter::LoadGame(BSPathingStreamRead& arStream, const ICheckEndReachedFunctorMapper& arFunctorMapper)
{
    arStream.ReadFloat(fNextNodeSpeed);
    if (arStream.GetDynamicDataVersionNumber() >= 28) {
        arStream.ReadBool(bNextNodeSpeedNormalized);
    } else {
        bNextNodeSpeedNormalized = false;
    }
    arStream.ReadFloat(fNextNodeParameter);
    uint32_t uifunctorIndex = 0xffffffff;
    arStream.ReadUInt32(uifunctorIndex);
    pEndReachedFunctor = arFunctorMapper.Unknown10(uifunctorIndex);
    arStream.ReadBool(bActorVectorToPathContributing);
    arStream.ReadBool(bPassedParameterIsGoal);
    BSPathingStream::Trait<NiPoint3A>::Read(arStream, GoalPosition);
    spAnimationAtEndParameter = 0;
}
}   // namespace f4m_142568910

// @f4 0x1425689f0
// PathFollowerStateFollowPathToParameter::SetAnimationAtEndOnLoad   pathfollowerstatefollowtoparameter.cpp:438
namespace f4m_142568a00 {
struct Counted_142568a00 {
    volatile long refCount;
};

void BSTSmartPointerIntrusiveRefCount_Release(Counted_142568a00* object);  // drops one reference

// Assigns a reference-counted pointer to the member at +0x28: takes a reference on the new pointee and drops the old one.
void PathFollowerStateFollowPathToParameter_SetAnimationAtEndOnLoad(char* object, Counted_142568a00* const* source)
{
    Counted_142568a00* incoming = *source;
    Counted_142568a00* old = *reinterpret_cast<Counted_142568a00**>(object + 0x28);
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *reinterpret_cast<Counted_142568a00**>(object + 0x28) = incoming;
        BSTSmartPointerIntrusiveRefCount_Release(old);
    }
}
}   // namespace f4m_142568a00

// @f4 0x142568a20
// PathFollowerStateFollowPathToParameter::ComputeCurrentPathDirection   pathfollowerstatefollowtoparameter.cpp:131
namespace f4m_142568a30 {
class NiPoint3A
{
public:
    NiPoint3A() {}
    NiPoint3A operator-(const NiPoint3A& o) const { NiPoint3A r; r.v = _mm_sub_ps(v, o.v); return r; }
    __m128 v;
};

class BSPathingSolution;

struct PathFollowerActor
{
    char pad0[0xc0];
    float fSpeed;
};

struct PathFollowerData
{
    NiPoint3A kPosition;
    char pad10[0x10];
    PathFollowerActor* pActor;
    BSPathingSolution* pSolution;
    char pad30[0x10];
    NiPoint3A* pTarget;
    float fDistance;
};

class PathFollowerStateFollowPathToParameter
{
public:
    static bool ComputeCurrentPathDirection(const PathFollowerData& arDataC, NiPoint3A& arRetDirection);
    static bool ComputeCurrentPathDirection(const BSPathingSolution& arSolution, const NiPoint3A& arOffset, float afSpeed, float afDistance, const NiPoint3A& arTarget, NiPoint3A& arRetDirection);
};

// src: PC_PDB_2019 0x142568a30
bool PathFollowerStateFollowPathToParameter::ComputeCurrentPathDirection(const PathFollowerData& arDataC, NiPoint3A& arRetDirection)
{
    if (arDataC.pSolution && arDataC.pActor)
    {
        const NiPoint3A& kTarget = *arDataC.pTarget;
        float fDistance = arDataC.fDistance;
        float fSpeed = arDataC.pActor->fSpeed;
        if (ComputeCurrentPathDirection(*arDataC.pSolution, kTarget - arDataC.kPosition, fSpeed, fDistance, kTarget, arRetDirection))
            return true;
    }
    return false;
}
}   // namespace f4m_142568a30

// @f4 0x142568a90
// PathFollowerStateFollowPathToParameter::ComputeCurrentPathDirection   pathfollowerstatefollowtoparameter.cpp:146
namespace f4m_142568aa0 {
struct __declspec(align(16)) PathVector : NiPoint3 {
    float w;
    operator __m128() const { return _mm_load_ps(&x); }
    PathVector &operator=(__m128 v) {
        _mm_store_ps(&x, v);
        return *this;
    }
};
struct PathPoint {
    NiPoint3 position;
    unsigned char pathData[60];
};
struct PathPoints : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    unsigned length() const { return size; }
    const PathPoint *dataPtr() const { return static_cast<const PathPoint *>(data); }
    const PathPoint &operator[](unsigned i) const { return dataPtr()[i]; }
    const PathPoint *lookup(unsigned i) const {
        if (empty())
            return 0;
        return &(*this)[i];
    }
};
struct MovementPath {
    unsigned char pathState[0x90];
    PathPoints points;
    const PathPoint *BSPathingSolution_GetLastNode() const { return points.lookup(points.length() - 1); }
    bool BSPathingSolution_FindTangentOnPath(float parameter, PathVector *direction);
    bool BSPathingSolution_FindPointOnPath(float parameter, float distance, bool forward, float *sampledParameter,
                       PathVector *position, float scale);
};
extern float fSmallVectorSqrLengthS;
extern const __m128 DirectX_g_XMInfinity;

static __m128 dot3(__m128 a, __m128 b) {
    __m128 product = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 1, 2, 1));
    product = _mm_add_ss(product, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(product, yz);
}

static float projection(__m128 a, __m128 b) {
    __m128 sum = dot3(a, b);
    __m128 all = _mm_shuffle_ps(sum, sum, 0);
    return _mm_cvtss_f32(all);
}
static const float sampleDistance = 10.0f;
bool PathFollowerStateFollowPathToParameter_ComputeCurrentPathDirection(MovementPath *path, const PathVector &motion, float tolerance, float parameter,
                   const PathVector &origin, PathVector &heading) {
    path->BSPathingSolution_FindTangentOnPath(parameter, &heading);
    float along = projection(motion, heading);
    float squared = projection(heading, heading);
    bool found;
    if (squared > fSmallVectorSqrLengthS &&
        (along >= 0.0f || !(motion.x * motion.x + motion.y * motion.y > tolerance * tolerance)))
        found = true;
    else {
        float sampledParameter = 0;
        found = path->BSPathingSolution_FindPointOnPath(parameter, sampleDistance, true, &sampledParameter, &heading, 1.0f);
        if (found) {
            heading = _mm_sub_ps(heading, origin);
        } else {
            found = path->BSPathingSolution_FindPointOnPath(parameter, sampleDistance, false, &sampledParameter, &heading,
                                        1.0f);
            if (found) {
                heading = _mm_sub_ps(heading, origin);
                heading = _mm_mul_ps(heading, _mm_set1_ps(-1.0f));
            } else {
                const PathPoint *end = path->BSPathingSolution_GetLastNode();
                if (end) {
                    static_cast<NiPoint3 &>(heading) = end->position;
                    heading = _mm_sub_ps(heading, origin);
                    found = projection(heading, heading) >= fSmallVectorSqrLengthS;
                }
            }
        }
    }
    if (found) {
        __m128 sum = dot3(heading, heading);
        __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
        __m128 direction = _mm_div_ps(heading, length);
        direction = _mm_and_ps(direction, _mm_cmpneq_ps(length, _mm_setzero_ps()));
        heading = _mm_and_ps(direction, _mm_cmpneq_ps(length, DirectX_g_XMInfinity));
    }
    return found;
}
}   // namespace f4m_142568aa0

// @f4 0x142568cc0
// PathFollowerStateFollowPathToParameter::ComputeCurrentMovementDirection   pathfollowerstatefollowtoparameter.cpp:209
namespace f4m_142568cd0 {
void PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection(void* object, bool* result, void* argument);

// Calls PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection with a result flag that starts false; the flag is not used afterwards.
void PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection_2(void* object, void* argument)
{
    bool result = false;
    PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection(object, &result, argument);
}
}   // namespace f4m_142568cd0

// @f4 0x142568cf0
// PathFollowerStateFollowPathToParameter::ComputePotentialMovementDirection   pathfollowerstatefollowtoparameter.cpp:219
namespace f4m_142568d00 {
void PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection(void* object, bool* result, void* argument);

// Calls PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection on the target with a copy of the object's flag at +0x38.
void PathFollowerStateFollowPathToParameter_ComputePotentialMovementDirection(const char* object, void* target, void* argument)
{
    bool flag = *reinterpret_cast<const bool*>(object + 0x38);
    PathFollowerStateFollowPathToParameter_ComputeCurrentMovementDirection(target, &flag, argument);
}
}   // namespace f4m_142568d00

// @f4 0x142568f70
// PathFollowerStateFollowPathToParameter::`scalar deleting destructor'
namespace f4m_142568f80 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct PathFollowerStateFollowPathToParameter
{
    void PathFollowerStateFollowPathToParameter_dtor();
    PathFollowerStateFollowPathToParameter* PathFollowerStateFollowPathToParameter_scalar_deleting_destructor(uint32_t deleteFlags);
};

PathFollowerStateFollowPathToParameter*
PathFollowerStateFollowPathToParameter::PathFollowerStateFollowPathToParameter_scalar_deleting_destructor(uint32_t deleteFlags)
{
    PathFollowerStateFollowPathToParameter_dtor();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142568f80

// @f4 0x142b40740
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b40750 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142b40750

// @f4 0x142b40760
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b40770 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b40770

// @f4 0x142b40780
// `anonymous namespace'::`dynamic initializer for 'MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC''   pathfollowerstatefollowtoparameter.cpp:35
namespace f4m_142b40790 {
extern float DEG_15_f;
extern float MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC_f;

void init_MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC()
{
    MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC_f = DEG_15_f;
}
}   // namespace f4m_142b40790

// @f4 0x142b407a0
// `anonymous namespace'::`dynamic initializer for 'bPathFollowerTweenBackToPathCenter''   pathfollowerstatefollowtoparameter.cpp:40
namespace f4m_142b407b0 {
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
extern Setting DAT_1438ad678;   // INISetting "bPathFollowerTweenBackToPathCenter:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bPathFollowerTweenBackToPathCenter();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPathFollowerTweenBackToPathCenter:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bPathFollowerTweenBackToPathCenter:Pathfinding" (the key of the setting at DAT_1438ad678)
void InitINISetting_bPathFollowerTweenBackToPathCenter_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438ad678);
    etMemContextS = uiSaved;
    atexit_f(destroy_bPathFollowerTweenBackToPathCenter);
}
}   // namespace f4m_142b407b0

// @f4 0x142b40870
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b40880 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b40880

// @f4 0x142b40890
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b408a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b408a0

// @f4 0x142b408b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b408c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b408c0

// @f4 0x142c040b0
// `anonymous namespace'::`dynamic atexit destructor for 'bPathFollowerTweenBackToPathCenter''
namespace f4m_142c040c0 {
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
extern void* DAT_1438ad678;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bPathFollowerTweenBackToPathCenter:Pathfinding" (the key of the setting at DAT_1438ad678)
void DestroyINISetting_bPathFollowerTweenBackToPathCenter_Pathfinding()
{
	DAT_1438ad678 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438ad678));
	Setting_dtor(&DAT_1438ad678);
}
}   // namespace f4m_142c040c0

// @f4 0x142c040f0
// `anonymous namespace'::`dynamic atexit destructor for 'fDistFromPathForFollowingRadiusMultSC''
namespace f4m_142c04100 {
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
extern void* DAT_1438ad660;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDistFromPathForFollowingRadiusMult:Pathfinding" (the key of the setting at DAT_1438ad660)
void DestroyINISetting_fDistFromPathForFollowingRadiusMult_Pathfinding()
{
	DAT_1438ad660 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438ad660));
	Setting_dtor(&DAT_1438ad660);
}
}   // namespace f4m_142c04100
