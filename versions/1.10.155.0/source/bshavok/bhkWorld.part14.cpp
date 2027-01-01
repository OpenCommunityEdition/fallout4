#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include <xmmintrin.h>
#include "NiObject.h"
#include "Setting.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "NiRefObject.h"

// @f4 0x141d78860
// bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::~ThreadLocalCharRBDeferredCmds
namespace f4m_141d78870 {
// Destroys the three deferred-command arrays of one thread: each array gives its block back to its allocator, then
// its base and its allocator are destroyed (the last of them called in tail position).

// The heap block of a BSTArray over a 16-byte aligned allocator.  src: PDB 1.10.155 (type and member layout)
class BSTAlignedHeapArrayAllocatorBase
{
public:
    void*    pBuffer;
    uint32_t iAllocSize;
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(BSTAlignedHeapArrayAllocatorBase* allocator);   // BSTAlignedHeapArrayAllocatorBase::Deallocate (src: PDB 1.10.155)
void BSTAlignedHeapArrayAllocatorBase_dtor(BSTAlignedHeapArrayAllocatorBase* allocator);   // its destructor (src: PDB 1.10.155)
void BSTArrayBase_dtor(BSTArrayBase* base);                            // BSTArrayBase's destructor (src: PDB 1.10.155)

// A BSTArray over the aligned allocator; only its teardown is modelled.
struct AlignedHeapArray
{
    ~AlignedHeapArray()
    {
        if (allocator.pBuffer)
        {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTAlignedHeapArrayAllocatorBase_dtor(&allocator);
    }

    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
};

// src: PDB 1.10.155 (class names, member names and layout)
class bhkCharRigidBodyManager
{
public:
    struct ThreadLocalCharRBDeferredCmds
    {
        ~ThreadLocalCharRBDeferredCmds();

        AlignedHeapArray SetCharRBLinVelCmdA;
        AlignedHeapArray AddConstraintImmCmdA;
        AlignedHeapArray HandleBumpedCharacterCmdA;
    };
};

// src: PDB 1.10.155 (function name)
bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::~ThreadLocalCharRBDeferredCmds()
{
}
}   // namespace f4m_141d78870

// @f4 0x141d7a2d0
// BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:602
namespace f4m_141d7a2e0 {
// src: PDB 1.10.155

extern "C" void DeferredPhysicsWorld_Command_ctor(void* dst, void* src);

struct DeferredPhysicsWorld {
    struct hknpBSScaleConvexShapeCommand {};
    template <class T>
    struct Command {
        uint8_t unk00[0x40];
        __forceinline Command(Command&& o) { DeferredPhysicsWorld_Command_ctor(this, &o); }
    };
};

template <uint32_t ALIGN>
class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    public:
        void* data;
        uint32_t capacity;
    };
};

extern "C" void* DAT_142c6b140[];
extern "C" void* DAT_142c496c8[];

struct LocalFunctor_141d7a2e0 {
    void* vftable;
    BSTAlignedHeapArrayAllocator<16>::Allocator* allocator;
    __forceinline LocalFunctor_141d7a2e0(BSTAlignedHeapArrayAllocator<16>::Allocator* a) : vftable(DAT_142c6b140), allocator(a) {}
    __forceinline ~LocalFunctor_141d7a2e0() { vftable = DAT_142c496c8; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add_141d7a2e0(T&& item);
};

template <>
uint32_t BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add_141d7a2e0(
    DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>&& item) {
    uint32_t idx;
    {
        LocalFunctor_141d7a2e0 func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>));
    }
    ::new (static_cast<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>*>(data) + idx) DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>(
        static_cast<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>&&>(item));
    return idx;
}
}   // namespace f4m_141d7a2e0

// @f4 0x141d7e1b0
// hknpWorld::setBodyKeyframed   hknpworld.inl:420
namespace f4m_141d7e1c0 {
struct hknpBodyId {
    hkUint32 m_value;
};

class hknpThreadSafetyCheck {
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

private:
    unsigned char m_stateAndCriticalSection[0x38];
};

class hknpWorldWriteAccess {
public:
    explicit hknpWorldWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    ~hknpWorldWriteAccess() { m_check.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld : public hkReferencedObject {
public:
    enum RebuildCachesMode : int;

    void setBodyMass(hknpBodyId bodyId, float mass);
    void setBodyKeyframed(hknpBodyId bodyId, RebuildCachesMode rebuildCaches);

private:
    unsigned char precedingThreadSafetyCheck[0x690 - sizeof(hkReferencedObject)];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141d7e1c0
void hknpWorld::setBodyKeyframed(hknpBodyId bodyId, RebuildCachesMode)
{
    const hknpWorldWriteAccess writeAccess(m_threadSafetyCheck);
    setBodyMass(bodyId, 0.0f);
}
}   // namespace f4m_141d7e1c0

// @f4 0x141d7e200
// hknpWorld::setBodyStatic   hknpworld.inl:411
namespace f4m_141d7e210 {
struct hknpBodyId
{
    int m_value;
};

struct hknpMotionId
{
    unsigned int m_value;

    hknpMotionId()
        : m_value(0)
    {
    }
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_padding00_690[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setBodyMotion(hknpBodyId bodyId, hknpMotionId motionId, RebuildCachesMode cacheBehavior);
};

class hknpBSWorld : public hknpWorld
{
public:
    void hknpWorld_setBodyStatic(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x141d6d530
void hknpBSWorld::hknpWorld_setBodyStatic(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    setBodyMotion(bodyId, hknpMotionId(), cacheBehavior);
}
}   // namespace f4m_141d7e210
