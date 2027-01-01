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
