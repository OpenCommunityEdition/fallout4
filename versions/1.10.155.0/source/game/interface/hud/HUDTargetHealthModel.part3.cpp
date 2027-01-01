#include "f4_common.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x140ada550
// HUDTargetHealthModel::GetAngleDeltaToPlayer   hudtargethealthmodel.cpp:67
namespace f4m_140ada560 {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    float GetUnclampedZAngleFromVector() const;

    float x, y, z;
};

class NiPoint3A
{
public:
    union
    {
        __m128 m_v;
        struct { float x, y, z, w; };
    };
    NiPoint3A operator-(const NiPoint3A& arPt) const
    {
        NiPoint3A result;
        result.m_v = _mm_sub_ps(m_v, arPt.m_v);
        return result;
    }
    operator NiPoint3() const { return NiPoint3(x, y, z); }
};

class Actor
{
public:
    char pad[0xd0];
    NiPoint3A location;
};

template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class PlayerCamera
{
public:
    char pad[0x194];
    float fYaw;
};

extern PlayerCamera* DAT_1458ceb28;
extern Actor* pPlayer;

float GetAngleDelta(float afAngle1, float afAngle2);

class HUDTargetHealthModel
{
public:
    float GetAngleDeltaToPlayer(const NiPointer<Actor>& arspActor) const;
};

// src: PC_PDB_2019 0x140ada560
float HUDTargetHealthModel::GetAngleDeltaToPlayer(const NiPointer<Actor>& arspActor) const
{
    float fResult = 0.0f;
    float fAngle = 0.0f;
    bool bHasDir = false;
    {
        NiPoint3 movedir = arspActor->location - pPlayer->location;
        if (movedir.x != 0.0f || movedir.y != 0.0f)
        {
            fAngle = movedir.GetUnclampedZAngleFromVector();
            bHasDir = true;
        }
    }
    if (bHasDir)
        fResult = GetAngleDelta(DAT_1458ceb28->fYaw, fAngle);
    return fResult;
}
}   // namespace f4m_140ada560

// @f4 0x140adb810
// <lambda_0369d9403e711b80996fe54eab096c63>::operator()   hudtargethealthmodel.cpp:205
namespace f4m_140adb820 {
// The game's point type: the HUD keeps the three components in a four-wide
// aligned vector so the difference of two positions is one vector subtract.
struct NiPoint3 {
    float x;
    float y;
    float z;

    float GetUnclampedZAngleFromVector() const;   // 0x141b8f7d0
};

struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
    float w;
};

struct RefCountBase {
    void** vtable;                 // +0
    volatile long refCount;        // +8
};

struct Actor {
    uint8_t padding0[0x20];
    RefCountBase refBase;          // +0x20
    uint8_t padding30[0xd0 - 0x30];
    NiPoint3A position;            // +0xd0
};

struct PlayerCamera {
    uint8_t padding0[0x194];
    float yaw;                     // +0x194
};

struct Player {
    uint8_t padding0[0xd0];
    NiPoint3A position;            // +0xd0
};

inline __m128 positionDifference(const NiPoint3A* a, const NiPoint3A* b)
{
    return _mm_sub_ps(_mm_load_ps(reinterpret_cast<const float*>(a)),
                      _mm_load_ps(reinterpret_cast<const float*>(b)));
}

struct CachedTarget {
    Actor* actor;                  // +0
    bool resolved;                 // +8
    uint8_t padding9[7];
    void* source;                  // +0x10
};

// The target-health model's cached-target evaluator.  src: PC_PDB_2019
struct lambda_0369d9403e711b80996fe54eab096c63 {
    void* model;                   // +0
    CachedTarget* cached;          // +8

    int operator()() const;
};

extern PlayerCamera* DAT_1458ceb28;
extern Player* volatile pPlayer;
extern const float RAD_TO_DEG;
extern const float DAT_142c48d60;

extern Actor* GetAsActor(void* reference);
extern void** BSTCachedCalculation_op_call(void* source);
float GetAngleDelta(float cameraYaw, float targetAngle);

// src: PC_PDB_2019 0x140adb820
int lambda_0369d9403e711b80996fe54eab096c63::operator()() const
{
    CachedTarget* cached = this->cached;
    if (!cached->resolved)
    {
        cached->actor = GetAsActor(*BSTCachedCalculation_op_call(cached->source));
        if (!cached->resolved)
            cached->resolved = true;
    }

    Actor* actor = cached->actor;
    if (actor)
        _InterlockedIncrement(&actor->refBase.refCount);

    float angle = 0.0f;
    __m128 diff = positionDifference(&actor->position, &pPlayer->position);
    NiPoint3A delta;
    _mm_store_ps(reinterpret_cast<float*>(&delta), diff);
    NiPoint3 direction;
    direction.x = _mm_cvtss_f32(diff);
    direction.y = _mm_cvtss_f32(_mm_shuffle_ps(diff, diff, 0x55));
    direction.z = _mm_cvtss_f32(_mm_shuffle_ps(diff, diff, 0xaa));
    if (direction.x != 0.0f || direction.y != 0.0f)
    {
        angle = direction.GetUnclampedZAngleFromVector();
        angle = GetAngleDelta(DAT_1458ceb28->yaw, angle);
    }

    float degrees = angle * RAD_TO_DEG;
    float rounded = static_cast<float>(static_cast<int>(degrees));
    if (rounded - degrees < 0.0f)
        rounded = rounded + DAT_142c48d60;
    int heading = static_cast<int>(rounded);
    (void)delta;

    if (actor)
    {
        RefCountBase* refBase = &actor->refBase;
        const long count = _InterlockedDecrement(&refBase->refCount);
        if ((count & 0x3ff) == 0)
        {
            typedef void (__fastcall *DestroyFn)(RefCountBase*);
            reinterpret_cast<DestroyFn>(refBase->vtable[1])(refBase);
        }
    }
    return heading;
}
}   // namespace f4m_140adb820

// @f4 0x140adc160
// <lambda_41816e3cf5b4b1ecf322eecf32d58851>::operator()   hudtargethealthmodel.cpp:233
namespace f4m_140adc170 {
struct Closure140adc0e0
{
    float operator()() const;
};

struct CachedPercentFloat
{
    float value;
    uint8_t initialized;
    uint8_t pad05[3];
    Closure140adc0e0 evaluator;

    float Get()
    {
        if (!initialized)
        {
            value = evaluator();
            if (!initialized)
                initialized = 1;
        }
        return value;
    }
};

// src: PC_PDB_2019 0x140adc170 (<lambda_41816e3cf5b4b1ecf322eecf32d58851>::operator())
struct ClampedPercentLambda
{
    CachedPercentFloat* cachedValue;

    float operator()() const;
};

// src: PC_PDB_2019 0x140adc170
float ClampedPercentLambda::operator()() const
{
    if (0.0f == cachedValue->Get())
        return 0.0f;
    float result = cachedValue->Get() * 100.0f;
    if (result > 100.0f)
        return 100.0f;
    return result >= 1.0f ? result : 1.0f;
}
}   // namespace f4m_140adc170
