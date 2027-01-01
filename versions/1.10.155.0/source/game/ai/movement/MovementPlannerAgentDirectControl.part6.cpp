#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f3c0e0
// MovementPlannerAgentDirectControl::GetTargetDirection   movementplanneragentdirectcontrol.cpp:137
namespace f4m_140f3c0f0 {
// Takes the read lock.  src: reasoned name
extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
// Releases the read lock.  src: reasoned name
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Holds the spin lock for the enclosing scope.  src: reasoned name
class LockGuard
{
public:
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { BSReadWriteLock_LockForRead(&lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            BSReadWriteLock_UnlockRead(m_lock);
    }

    BSSpinLock* m_lock;
};

// The object holding the lock at +0x30.  src: reasoned name
struct Object
{
    uint8_t    pad000[0x30];
    BSSpinLock lock30;   // +0x30
    uint8_t    pad038[0x08];
    uint8_t    field40;  // +0x40
};

// Locks the object and returns the field at +0x40.  src: reasoned name
uint8_t* MovementPlannerAgentDirectControl_GetTargetDirection(Object* self)
{
    LockGuard guard(self->lock30);
    return &self->field40;
}
}   // namespace f4m_140f3c0f0

// @f4 0x140f3c120
// MovementPlannerAgentDirectControl::GetTargetSpeed   movementplanneragentdirectcontrol.cpp:146
namespace f4m_140f3c130 {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct ScopedLock_140f3c130
{
    ScopedLock_140f3c130(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedLock_140f3c130()
    {
        if (held != 0)
            BSReadWriteLock_UnlockRead(held);
    }

    void* held;
};

struct Owner_140f3c130
{
    char pad00[0x30];
    void* lock30;
    char pad38[0x50 - 0x38];
    float value50;
};

float MovementPlannerAgentDirectControl_GetTargetSpeed(Owner_140f3c130* self)
{
    ScopedLock_140f3c130 lock((void*)&self->lock30);

    return self->value50;
}
}   // namespace f4m_140f3c130

// @f4 0x140f3c170
// MovementPlannerAgentDirectControl::SetTargetDirection   movementplanneragentdirectcontrol.cpp:154
namespace f4m_140f3c180 {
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

// src: reasoned point update protected by the embedded write lock.
void SetLockedPoint(void *object, const NiPoint3 &point) {
  uint8_t *data = static_cast<uint8_t *>(object);
  ScopedWriteLock guard(reinterpret_cast<BSReadWriteLock *>(data + 0x30));
  *reinterpret_cast<NiPoint3 *>(data + 0x40) = point;
}
}   // namespace f4m_140f3c180

// @f4 0x140f3c1d0
// MovementPlannerAgentDirectControl::SetTargetSpeed   movementplanneragentdirectcontrol.cpp:163
namespace f4m_140f3c1e0 {
void BSReadWriteLock_LockForWrite(void* object);
void BSReadWriteLock_UnlockWrite(void* object);

struct ScopedWriteLock_140f3c1e0
{
    ScopedWriteLock_140f3c1e0(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~ScopedWriteLock_140f3c1e0()
    {
        if (held != 0)
            BSReadWriteLock_UnlockWrite(held);
    }

    void* held;
};

struct Owner140f3c1e0_140f3c1e0
{
    char pad00[0x30];
    void* unk30;
    char pad38[0x18];
    float unk50;
};

void MovementPlannerAgentDirectControl_SetTargetSpeed(Owner140f3c1e0_140f3c1e0* self, float value)
{
    ScopedWriteLock_140f3c1e0 lock((void*)&self->unk30);

    self->unk50 = value;
}
}   // namespace f4m_140f3c1e0

// @f4 0x140f3c2b0
// MovementPlannerAgentDirectControl::ClearTargetMovement   movementplanneragentdirectcontrol.cpp:180
namespace f4m_140f3c2c0 {
class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

extern NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO
extern NiPoint3 NiPoint3_INFINITY_POINT3;

class BSPathingFaceTarget
{
public:
    int iType;              // 0x00
    NiPoint3 Direction;     // 0x04
    int iTarget;            // 0x10
    float fMinAngle;        // 0x14
    float fMaxAngle;        // 0x18
    int pad1c;
};
class MovementVector
{
public:
    NiPoint3 Vector;        // 0x00
    int pad0c;
    int iType;              // 0x10
    char pad14[0xc];
};

class MovementPlannerAgentDirectControl
{
public:
    void ClearTargetMovement();

    char MovementPlannerAgent_and_IMovementQueryState[0x28];
    void* pRegisterInterface;           // 0x28
    BSReadWriteLock Lock;               // 0x30
    char pad38[8];
    MovementVector TargetVector;        // 0x40
    BSPathingFaceTarget Target;         // 0x60
};

// src: PC_PDB_2019 0x140f3c2c0
void MovementPlannerAgentDirectControl::ClearTargetMovement()
{
    BSAutoWriteLock lock(&Lock);
    NiPoint3 kDir = NiPoint3_INFINITY_POINT3;
    Target.iType = 0;
    Target.iTarget = 0;
    Target.Direction = kDir;
    Target.fMinAngle = 3.402823466e+38f;
    Target.fMaxAngle = 3.402823466e+38f;
    TargetVector.Vector = NiPoint3_ZERO;
    TargetVector.iType = 0;
}
}   // namespace f4m_140f3c2c0

// @f4 0x140f3c350
// MovementPlannerAgentDirectControl::QFaceTarget   movementplanneragentdirectcontrol.cpp:188
namespace f4m_140f3c360 {
// Takes the read lock.  src: reasoned name
extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
// Releases the read lock.  src: reasoned name
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Holds the spin lock for the enclosing scope.  src: reasoned name
class LockGuard
{
public:
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { BSReadWriteLock_LockForRead(&lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            BSReadWriteLock_UnlockRead(m_lock);
    }

    BSSpinLock* m_lock;
};

// The object holding the lock at +0x10.  src: reasoned name
struct Object
{
    uint8_t    pad000[0x10];
    BSSpinLock lock10;   // +0x10
    uint8_t    pad018[0x28];
    uint8_t    field40;  // +0x40
};

// Locks the object and returns the field at +0x40.  src: reasoned name
uint8_t* MovementPlannerAgentDirectControl_QFaceTarget(Object* self)
{
    LockGuard guard(self->lock10);
    return &self->field40;
}
}   // namespace f4m_140f3c360

// @f4 0x142be54b0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementPlannerAgentDirectControl''
namespace f4m_142be54c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad3b28;

void destroy_autoRegisterMovementPlannerAgentDirectControl()
{
    DAT_145ad3b28 = &DAT_142c69048;
}
}   // namespace f4m_142be54c0
