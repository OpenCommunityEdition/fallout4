#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "havok_base.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "NiObject.h"
#include <emmintrin.h>
#include <new>

// @f4 0x141e1d3e0
// hknpBSCharacterRigidBody::setWorld   bhkcharacterrigidbody.cpp:105
namespace f4m_141e1d3f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x80];
    unsigned char ma8; // +0xa8
};


void* hknpBSCharacterRigidBody_removeWorldSubscriptions(Object*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hknpBSCharacterRigidBody_setWorld(Object* apArg1, void* apArg2)
{
    if ((void*)apArg1->m20 != (void*)apArg2)
    {
        if (apArg1->m20 != 0)
        {
            if (apArg1->ma8 != 0)
            {
                hknpBSCharacterRigidBody_removeWorldSubscriptions(apArg1, apArg2);
            }
            HkRemoveReference(apArg1->m20);
        }
        apArg1->m20 = apArg2;
        if (apArg2 != 0)
        {
            HkAddReference(apArg2);
        }
    }
}
}   // namespace f4m_141e1d3f0

// @f4 0x141e1e190
// hknpBSCharacterRigidBody::addWorldSubscriptions   bhkcharacterrigidbody.cpp:123
namespace f4m_141e1e1a0 {
uint64_t hkSignal2_subscribe(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t hkSignal1_subscribe(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t hknpWorld_getEventSignal(uint64_t, uint32_t, uint32_t);
uint64_t hkSignal2_subscribe_2(uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_142e001d8[];
extern unsigned char hknpCharacterRigidBody_onPreCollideSignal[];
extern unsigned char hknpCharacterRigidBody_onPostSolveSignal[];
extern unsigned char DAT_142e9b1c0[];
extern unsigned char DAT_141e1f778[];

void hknpBSCharacterRigidBody_addWorldSubscriptions(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value1 == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0xa8);
    if (value2 != 0) {
        return;
    }
    hkSignal2_subscribe((value1 + 0x578), arg1, reinterpret_cast<uintptr_t>(hknpCharacterRigidBody_onPreCollideSignal), reinterpret_cast<uintptr_t>(DAT_142e001d8));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    hkSignal1_subscribe((value4 + 0x590), arg1, reinterpret_cast<uintptr_t>(hknpCharacterRigidBody_onPostSolveSignal), reinterpret_cast<uintptr_t>(DAT_142e001d8));
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t callResult3 = hknpWorld_getEventSignal(value7, 2, value6);
    hkSignal2_subscribe_2(callResult3, arg1, reinterpret_cast<uintptr_t>(DAT_141e1f778), reinterpret_cast<uintptr_t>(DAT_142e9b1c0));
    *reinterpret_cast<uint8_t*>(arg1 + 0xa8) = 1;
    return;
}
}   // namespace f4m_141e1e1a0

// @f4 0x141e1e230
// hknpBSCharacterRigidBody::removeWorldSubscriptions   bhkcharacterrigidbody.cpp:135
namespace f4m_141e1e240 {
uint64_t hkSignal_unsubscribeAll(uint64_t, uint64_t);
uint64_t hknpWorld_getEventSignal(uint64_t, uint32_t, uint32_t);

void hknpBSCharacterRigidBody_removeWorldSubscriptions(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value1 == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0xa8);
    if (value2 == 0) {
        return;
    }
    hkSignal_unsubscribeAll((value1 + 0x578), arg1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    hkSignal_unsubscribeAll((value4 + 0x590), arg1);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t callResult3 = hknpWorld_getEventSignal(value7, 2, value6);
    hkSignal_unsubscribeAll(callResult3, arg1);
    *reinterpret_cast<uint8_t*>(arg1 + 0xa8) = 0;
    return;
}
}   // namespace f4m_141e1e240

// @f4 0x141e1e550
// hknpBSCharacterRigidBody::BetweenPhysicsCollideAndSolve_Finish   bhkcharacterrigidbody.cpp:231
namespace f4m_141e1e560 {
class BSTAlignedHeapArrayAllocatorBase {
public:
    void *pBuffer;
    unsigned iAllocSize;
};
template<int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
};
template<class T, class Allocator> class BSTArray : public BSTAlignedHeapArrayAllocatorBase, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    const T *begin() const { return empty() ? 0 : static_cast<const T *>(pBuffer); }
    const T *end() const { return empty() ? 0 : static_cast<const T *>(pBuffer) + size; }
};
class hkContactPoint {
public:
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};
class hknpCharacterRigidBody {
public:
    void setLinearVelocity(const hkVector4f &, const hkSimdFloat32 &, hkBool);
};
class bhkCharacterController {
public:
    void HandleBumpedCharacter(bhkCharacterController &, const hkContactPoint &);
};
class bhkCharacterCollisionHandler {
public:
    virtual ~bhkCharacterCollisionHandler();
    virtual void HandleCharacterCollision(bhkCharacterController &, bhkCharacterController &) = 0;
};
extern bhkCharacterCollisionHandler *DAT_145ad2f70;
extern const hkVector4f DAT_143828470, DAT_143828480;

struct hknpManifold {
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal, m_weldNormal;
    __declspec(align(16)) float m_distances[4];
    hkVector4f m_positions[4];
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
    int m_numVerticesOfQuad;
    const void *m_materialB;
    unsigned m_shapeKeyA, m_shapeKeyB;
    void *m_collisionCache, *m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset, m_comBOffset, m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;

    void init(const hkVector4f &normal, const hkVector4f &position, float distance) {
        hkVector4f *block = reinterpret_cast<hkVector4f *>(this);
        for (int i = sizeof(*this) / sizeof(*block) - 1; i >= 0; --i)
            *block++ = DAT_143828470;
        m_isNewSurface = m_isNewManifold = 1;
        m_shapeKeyA = m_shapeKeyB = ~0u;
        m_invInertiaAndMassFactorA = DAT_143828480;
        m_invInertiaAndMassFactorB = DAT_143828480;
        m_numPoints = 1;
        m_distances[0] = distance;
        m_distances[1] = distance;
        m_distances[2] = distance;
        m_distances[3] = distance;
        m_minimumDistance = distance;
        m_positions[0] = position;
        m_positions[1] = position;
        m_positions[2] = position;
        m_positions[3] = position;
        m_normal = normal;
    }
};
struct hknpBodyId { unsigned value; };
class hknpMaterial;
template <int N> struct hknpMxContactJacobianBase;
class hknpSolverData : public hkBaseObject {
public:
    struct SimpleMaterial {
        float m_friction, m_maxImpulse, m_fractionOfClippedImpulseToApply;
    };
    virtual void clear() = 0;
    virtual void addImmediateContactConstraint(hknpBodyId, hknpBodyId, const hknpManifold &,
        const hknpMaterial *, const hknpMaterial *, const SimpleMaterial &, hknpMxContactJacobianBase<1> **, int *) = 0;
};

class bhkCharRigidBodyManager {
public:
    typedef BSTAlignedHeapArrayAllocator<16>::Allocator Storage;
    struct SetCharRBLinVelCmd {
        hknpCharacterRigidBody *pCharRb;
        hkVector4f LinearVel;
        float TimeStep;
    };
    struct AddConstraintImmediateCmd {
        hkContactPoint ContactPoint;
        hknpSolverData *pSolverData;
        hknpBodyId BodyId, OtherBodyId;
        float MaterialFriction;
    };
    struct HandleBumpedCharacterCmd {
        hkContactPoint ContactPoint;
        bhkCharacterController *pMyController, *pOtherController;
    };
    struct ThreadLocalCharRBDeferredCmds {
        BSTArray<SetCharRBLinVelCmd, Storage> SetCharRBLinVelCmdA;
        BSTArray<AddConstraintImmediateCmd, Storage> AddConstraintImmCmdA;
        BSTArray<HandleBumpedCharacterCmd, Storage> HandleBumpedCharacterCmdA;
    };
};
class hknpBSCharacterRigidBody {
    typedef BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,
        bhkCharRigidBodyManager::Storage> CommandArray;
public:
    static void BetweenPhysicsCollideAndSolve_Finish(const CommandArray *apDeferredCommandsA);
};

// src: PC_PDB_2019 0x141e1e560
void hknpBSCharacterRigidBody::BetweenPhysicsCollideAndSolve_Finish(const CommandArray *apDeferredCommandsA) {
    for (const auto &commands : *apDeferredCommandsA) {
        for (const auto &cmd : commands.SetCharRBLinVelCmdA)
            cmd.pCharRb->setLinearVelocity(cmd.LinearVel, hkSimdFloat32::fromFloat(cmd.TimeStep), false);
        for (const auto &cmd : commands.AddConstraintImmCmdA) {
            hknpSolverData::SimpleMaterial material = { cmd.MaterialFriction, 3.40282e38f, 1.0f };
            hknpManifold manifold;
            manifold.init(cmd.ContactPoint.m_separatingNormal, cmd.ContactPoint.m_position,
                cmd.ContactPoint.m_separatingNormal.getComponent<3>().getReal());
            cmd.pSolverData->addImmediateContactConstraint(cmd.BodyId, cmd.OtherBodyId, manifold,
                0, 0, material, 0, 0);
        }
        for (const auto &cmd : commands.HandleBumpedCharacterCmdA) {
            cmd.pMyController->HandleBumpedCharacter(*cmd.pOtherController, cmd.ContactPoint);
            if (DAT_145ad2f70)
                DAT_145ad2f70->HandleCharacterCollision(*cmd.pMyController, *cmd.pOtherController);
        }
    }
}
}   // namespace f4m_141e1e560

// @f4 0x141e1ead0
// bhkCharacterRigidBody::AddContactConstraintImmediateMT   bhkcharacterrigidbody.cpp:294
namespace f4m_141e1eae0 {
extern const float DAT_142c48d60;               // 1.0f, the "unclipped impulse" fraction
extern const unsigned char DAT_142c6b140[];     // the allocator functor's vftable
extern const float DAT_142cbf224;               // the largest usable impulse

// src: PDB 1.10.155
struct hknpBodyId
{
    unsigned int m_value;
};

// src: PDB 1.10.155
struct hkContactPoint
{
    hkVector4f m_position;
    hkVector4f m_separatingNormal;              // w holds the distance
};

// src: PDB 1.10.155
struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    __declspec(align(16)) float m_distances[4];
    hkVector4f m_positions[4];
};

// src: PDB 1.10.155
struct hknpPaddedManifold : hkcdManifold4
{
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType;
    unsigned char m_useIncreasedIterations;
    unsigned char m_isNewSurface;
    unsigned char m_isNewManifold;
    int m_numVerticesOfQuad;
    const void* m_materialB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    void* m_collisionCache;
    void* m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

struct hknpManifold : hknpPaddedManifold
{
};

// src: PDB 1.10.155
struct hknpCharacterRigidBody
{
    struct ContactPointInfo
    {
        hkContactPoint m_contactPoint;
        hknpBodyId m_otherBodyId;
        float m_stickyFactor;
        unsigned int m_characterShapeKey;
        unsigned int m_otherBodyShapeKey;
        unsigned char m_contactType;
        unsigned char m_debugWasOtherBodyRemoved;
    };
};

// src: PDB 1.10.155
class hknpSolverData
{
public:
    struct SimpleMaterial
    {
        float m_friction;
        float m_maxImpulse;
        float m_fractionOfClippedImpulseToApply;
    };

    virtual void dtr_hkBaseObject();
    virtual void firstVirtualTableFunction();
    virtual void clear();
    virtual void addImmediateContactConstraint(hknpBodyId aBodyId, hknpBodyId aOtherBodyId,
        const hknpManifold* apManifold, const void* apMaterialA, const void* apMaterialB,
        const SimpleMaterial* apSimpleMaterial, void** appJacobian, int* apiNumJacobians);
};

namespace bhkCharRigidBodyManager
{
    // One deferred character contact: the contact point, the solver to hand it to, both bodies and
    // the friction the character sees.  src: PDB 1.10.155
    struct __declspec(align(16)) AddConstraintImmediateCmd
    {
        hkContactPoint ContactPoint;
        hknpSolverData* pSolverData;
        hknpBodyId BodyId;
        hknpBodyId OtherBodyId;
        float MaterialFriction;
    };

    // The command queue of one thread; the allocator is the array's own heap block.
    // src: PDB 1.10.155
    struct AddConstraintImmediateCmdArray : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator, BSTArrayBase
    {
    };

    struct SetCharRBLinVelCmdArray : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator, BSTArrayBase
    {
    };

    struct ThreadLocalCharRBDeferredCmds
    {
        SetCharRBLinVelCmdArray SetCharRBLinVelCmdA;
        AddConstraintImmediateCmdArray AddConstraintImmCmdA;
    };
}

// Only the member this function reads is named; the rest of the character body is opaque here.
// src: PDB 1.10.155
struct hknpBSCharacterRigidBody
{
    unsigned char m_characterRigidBody[0xB0];
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands;
};

class bhkCharacterRigidBody : public NiObject
{
public:
    void AddContactConstraintImmediateMT(const hknpCharacterRigidBody::ContactPointInfo& arContactPoint,
        hknpSolverData* apSolverData, hknpBodyId aBodyId);

    hkRefPtr<hkReferencedObject> spCharRigidObject;
};

// The allocator functor BSTArrayBase::AddUninitialized grows a block through: its vftable and the
// array's own heap allocator.
struct AddConstraintImmediateCmdFunctor
{
    const unsigned char* vftable;
    bhkCharRigidBodyManager::AddConstraintImmediateCmdArray* allocator;

    AddConstraintImmediateCmdFunctor(bhkCharRigidBodyManager::AddConstraintImmediateCmdArray* apAllocator)
        : vftable(DAT_142c6b140), allocator(apAllocator) {}
};

// Deferred path: the character runs inside the physics step, so the command goes into this thread's
// queue and the main thread adds it later.  Otherwise the constraint is added right away.
// src: PC_PDB_2019 0x141e1eae0
void bhkCharacterRigidBody::AddContactConstraintImmediateMT(
    const hknpCharacterRigidBody::ContactPointInfo& arContactPoint, hknpSolverData* apSolverData,
    hknpBodyId aBodyId)
{
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands =
        reinterpret_cast<hknpBSCharacterRigidBody*>(spCharRigidObject.val())->pDeferredCommands;

    if (pDeferredCommands != nullptr)
    {
        bhkCharRigidBodyManager::AddConstraintImmediateCmdArray* pCommands =
            &pDeferredCommands->AddConstraintImmCmdA;

        AddConstraintImmediateCmdFunctor functor(pCommands);

        bhkCharRigidBodyManager::AddConstraintImmediateCmd cmd;
        cmd.ContactPoint = arContactPoint.m_contactPoint;
        cmd.pSolverData = apSolverData;
        cmd.BodyId = aBodyId;
        cmd.OtherBodyId.m_value = arContactPoint.m_otherBodyId.m_value;   // Q14: read out of the contact point up front
        cmd.MaterialFriction = 0.0f;

        uint32_t index = pCommands->AddUninitialized(
            *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), pCommands->iAllocSize,
            sizeof(bhkCharRigidBodyManager::AddConstraintImmediateCmd));

        if (index != 0xFFFFFFFF)
        {
            bhkCharRigidBodyManager::AddConstraintImmediateCmd* pCmd =
                reinterpret_cast<bhkCharRigidBodyManager::AddConstraintImmediateCmd*>(pCommands->pBuffer) + index;

            if (pCmd != nullptr)
                *pCmd = cmd;
        }
    }
    else
    {
        hknpSolverData::SimpleMaterial material;
        hknpManifold manifold;

        const hkSimdFloat32 distance = hkSimdFloat32::fromFloat(
            arContactPoint.m_contactPoint.m_separatingNormal.m_quad.m128_f32[3]);

        hkVector4f distances;
        distances.setAll(distance);

        hkString::memClear16(&manifold, sizeof(manifold) / sizeof(hkQuadFloat32));

        manifold.m_invInertiaAndMassFactorB = g_vectorfConstants[HK_QUADREAL_1];
        manifold.m_minimumDistance = distance;

        distances.store<4, HK_IO_SIMD_ALIGNED>(manifold.m_distances);
        manifold.m_positions[0] = arContactPoint.m_contactPoint.m_position;
        manifold.m_positions[1] = arContactPoint.m_contactPoint.m_position;
        manifold.m_positions[2] = arContactPoint.m_contactPoint.m_position;
        manifold.m_positions[3] = arContactPoint.m_contactPoint.m_position;
        manifold.m_normal = arContactPoint.m_contactPoint.m_separatingNormal;

        manifold.m_invInertiaAndMassFactorA.setZero();
        manifold.m_isNewSurface = 1;
        manifold.m_isNewManifold = 1;

        material.m_maxImpulse = DAT_142cbf224;
        material.m_fractionOfClippedImpulseToApply = DAT_142c48d60;

        manifold.m_shapeKeyA = 0xFFFFFFFF;
        manifold.m_shapeKeyB = 0xFFFFFFFF;
        manifold.m_numPoints = 1;
        material.m_friction = 0.0f;

        apSolverData->addImmediateContactConstraint(aBodyId, arContactPoint.m_otherBodyId, &manifold,
            nullptr, nullptr, &material, nullptr, nullptr);
    }
}
}   // namespace f4m_141e1eae0

// @f4 0x141e1ec90
// `anonymous namespace'::CloneCritLock   bhkcharacterrigidbody.cpp:29
namespace f4m_141e1eca0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" unsigned long DAT_146577378;
extern "C" volatile long DAT_14657737c;

extern "C" void CloneCritLock_f()
{
    unsigned long tid = GetCurrentThreadId();
    if (DAT_146577378 == tid) {
        _InterlockedIncrement(&DAT_14657737c);
        return;
    }
    unsigned int spin = 0;
    long one = 1;
    while (_InterlockedCompareExchange(&DAT_14657737c, one, 0) != 0) {
        unsigned long ms;
        if (spin < 0x2710U) {
            ++spin;
            ms = 0;
        } else {
            ms = 1;
        }
        Sleep(ms);
    }
    DAT_146577378 = tid;
    _mm_mfence();
}
}   // namespace f4m_141e1eca0

// @f4 0x141e1ef90
// BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<bhkCharRigidBodyManager::SetCharRBLinVelCmd const &>   bstarray.inl:1352
namespace f4m_141e1efa0 {
class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};

class hknpCharacterRigidBody;

template <uint32_t ALIGN>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator
    {
    public:
        void* pBuffer;              // 0x00
        uint32_t uiBufferSize;      // 0x08
    };
};

class bhkCharRigidBodyManager
{
public:
    struct SetCharRBLinVelCmd
    {
        hknpCharacterRigidBody* pCharRb;    // 0x00
        hkVector4f LinearVel;               // 0x10
        float TimeStep;                     // 0x20
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    template <class U>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0);
};

// src: PC_PDB_2019 0x141e1efa0
template <class T, class Allocator>
template <class U>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0)
{
    T* ploc = (T*)this->pBuffer + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        new (ploc) T(aP0);
        ++ploc;
    }
}

template void BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const bhkCharRigidBodyManager::SetCharRBLinVelCmd&>(uint32_t, uint32_t, const bhkCharRigidBodyManager::SetCharRBLinVelCmd&);
}   // namespace f4m_141e1efa0

// @f4 0x141e1f0e0
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::subscribe<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpEventHandlerInput const &,hknpEvent const &)>   hksignalslots.hxx:97
namespace f4m_141e1f0f0 {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142c86ac8[]; // hkSlot base-class vftable
extern unsigned char DAT_142e9b1f8[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* hkSignal2_subscribe_2(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(DAT_142e9b1f8);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace f4m_141e1f0f0

// @f4 0x141e1f170
// hkSignal1<hknpWorld *>::subscribe<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *)>   hksignalslots.hxx:97
namespace f4m_141e1f180 {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142c86ac8[]; // hkSlot base-class vftable
extern unsigned char DAT_142e9b238[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* hkSignal1_subscribe(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(DAT_142e9b238);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace f4m_141e1f180

// @f4 0x141e1f200
// hkSignal2<hknpWorld *,hknpStepInput const &>::subscribe<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpStepInput const &)>   hksignalslots.hxx:97
namespace f4m_141e1f210 {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142c86ac8[]; // hkSlot base-class vftable
extern unsigned char DAT_142e9b218[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* hkSignal2_subscribe(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(DAT_142e9b218);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace f4m_141e1f210

// @f4 0x141e1f400
// hknpBSCharacterRigidBody::hknpBSCharacterRigidBody   bhkcharacterrigidbody.h:49
namespace f4m_141e1f410 {
// The rigid body, with the base fields and the initialised block.
struct Self
{
    void* volatile vtable;    // 0x00
    unsigned char pad08[0x28];
    __m128 axis;              // 0x30
    unsigned char pad40[0x40];
    void* field80;            // 0x80
    uint32_t field88;         // 0x88
    volatile uint32_t field8c; // 0x8c
    void* field90;            // 0x90
    uint32_t field98;         // 0x98
    volatile uint32_t field9c; // 0x9c
    void* volatile fielda0;   // 0xa0
    uint8_t fielda8;          // 0xa8
    unsigned char padA9[7];
    void* fieldb0;            // 0xb0
};

extern "C" void hknpCharacterRigidBody_ctor(void* self);
extern "C" void* DAT_142e9b168;
extern "C" __m128 DAT_142c66a90;

// Constructs the character rigid body.
extern "C" Self* hknpBSCharacterRigidBody_ctor(Self* self)
{
    hknpCharacterRigidBody_ctor(self);
    __m128 axis = DAT_142c66a90;
    self->vtable = &DAT_142e9b168;
    self->field8c = 0x80000000;
    self->field80 = 0;
    self->field88 = 0;
    self->field90 = 0;
    self->field98 = 0;
    self->field9c = 0x80000000;
    self->fielda0 = 0;
    __m128& dst = self->axis;
    dst = axis;
    self->fielda8 = 0;
    self->fieldb0 = 0;
    return self;
}
}   // namespace f4m_141e1f410

// @f4 0x141e1f4f0
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpEventHandlerInput const &,hknpEvent const &)>::operator new   hksignalslots.hxx:51
namespace f4m_141e1f500 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141e1f500

// @f4 0x141e1f520
// hkSignal1<hknpWorld *>::MemberSlot<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *)>::operator new   hksignalslots.hxx:51
namespace f4m_141e1f530 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal1_MemberSlot_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141e1f530

// @f4 0x141e1f550
// hkSignal2<hknpWorld *,hknpStepInput const &>::MemberSlot<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpStepInput const &)>::operator new   hksignalslots.hxx:51
namespace f4m_141e1f560 {
class ThreadAllocator
{
public:
    virtual ~ThreadAllocator();
    virtual void* Allocate(int32_t bytes);
};

struct ThreadMemoryRouter
{
    unsigned char scratchState[0x58];
    ThreadAllocator* heap;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

void* hkSignal2_MemberSlot_op_new_2()
{
    ThreadMemoryRouter* router = static_cast<ThreadMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return router->heap->Allocate(32);
}
}   // namespace f4m_141e1f560

// @f4 0x141e1f580
// hknpBSCharacterRigidBody::operator new   bhkcharacterrigidbody.h:44
namespace f4m_141e1f590 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBSCharacterRigidBody_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141e1f590

// @f4 0x141e1f5b0
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpEventHandlerInput const &,hknpEvent const &)>::operator del   hksignalslots.hxx:51
namespace f4m_141e1f5c0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141e1f5c0

// @f4 0x141e1f5f0
// hkSignal1<hknpWorld *>::MemberSlot<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *)>::operator delete   hksignalslots.hxx:51
namespace f4m_141e1f600 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_MemberSlot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141e1f600

// @f4 0x141e1f630
// hkSignal2<hknpWorld *,hknpStepInput const &>::MemberSlot<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpStepInput const &)>::operator delete   hksignalslots.hxx:51
namespace f4m_141e1f640 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_op_delete_2(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141e1f640

// @f4 0x141e1f670
// hknpBSCharacterRigidBody::operator delete   bhkcharacterrigidbody.h:44
namespace f4m_141e1f680 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpBSCharacterRigidBody_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e1f680

// @f4 0x141e1f780
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpEventHandlerInput const &,hknpEvent const &)>::`scalar dele
namespace f4m_141e1f790 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpBSCharacterRigidBody; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpBSCharacterRigidBody(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e1f790

// @f4 0x141e1f7c0
// hkSignal1<hknpWorld *>::MemberSlot<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *)>::`scalar deleting destructor'
namespace f4m_141e1f7d0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal1_MemberSlot_scalar_deleting_destructor(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141e1f7d0

// @f4 0x141e1f800
// hkSignal2<hknpWorld *,hknpStepInput const &>::MemberSlot<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpStepInput const &)>::`scalar deleting destructor'
namespace f4m_141e1f810 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal2_MemberSlot_scalar_deleting_destructor(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141e1f810

// @f4 0x141e1f840
// hknpBSCharacterRigidBody::`scalar deleting destructor'
namespace f4m_141e1f850 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpBSCharacterRigidBody_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141e1f850(hkObj* self, uint32_t flags) {
    hknpBSCharacterRigidBody_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e1f850

// @f4 0x141e1f8a0
// BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:584
namespace f4m_141e1f8b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object2
{
    __m128 m0;
    __m128 m10;
    void* m20;
    int m28;
    int m2c;
    int m30;
};

struct Object3
{
    __m128 m0;
    __m128 m10;
    void* m20;
    int m28;
    int m2c;
    int m30;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c6b140[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_Add(Object* apArg1, Object2* apArg2)
{
    StackObj20 tmp;
    int value = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c6b140;
    unsigned int result = BSTArrayBase_AddUninitialized(&apArg1->m10, &tmp, value, 0x40);
    if (result != -1)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + ((uint64_t)result << 6));
        if (sub != 0)
        {
            sub->m0 = apArg2->m0;
            sub->m10 = apArg2->m10;
            sub->m20 = apArg2->m20;
            sub->m28 = apArg2->m28;
            sub->m2c = apArg2->m2c;
            sub->m30 = apArg2->m30;
        }
    }
    return result;
}
}   // namespace f4m_141e1f8b0

// @f4 0x141e1f930
// BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:584
namespace f4m_141e1f940 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint32_t mpad; // +0xc
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    __m128 m10; // +0x10
    int m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    __m128 m10; // +0x10
    int m20; // +0x20
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c6b140[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_Add_2(Object* apArg1, Object2* apArg2)
{
    StackObj20 tmp;
    int value = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c6b140;
    unsigned int result = BSTArrayBase_AddUninitialized(&apArg1->m10, &tmp, value, 0x30);
    if (result != -1)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + ((uint64_t)result * 0x30));
        if (sub != 0)
        {
            sub->m0 = apArg2->m0;
            sub->m10 = apArg2->m10;
            sub->m20 = apArg2->m20;
        }
    }
    return result;
}
}   // namespace f4m_141e1f940

// @f4 0x141e1f9a0
// BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141e1f9b0 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize40_141e1f9b0(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x40);
}
}   // namespace f4m_141e1f9b0

// @f4 0x141e1f9e0
// BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141e1f9f0 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize30_141e1f9f0(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x30);
}
}   // namespace f4m_141e1f9f0

// @f4 0x141e1fa20
// hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::_setSize   hkarray.inl:310
namespace f4m_141e1fa30 {
// src: Havok (hkArrayBase<T>::_setSize for a 64-byte element with a constructor): reserves max(n, twice the
// capacity) through hkArrayUtil::_reserve when needed, constructs the new elements and sets the size to n. The
// element's constructor marks its two indices at +0x28 as unset (-1).

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element141e1fa30
{
    Element141e1fa30() : firstIndex(-1), secondIndex(-1) {}

    char unk00[0x28];
    int32_t firstIndex;    // 28
    int32_t secondIndex;   // 2c
    char unk30[0x40 - 0x30];
};

// src: Havok (hkArrayUtil::construct)
template <class T>
inline void Construct141e1fa30(T* p, int n)
{
    for (int i = 0; i < n; ++i)
        ::new ((void*)(p + i)) T();
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141e1fa30
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void hkArrayBase141e1fa30<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    Construct141e1fa30(m_data + m_size, n - m_size);
    m_size = n;
}

template class hkArrayBase141e1fa30<Element141e1fa30>;
}   // namespace f4m_141e1fa30

// @f4 0x141e1fb40
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpEventHandlerInput const &,hknpEvent const &)>::call   hksignalslots.hxx:58
namespace f4m_141e1fb50 {
struct Object_141e1fb50
{
    void hkSignal2_MemberSlot_call();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141e1fb50::hkSignal2_MemberSlot_call()
{
    callback(context);
}
}   // namespace f4m_141e1fb50

// @f4 0x141e1fb50
// hkSignal1<hknpWorld *>::MemberSlot<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *)>::call   hksignalslots.hxx:58
namespace f4m_141e1fb60 {
struct Object_141e1fb60
{
    void hkSignal1_MemberSlot_call();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141e1fb60::hkSignal1_MemberSlot_call()
{
    callback(context);
}
}   // namespace f4m_141e1fb60

// @f4 0x141e1fb60
// hkSignal2<hknpWorld *,hknpStepInput const &>::MemberSlot<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpStepInput const &)>::call   hksignalslots.hxx:58
namespace f4m_141e1fb70 {
struct Object_141e1fb70
{
    void hkSignal2_MemberSlot_call_2();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141e1fb70::hkSignal2_MemberSlot_call_2()
{
    callback(context);
}
}   // namespace f4m_141e1fb70

// @f4 0x141e1fb70
// hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy   hkarray.inl:99
namespace f4m_141e1fb80 {
typedef uint8_t hkUint8;
typedef int8_t hkInt8;
typedef uint32_t hkUint32;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

class hkBool
{
public:
    char m_bool;
};

template<typename T>
class hkArrayBase
{
public:
    // Element-wise assignment of n objects.
    // src: PC_PDB_2019 0x141e1fb80
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpBodyIdDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant>
{
};

class hkContactPoint
{
public:
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

template<typename T>
struct hkDebugOnlyMember
{
    T m_value;
};

class hknpCharacterRigidBody
{
public:
    enum ContactType
    {
    };

    struct ContactPointInfo
    {
        hkContactPoint m_contactPoint;
        hknpBodyId m_otherBodyId;
        float m_stickyFactor;
        hkUint32 m_characterShapeKey;
        hkUint32 m_otherBodyShapeKey;
        hkEnum<ContactType, hkUint8> m_contactType;
        hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
    };
};

template void hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy(hknpCharacterRigidBody::ContactPointInfo* dst, const hknpCharacterRigidBody::ContactPointInfo* src, int n);
}   // namespace f4m_141e1fb80

// @f4 0x141e1feb0
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpEventHandlerInput const &,hknpEvent const &)>::matchMethod   hksignalslots.hxx:61
namespace f4m_141e1fec0 {
int hkSignal2_MemberSlot_matchMethod(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141e1fec0

// @f4 0x141e1fed0
// hkSignal1<hknpWorld *>::MemberSlot<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *)>::matchMethod   hksignalslots.hxx:61
namespace f4m_141e1fee0 {
int hkSignal1_MemberSlot_matchMethod(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141e1fee0

// @f4 0x141e1fef0
// hkSignal2<hknpWorld *,hknpStepInput const &>::MemberSlot<hknpBSCharacterRigidBody,void (__cdecl hknpCharacterRigidBody::*)(hknpWorld *,hknpStepInput const &)>::matchMethod   hksignalslots.hxx:61
namespace f4m_141e1ff00 {
int hkSignal2_MemberSlot_matchMethod_2(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141e1ff00

// @f4 0x141e1ff10
// hkArray<hknpCharacterRigidBody::ContactPointInfo,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141e1ff20 {
class hkMemoryAllocator;

// Havok's success-or-failure value, returned through memory.  src: Havok SDK naming
struct hkResult {
    hkResult();

    int m_enum;
};

// Grows an array's storage to hold at least the given number of elements of the given size.
hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int numElements, int elementSize);

// The allocator the array takes its storage from.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// A 64-byte element whose two indices start out as "none".
struct Element {
    Element() : m_firstIndex(-1), m_secondIndex(-1) {}

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int m_firstIndex;
    int m_secondIndex;
    uint64_t unk30;
    uint64_t unk38;
};

// Havok's array storage: the elements, their count, and the capacity with its flags.  src: Havok SDK naming
struct ElementArray {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }

    // Constructs a run of elements in place.
    static void Construct(Element* elements, int count)
    {
        for (int i = 0; i < count; ++i) {
            new (&elements[i]) Element;
        }
    }

    void hkArray_setSize(int newSize);

    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Sets the number of elements, growing the storage when needed (to at least double the capacity) and constructing
// every new element.
void ElementArray::hkArray_setSize(int newSize)
{
    int capacity = getCapacity();
    if (capacity < newSize) {
        int doubled = 2 * capacity;
        int newCapacity = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(Element));
    }

    Construct(m_data + m_size, newSize - m_size);
    m_size = newSize;
}
}   // namespace f4m_141e1ff20

// @f4 0x142b14d40
// `dynamic initializer for 'bhkCharacterRigidBody::ms_RTTI''   bhkcharacterrigidbody.cpp:22
namespace f4m_142b14d50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkCharacterRigidBody_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkCharacterRigidBody type by name.  src: STRING "bhkCharacterRigidBody"
void init_ms_RTTI()
{
    NiRTTI_ctor(&bhkCharacterRigidBody_ms_RTTI, "bhkCharacterRigidBody", &NiObject_ms_RTTI);
}
}   // namespace f4m_142b14d50

// @f4 0x142b14d60
// `anonymous namespace'::`dynamic initializer for 'CloneCrit''   bhkcharacterrigidbody.cpp:26
namespace f4m_142b14d70 {
extern int DAT_14657737c;

void init_CloneCrit()
{
    DAT_14657737c = 0;
}
}   // namespace f4m_142b14d70

// @f4 0x142b14d70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142b14d80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142b14d80

// @f4 0x142b14d90
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142b14da0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146577384;
extern float DAT_146577388;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146577384 = fBS2HkScaleSC_f;
	DAT_146577388 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142b14da0
