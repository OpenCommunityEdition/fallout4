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
