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

// @f4 0x140f37cf0
// MovementHandlerAgentDirectControl::RegisterWithController   movementhandleragentdirectcontrol.cpp:51
namespace f4m_140f37d00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void MovementHandlerAgentDirectControl_RegisterWithController(UnkObject* self, void* value) {
    self->unk48 = value;
}
}   // namespace f4m_140f37d00

// @f4 0x140f37d00
// MovementHandlerAgentDirectControl::UnregisterWithController   movementhandleragentdirectcontrol.cpp:59
namespace f4m_140f37d10 {
struct Obj {
    char m_pad_0x0[0x48];
    void* m_value;
};

void MovementHandlerAgentDirectControl_UnregisterWithController(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace f4m_140f37d10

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

// @f4 0x140f37d70
// MovementHandlerAgentDirectControl::GetAgentType   movementhandleragentdirectcontrol.cpp:82
namespace f4m_140f37d80 {
extern int DAT_145ad39d8;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentDirectControl_GetAgentType()
{
    if ((DAT_145ad39d8 & 1) == 0)
    {
        DAT_145ad39d8 = DAT_145ad39d8 | 1;
        BSFixedString_ctor(typeString_f, "Direct Control");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_140f37d80

// @f4 0x140f37dd0
// MovementHandlerAgentDirectControl::QClassAgentType   movementhandleragentdirectcontrol.cpp:90
namespace f4m_140f37de0 {
extern int DAT_145ad39d8;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentDirectControl_QClassAgentType()
{
    if ((DAT_145ad39d8 & 1) == 0)
    {
        DAT_145ad39d8 = DAT_145ad39d8 | 1;
        BSFixedString_ctor(typeString_f, "Direct Control");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_140f37de0

// @f4 0x140f37e30
// MovementHandlerAgentDirectControl::GetAgentSaveType   movementhandleragentdirectcontrol.cpp:99
namespace f4m_140f37e40 {
uint8_t MovementHandlerAgentDirectControl_GetAgentSaveType()
{
    return 0x84;
}
}   // namespace f4m_140f37e40

// @f4 0x140f37e40
// MovementHandlerAgentDirectControl::QClassAgentSaveType   movementhandleragentdirectcontrol.cpp:107
namespace f4m_140f37e50 {
uint8_t MovementHandlerAgentDirectControl_QClassAgentSaveType()
{
    return 0x84;
}
}   // namespace f4m_140f37e50

// @f4 0x140f38080
// MovementHandlerAgentDirectControl::UpdateLargeDelta   movementhandleragentdirectcontrol.cpp:184
namespace f4m_140f38090 {
class MovementHandlerAgentDirectControl;

// src: RTTI (slot 3 of MovementHandlerAgentDirectControl's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementHandlerAgentDirectControl_UpdateLargeDelta(MovementHandlerAgentDirectControl* object)
{
}
}   // namespace f4m_140f38090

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

// @f4 0x140f38160
// MovementHandlerAgentDirectControl::SetMovementDirection   movementhandleragentdirectcontrol.cpp:219
namespace f4m_140f38170 {
void BSReadWriteLock_LockForWrite(void* object);
void BSReadWriteLock_UnlockWrite(void* object);

struct ScopedLock_140f38170
{
    ScopedLock_140f38170(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~ScopedLock_140f38170()
    {
        if (held != 0)
            BSReadWriteLock_UnlockWrite(held);
    }

    void* held;
};

struct SourceData_140f38170
{
    uint32_t x;
    uint32_t y;
    uint32_t z;

    SourceData_140f38170& operator=(const SourceData_140f38170& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct TargetObject_140f38170
{
    char pad00[0x20];
    SourceData_140f38170 current;
    char pad2c[0x10];
    uint32_t flags;
    char pad40[0x10];
    void* unk50;
    SourceData_140f38170 saved;
};

void MovementHandlerAgentDirectControl_SetMovementDirection(TargetObject_140f38170* self, const SourceData_140f38170* source)
{
    ScopedLock_140f38170 lock((void*)&self->unk50);

    self->current = *source;
    self->saved = *source;
    self->flags = 0;
}
}   // namespace f4m_140f38170

// @f4 0x140f381d0
// MovementHandlerAgentDirectControl::SetMovementSpeed   movementhandleragentdirectcontrol.cpp:230
namespace f4m_140f381e0 {
struct BSReadWriteLock {
  void UnlockWrite();
};
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *lock);

class ScopedWriteLock {
public:
  explicit ScopedWriteLock(BSReadWriteLock *lock) : lock_(lock) {
    BSReadWriteLock_LockForWrite(lock_);
  }
  ~ScopedWriteLock() {
    if (lock_)
      lock_->UnlockWrite();
  }

private:
  BSReadWriteLock *lock_;
};

// src: reasoned update of two scalar values protected by a write lock.
void SetLockedScalarPair(void *object, float value) {
  uint8_t *data = static_cast<uint8_t *>(object);
  ScopedWriteLock guard(reinterpret_cast<BSReadWriteLock *>(data + 0x50));
  *reinterpret_cast<uint32_t *>(data + 0x40) = 0;
  *reinterpret_cast<float *>(data + 0x2C) = value;
  *reinterpret_cast<float *>(data + 0x64) = value;
}
}   // namespace f4m_140f381e0

// @f4 0x140f38230
// MovementHandlerAgentDirectControl::SetRotationSpeed   movementhandleragentdirectcontrol.cpp:241
namespace f4m_140f38240 {
// Read/write lock used by the object at +0x50.  src: RTTI (BSReadWriteLock)
struct BSReadWriteLock {
    void UnlockWrite();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);   // acquire write lock

struct WriteGuard {
    BSReadWriteLock* lock;
    WriteGuard(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForWrite(lock); }
    ~WriteGuard() { if (lock) lock->UnlockWrite(); }
};

// Source triple copied by the setter.
struct SourceTriple {
    int x;
    int y;
    int z;
};

// Stand-in for the object that owns the lock and the copied position fields.
struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    int posX;
    int posY;
    int posZ;
    int unk3c;
    int unk40;
    int state;
    uint64_t unk48;
    BSReadWriteLock lock;
    int cachedX;
    int cachedY;
    int cachedZ;
};

// MovementHandlerAgentDirectControl_SetRotationSpeed
void MovementHandlerAgentDirectControl_SetRotationSpeed(Target* self, const SourceTriple* src) {
    WriteGuard guard(&self->lock);
    self->posX = src->x; self->posY = src->y; self->posZ = src->z;
    self->cachedX = src->x; self->cachedY = src->y; self->cachedZ = src->z;
    int& s = self->state;
    s = 0;
}
}   // namespace f4m_140f38240

// @f4 0x140f385c0
// MovementHandlerAgentDirectControl::ClearForcedMovement   movementhandleragentdirectcontrol.cpp:312
namespace f4m_140f385d0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Vec3_140f385d0
{
    float x;
    float y;
    float z;
};

struct StateData_140f385d0
{
    Vec3_140f385d0 direction;
    uint32_t flags;
    Vec3_140f385d0 rotation;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
};

struct Agent_140f385d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    StateData_140f385d0 state;
    uint64_t pRegisterInterface;
    uint64_t lock;
    Vec3_140f385d0 targetDirection;
    float targetSpeedMult;
    Vec3_140f385d0 targetRotationSpeed;
};

// src: PC_PDB_2019 0x140f385d0
void MovementHandlerAgentDirectControl_ClearForcedMovement(Agent_140f385d0* agent)
{
    agent->state.direction.x = NiPoint3_ZERO;
    agent->state.direction.y = DAT_145c08da4;
    agent->state.direction.z = DAT_145c08da8;
    (&agent->state.flags)[0] = 0;
    agent->state.rotation.x = NiPoint3_ZERO;
    agent->state.rotation.y = DAT_145c08da4;
    agent->state.rotation.z = DAT_145c08da8;
    agent->targetDirection.x = NiPoint3_ZERO;
    agent->targetDirection.y = DAT_145c08da4;
    agent->targetDirection.z = DAT_145c08da8;
    (&agent->targetSpeedMult)[0] = 0;
    agent->targetRotationSpeed.x = NiPoint3_ZERO;
    agent->targetRotationSpeed.y = DAT_145c08da4;
    (&agent->targetRotationSpeed.z)[0] = DAT_145c08da8;
    agent->state.unk3c = 0;
    agent->state.unk40 = 0;
    agent->state.unk44 = 0;
}
}   // namespace f4m_140f385d0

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

// @f4 0x140f387a0
// AutoRegisterCreator<MovementHandlerAgentDirectControl,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementHandlerAgentDirectControl,BSTCreateFactoryManager<BSFixedSt   bstcreatefactory.h:124
namespace f4m_140f387b0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentDirectControl;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent > {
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
class AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_140f387b0

// @f4 0x140f387f0
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementHandlerA   bstfactory.h:205
namespace f4m_140f38800 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentDirectControl;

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
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140f38800

// @f4 0x140f38840
// AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl>::AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl>   movementagent.h:166
namespace f4m_140f38850 {
// Vtables stored into the object during construction.
extern void* DAT_142d47bd8;
extern void* DAT_142d47c18;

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
    object->vtable = &DAT_142d47bd8;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_142d47c18;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_140f38850

// @f4 0x140f38970
// AutoRegisterCreator<MovementHandlerAgentDirectControl,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140f38980 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentDirectControl;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentDirectControl@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f38980

// @f4 0x140f389c0
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140f389d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentDirectControl;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f389d0

// @f4 0x140f38a10
// AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl>::`scalar deleting destructor'
namespace f4m_140f38a20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentDirectControl;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T> struct AutoRegisterMovementAgentCreator;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentDirectControl@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementHandlerAgentDirectControl@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl> : public AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f38a20

// @f4 0x140f38a60
// BSTDerivedCreator<MovementHandlerAgentDirectControl,MovementAgent>::`scalar deleting destructor'
namespace f4m_140f38a70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentDirectControl;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f38a70

// @f4 0x140f38ab0
// MovementHandlerAgentDirectControl::`scalar deleting destructor'
namespace f4m_140f38ac0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x28];
    void* m48; // +0x48
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d47b18[];
extern unsigned char DAT_142d47b90[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* MovementHandlerAgent_dtor(Object*, int);

Object* MovementHandlerAgentDirectControl_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d47b18;
    apArg1->m18 = DAT_142d47b90;
    if (apArg1->m48 != 0)
    {
        apArg1->m48 = 0;
    }
    MovementHandlerAgent_dtor(apArg1, apArg2);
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
}   // namespace f4m_140f38ac0

// @f4 0x140f38b70
// BSTDerivedCreator<MovementHandlerAgentDirectControl,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_140f38b80 {
class MemoryManager;
class MovementHandlerAgentDirectControl;
class MovementAgent;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern MovementHandlerAgentDirectControl* MovementHandlerAgentDirectControl_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> {
public:
    virtual ~BSTDerivedCreator();
    virtual MovementHandlerAgentDirectControl* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
MovementHandlerAgentDirectControl* BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x78;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return MovementHandlerAgentDirectControl_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140f38b80

// @f4 0x140f38bc0
// BSTDerivedCreator<MovementHandlerAgentDirectControl,MovementAgent>::Destroy   bstcreatefactory.h:111
namespace f4m_140f38bd0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementHandlerAgentDirectControl;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVMovementAgent@@)
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace f4m_140f38bd0

// @f4 0x142aaea90
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aaeaa0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aaeaa0

// @f4 0x142aaeab0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aaeac0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aaeac0

// @f4 0x142aaead0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementHandlerAgentDirectControl''   movementhandleragentdirectcontrol.cpp:28
namespace f4m_142aaeae0 {
extern "C" char typeString_f;
extern "C" unsigned int DAT_145ad39d8;
extern "C" void* DAT_145ad39c8;
extern "C" char DAT_142d47bd8;
extern "C" char DAT_142d47c18;
extern "C" char DAT_142d47c30;
extern "C" char QClassAgentType_2_destroy_typeString_2;
extern "C" char destroy_autoRegisterMovementHandlerAgentDirectControl;
extern "C" void BSFixedString_ctor(void* str, const char* text);
extern "C" void atexit_f(void (*fn)());
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void BSCRC32_GenerateCRC(unsigned int* crc, unsigned __int64 value, int mode);
extern "C" bool BSTScatterTableKernel_SetAt(void* table, void* entries, unsigned int crc, const void* key, void** value, void* functor);
extern "C" void BSTScatterTableBase_Rehash(void* table);
extern "C" void MovementAgent_RegisterSaveType(unsigned char flags, const void* name);

void init_autoRegisterMovementHandlerAgentAngleGain()
{
	unsigned int guard = DAT_145ad39d8;
	if ((guard & 1) == 0)
	{
		DAT_145ad39d8 = guard | 1;
		BSFixedString_ctor(&typeString_f, &DAT_142d47c30);
		atexit_f((void (*)())&QClassAgentType_2_destroy_typeString_2);
	}

	void* factory = &DAT_142d47bd8;
	DAT_145ad39c8 = factory;
	{
		void* factoryObj = &DAT_145ad39c8;
		void* table;
		{
			void* mgr = BSTSingletonImplicit_QInstance();
			table = (char*)mgr + 8;
		}
		unsigned int crc;
		BSCRC32_GenerateCRC(&crc, *(unsigned __int64*)&typeString_f, 0);
		unsigned int crcVal = crc;
		char functor;
		void** valueSlot = &factoryObj;
		while (!BSTScatterTableKernel_SetAt(table, *(void**)((char*)table + 0x618), crcVal, &typeString_f, valueSlot, &functor))
			BSTScatterTableBase_Rehash(table);
	}

	void* vt2 = &DAT_142d47c18;
	DAT_145ad39c8 = vt2;
	MovementAgent_RegisterSaveType(0x84, &typeString_f);
	atexit_f((void (*)())&destroy_autoRegisterMovementHandlerAgentDirectControl);
}
}   // namespace f4m_142aaeae0

// @f4 0x142aaebf0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aaec00 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aaec00

// @f4 0x142aaec10
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aaec20 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aaec20

// @f4 0x142aaec30
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aaec40 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aaec40

// @f4 0x142be5170
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentDirectControl''
namespace f4m_142be5180 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad39c8;

void destroy_autoRegisterMovementHandlerAgentDirectControl_2()
{
    DAT_145ad39c8 = &DAT_142c69048;
}
}   // namespace f4m_142be5180

// @f4 0x142be5180
// `MovementHandlerAgentDirectControl::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142be5190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142be5190
