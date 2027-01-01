#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140f37bc0
// MovementHandlerAgentDirectControl::MovementHandlerAgentDirectControl   movementhandleragentdirectcontrol.cpp:37
namespace f4m_140f37bd0 {
class __declspec(novtable) MovementAgent {
public:
    virtual void Update() = 0;
private:
    unsigned char state[0x10];
};

class __declspec(novtable) IMovementHandlerAgent {
public:
    virtual void Handle() = 0;
};

class __declspec(novtable) HandlerAgentBase_FUN_1424e8480
    : public MovementAgent, public IMovementHandlerAgent {
public:
    HandlerAgentBase_FUN_1424e8480() throw();
};

struct Position {
    float x;
    float y;
    float z;
    Position() {}
    Position(const float& a, const float& b, const float& c) : x(a), y(b), z(c) {}
    void Set(const float& a, const float& b, const float& c) { x = a; y = b; z = c; }
};

struct BSSpinLock_FUN_141b10910 : BSSpinLock {
    BSSpinLock_FUN_141b10910() throw();
};

#pragma pack(push, 4)
struct ZeroBlock_140f37bd0 {
    ZeroBlock_140f37bd0() throw() : a(0), b(0), c(0) {}
    uint64_t a;
    uint32_t b;
    uint64_t c;
};
#pragma pack(pop)

extern const float NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8;

class MovementHandlerAgentDirectControl : public HandlerAgentBase_FUN_1424e8480 { // src: named vtables
public:
    MovementHandlerAgentDirectControl();
    virtual void Update();
    virtual void Handle();

private:
    Position first;                     // 0x20
    uint32_t firstTag;                  // 0x2c
    Position second;                    // 0x30
    ZeroBlock_140f37bd0 zeros;          // 0x3c
    BSSpinLock_FUN_141b10910 lock;                    // 0x50
    Position third;                     // 0x58
    uint32_t thirdTag;                  // 0x64
    Position fourth;                    // 0x68
};

MovementHandlerAgentDirectControl::MovementHandlerAgentDirectControl()
    : first(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8), firstTag(0),
      second(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8)
{
    third.Set(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8);
    thirdTag = 0;
    fourth.Set(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8);
}
}   // namespace f4m_140f37bd0

// @f4 0x140f37d20
// MovementHandlerAgentDirectControl::Init   movementhandleragentdirectcontrol.cpp:72
namespace f4m_140f37d30 {
struct Object;
class Type1_10;

struct Member20_Object
{
	char data[0xc];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	char pad18[0x8];
	Member20_Object k20;
	float f2c;
	Member30_Object k30;
};

class Type1_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual float V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(void*);
	virtual void V9(void*);
};

float IMovementState_NormalizeSpeed(Type1_10*, float);

void MovementHandlerAgentDirectControl_Init(Object* apThis)
{
	apThis->p10->V9(&apThis->k20);
	float r1 = apThis->p10->V5();
	float r2 = IMovementState_NormalizeSpeed(apThis->p10, r1);
	Type1_10* v0 = apThis->p10;
	apThis->f2c = r2;
	v0->V8(&apThis->k30);
}
}   // namespace f4m_140f37d30

// @f4 0x140f38090
// MovementHandlerAgentDirectControl::GetMovementDirectionEuler   movementhandleragentdirectcontrol.cpp:192
namespace f4m_140f380a0 {
struct BSReadWriteLock
{
    uint32_t threadID;
    uint32_t lockValue;

    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

// Holds a read lock for its lifetime.
struct BSAutoReadLock
{
    BSReadWriteLock* lock;

    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }
};

struct LockedData
{
    uint64_t unk00;
};

struct LockedOwner
{
    uint8_t unk00[0x20];
    LockedData data;
    uint8_t unk28[0x28];
    BSReadWriteLock lock;

    LockedData* MovementHandlerAgentDirectControl_GetMovementDirectionEuler();
};

LockedData* LockedOwner::MovementHandlerAgentDirectControl_GetMovementDirectionEuler()
{
    BSAutoReadLock locker(&lock);
    return &data;
}
}   // namespace f4m_140f380a0

// @f4 0x140f380d0
// MovementHandlerAgentDirectControl::GetMovementSpeed   movementhandleragentdirectcontrol.cpp:201
namespace f4m_140f380e0 {
struct SpinLock
{
    uint32_t ownerThread;
    uint32_t depth;
};

void BSReadWriteLock_LockForRead(SpinLock* lock);
void BSReadWriteLock_UnlockRead(SpinLock* lock);

struct LockedScope
{
    SpinLock* lock;

    void Enter(SpinLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(target);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct State
{
    uint8_t inheritedState[0x2c];
    float value;
    uint8_t synchronizedState[0x20];
    SpinLock lock;
};

float MovementHandlerAgentDirectControl_GetMovementSpeed(State* state)
{
    LockedScope scope;
    scope.Enter(&state->lock);
    float value = state->value;
    scope.Leave();
    return value;
}
}   // namespace f4m_140f380e0

// @f4 0x140f38120
// MovementHandlerAgentDirectControl::GetMovementRotationSpeed   movementhandleragentdirectcontrol.cpp:210
namespace f4m_140f38130 {
struct BSReadWriteLock_140f38130
{
    void BSReadWriteLock_LockForRead() throw(); // locks for reading
    void BSReadWriteLock_UnlockRead() throw(); // unlocks for reading
    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker_140f38130
{
    ReadLocker_140f38130(BSReadWriteLock_140f38130* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~ReadLocker_140f38130()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }
    BSReadWriteLock_140f38130* lock;
};

// Reasoned: an object whose data at 0x30 is guarded by the lock at 0x50.
struct FUN_140f38130_Owner
{
    void* MovementHandlerAgentDirectControl_GetMovementRotationSpeed();

    uint8_t                   unk00[0x30];
    uint8_t                   data[0x20]; // 0x30
    BSReadWriteLock_140f38130 lock;       // 0x50
};

// Waits for any writer by taking the read lock once, then returns the data.
void* FUN_140f38130_Owner::MovementHandlerAgentDirectControl_GetMovementRotationSpeed()
{
    {
        ReadLocker_140f38130 locker(&lock);
    }
    return data;
}
}   // namespace f4m_140f38130

// @f4 0x140f38670
// `anonymous namespace'::RampValueAndDecrementTimer<float>   movementhandleragentdirectcontrol.cpp:123
namespace f4m_140f38680 {
extern "C" void RampValueAndDecrementTimer_f(float* a, float* b, float* c, float d)
{
    float cval = *c;
    if (cval > d) {
        float bval = *b;
        float aval = *a;
        float t = (bval - aval) * d;
        t = t / cval;
        t = t + aval;
        *a = t;
        *c = *c - d;
        return;
    }
    if (cval > 0.0f) {
        *a = *b;
        *c = 0.0f;
    }
}
}   // namespace f4m_140f38680

// @f4 0x140f386c0
// `anonymous namespace'::RampValueAndDecrementTimer<NiPoint3>   movementhandleragentdirectcontrol.cpp:123
namespace f4m_140f386d0 {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3 operator+(const NiPoint3& arPoint) const { return NiPoint3(x + arPoint.x, y + arPoint.y, z + arPoint.z); }
    NiPoint3 operator-(const NiPoint3& arPoint) const { return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z); }
    NiPoint3& operator+=(const NiPoint3& arPoint)
    {
        x += arPoint.x;
        y += arPoint.y;
        z += arPoint.z;
        return *this;
    }
    NiPoint3 operator*(float afScalar) const { return NiPoint3(x * afScalar, y * afScalar, z * afScalar); }

    float x, y, z;
};


void RampValueAndDecrementTimer_2(NiPoint3& arCurrent, const NiPoint3& arTarget, float& arTimeLeft, float afDelta)
{
    if (arTimeLeft > afDelta) {
        arCurrent += (arTarget - arCurrent) * afDelta * (1.0f / arTimeLeft);
        arTimeLeft -= afDelta;
    } else if (arTimeLeft > 0.0f) {
        arCurrent = arTarget;
        arTimeLeft = 0.0f;
    }
}
}   // namespace f4m_140f386d0
