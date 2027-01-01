#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <atomic>
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "hkMultiMap.h"
#include "BSTArray.h"
#include <type_traits>
#include "MemoryManager.h"
#include <Windows.h>
#include <windows.h>
#include "BSNonReentrantSpinLock.h"
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141d6c640
// hclBSWorld::RemoveClothInstances   bhkworld.cpp:3419
namespace f4m_141d6c650 {
struct PhysicsObject;

void BSReadWriteLock_LockForWrite(BSSpinLock* lock);
void BSReadWriteLock_UnlockWrite(BSSpinLock* lock);
void hclWorld_removeClothInstance(void* registry, PhysicsObject* object);

struct ObjectList
{
    PhysicsObject** objects;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    PhysicsObject* const* Begin() const
    {
        return count == 0 ? 0 : objects;
    }

    PhysicsObject* const* End() const
    {
        return count == 0 ? 0 : objects + count;
    }
};

struct RegisteredObjects
{
    PhysicsObject** objects;
    int32_t count;
    uint32_t capacityAndFlags;
};

struct ObjectRegistry
{
    const void* vtable;
    uint32_t referenceCount;
    uint32_t unk0C;
    RegisteredObjects registered;
    unsigned char pad20[0x80];
    BSSpinLock lock;
};

struct LockContext
{
    BSSpinLock* lock;
};

struct CursorContext
{
    PhysicsObject* const* current;
};

void hclBSWorld_RemoveClothInstances(ObjectRegistry* registry, const ObjectList& objects)
{
    LockContext lockContext;
    CursorContext cursor;

    lockContext.lock = &registry->lock;
    BSReadWriteLock_LockForWrite(lockContext.lock);

    cursor.current = objects.Begin();
    PhysicsObject* const* end = objects.End();
    for (; cursor.current != end; ++cursor.current)
    {
        PhysicsObject* object = *cursor.current;
        int32_t index = -1;
        for (int32_t scan = 0; scan < registry->registered.count; ++scan)
        {
            if (registry->registered.objects[scan] == object)
            {
                index = scan;
                break;
            }
        }
        if (index != -1)
        {
            hclWorld_removeClothInstance(registry, object);
        }
    }

    if (lockContext.lock)
    {
        BSReadWriteLock_UnlockWrite(lockContext.lock);
    }
}
}   // namespace f4m_141d6c650

// @f4 0x141d6c700
// hclBSWorld::GetReadLock   bhkworld.cpp:3433
namespace f4m_141d6c710 {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

extern "C" void hclBSWorld_GetReadLock(void* self, void** other)
{
    void* p = reinterpret_cast<uint8_t*>(self) + 0xA0;
    if (p != *other) {
        BSReadWriteLock_LockForRead(p);
        void* old = *other;
        if (old != nullptr) {
            BSReadWriteLock_UnlockRead(old);
        }
        *other = p;
    }
}
}   // namespace f4m_141d6c710

// @f4 0x141d6c750
// hknpBSWorld::DeferPhysicsCommands   bhkworld.cpp:3080
namespace f4m_141d6c760 {
// Two per-thread flags that are switched together.
extern __declspec(thread) bool hknpBSWorld_ShouldDeferCmds;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Sets both of the calling thread's flags to the given value.
void hknpBSWorld_DeferPhysicsCommands(bool value)
{
    hknpBSWorld_ShouldDeferCmds = value;
    bhkAutoWorldMark_UseEmptyMarks = value;
}
}   // namespace f4m_141d6c760

// @f4 0x141d6c780
// hknpBSWorld::RegisterDeferredCommandThread   bhkworld.cpp:3067
namespace f4m_141d6c790 {
// The per-thread busy flag.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;
// The per-thread registry index.  src: reasoned name
extern "C" __declspec(thread) int32_t DeferredPhysicsWorld_ThreadIdx;

// The global registry count.  src: reasoned name
extern "C" int32_t DAT_146542ce0;
// The registry's spin lock.  src: reasoned name
extern "C" BSSpinLock DeferredPhysicsWorld_ThreadRegisterationLock;
// The registry object.  src: reasoned name
extern "C" char DeferredPhysicsWorld_CommandA;

// Recursive spin lock acquire.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unused);
// Resizes the registry.  src: reasoned name
extern "C" void BSTArray_SetSize(void* container, uint32_t count);

// The saved thread flag.  src: reasoned name
struct TlsState
{
    uint32_t m_saved;   // +0x00
};

// Releases one level of the recursive lock.  src: reasoned name
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Registers the current thread's index in the global registry.  src: reasoned name
void hknpBSWorld_RegisterDeferredCommandThread()
{
    TlsState state;
    state.m_saved = etMemContextS;
    etMemContextS = 0x33;

    BSSpinLock* lock = &DeferredPhysicsWorld_ThreadRegisterationLock;
    BSSpinLock_Lock(lock, 0);

    int32_t index = DAT_146542ce0;
    DeferredPhysicsWorld_ThreadIdx = index;
    BSTArray_SetSize(&DeferredPhysicsWorld_CommandA, index + 1);

    if (lock != NULL)
        Unlock(lock);

    etMemContextS = state.m_saved;
}
}   // namespace f4m_141d6c790

// @f4 0x141d6cec0
// hknpBSWorld::setBodyTransform   bhkworld.cpp:3166
namespace f4m_141d6ced0 {
extern __declspec(thread) char hknpBSWorld_ShouldDeferCmds;

struct hknpBodyId
{
    int m_value;
};

class hknpActivationBehavior
{
public:
    enum Enum
    {
        ACTIVATE = 0,
        DEACTIVATE = 1
    };
};

struct hkVector4f
{
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

struct hkRotationf
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class __declspec(align(16)) hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpApiCommand
{
public:
    unsigned short m_size;
    unsigned short m_type;
    unsigned short m_flags;
    unsigned short m_reserved;
    hknpBodyId m_bodyId;
    hknpActivationBehavior::Enum m_activationBehavior;
    hkTransformf m_transform;
};

class hknpWorld
{
public:
    void setBodyTransform(hknpBodyId bodyId, hkTransformf const& transform, hknpActivationBehavior::Enum activationBehavior);
};

class hknpBSWorld;

namespace DeferredPhysicsWorld
{
    void AddCommand(hknpApiCommand const& command, hknpBSWorld* world);
}

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyTransform(hknpBodyId bodyId, hkTransformf const& transform, hknpActivationBehavior::Enum activationBehavior);
};

// src: PC_PDB_2019 0x141d6ced0
void hknpBSWorld::setBodyTransform(hknpBodyId bodyId, hkTransformf const& transform, hknpActivationBehavior::Enum activationBehavior)
{
    if (!hknpBSWorld_ShouldDeferCmds)
    {
        hknpWorld::setBodyTransform(bodyId, transform, activationBehavior);
        return;
    }

    hknpApiCommand command;
    command.m_type = 0x0100;
    command.m_flags = 0x0006;
    command.m_size = 0x50;
    command.m_bodyId = bodyId;
    command.m_activationBehavior = activationBehavior;
    command.m_transform = transform;
    DeferredPhysicsWorld::AddCommand(command, this);
}
}   // namespace f4m_141d6ced0

// @f4 0x141d6cf50
// hknpBSWorld::setBodyPosition   bhkworld.cpp:3174
namespace f4m_141d6cf60 {
// src: PC_PDB_2019 0x141d6cf60
// hknpBSWorld::setBodyPosition (BSHavok/bhkWorld.cpp): while the thread defers physics changes the move is queued
// as a set-body-position command, otherwise it goes straight to the world.

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

// src: PC_PDB_2019 (hkVector4f)
class hkVector4f
{
public:
    __m128 m_quad;
};

// src: PC_PDB_2019 (hknpActivationBehavior)
struct hknpActivationBehavior
{
    enum Enum
    {
        KEEP_DEACTIVATED,
        ACTIVATE,
        ACTIVATE_NEIGHBORS
    };
};

// src: PC_PDB_2019 (hknpWorld, reduced)
class hknpWorld
{
public:
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior);
};

// src: PC_PDB_2019 (hknpBSWorld, reduced)
class hknpBSWorld : public hknpWorld
{
public:
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior);
};

// src: Havok (hkCommand header: padded size, filter bits, primary and secondary type)
class hkCommand
{
public:
    hkCommand(uint8_t primaryType, uint16_t secondaryType, uint16_t sizeInBytes)
    {
        m_filterBits = 0;
        m_primaryType = primaryType;
        m_secondaryType = secondaryType;
        m_sizePaddedTo16 = sizeInBytes;
    }

    uint16_t m_sizePaddedTo16;
    uint8_t m_filterBits;
    uint8_t m_primaryType;
    uint16_t m_secondaryType;
};

// src: Havok (hknpApiCommand: primary type 1)
class hknpApiCommand : public hkCommand
{
public:
    hknpApiCommand(uint16_t secondaryType, uint16_t sizeInBytes) : hkCommand(1, secondaryType, sizeInBytes) {}
};

// src: PC_PDB_2019 (hknpSetBodyPositionCommand)
struct hknpSetBodyPositionCommand : public hknpApiCommand
{
    hknpSetBodyPositionCommand(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior)
        : hknpApiCommand(7, sizeof(hknpSetBodyPositionCommand))
    {
        m_bodyId = bodyId;
        m_activation = activationBehavior;
        m_position.m_quad = position.m_quad;
    }

    hknpBodyId m_bodyId;
    hknpActivationBehavior::Enum m_activation;
    hkVector4f m_position;
};

namespace DeferredPhysicsWorld
{
    void AddCommand(const hknpApiCommand& command, hknpBSWorld* world);
}

// the thread queues physics changes instead of applying them
extern __declspec(thread) bool hknpBSWorld_ShouldDeferCmds;

void hknpBSWorld::setBodyPosition(hknpBodyId bodyId, const hkVector4f& position,
                                  hknpActivationBehavior::Enum activationBehavior)
{
    if (!hknpBSWorld_ShouldDeferCmds)
        hknpWorld::setBodyPosition(bodyId, position, activationBehavior);
    else
        DeferredPhysicsWorld::AddCommand(hknpSetBodyPositionCommand(bodyId, position, activationBehavior), this);
}
}   // namespace f4m_141d6cf60

// @f4 0x141d6cfc0
// hknpBSWorld::setBodyVelocity   bhkworld.cpp:3182
namespace f4m_141d6cfd0 {
struct hknpBodyId
{
    unsigned int m_value;
};

class hknpWorld
{
public:
    void setBodyVelocity(hknpBodyId bodyId, hkVector4f const& linearVelocity, hkVector4f const& angularVelocity);
};

class hknpBSWorld;

class hknpApiCommand
{
public:
    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    unsigned char m_primaryType;
    unsigned short m_secondaryType;
    hknpBodyId m_bodyId;
    __m128 m_linearVelocity;
    __m128 m_angularVelocity;
};

namespace DeferredPhysicsWorld
{
    void AddCommand(hknpApiCommand const& command, hknpBSWorld* world);
}

extern "C" __declspec(thread) unsigned char hknpBSWorld_ShouldDeferCmds;
extern "C" hkVector4f DAT_143828470;
extern "C" hkSimdFloat32 DAT_143828680;

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyVelocity(hknpBodyId bodyId, hkVector4f const& linearVelocity, hkVector4f const& angularVelocity);

protected:
    void deferActivationForPendingBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 0x141d6cfd0
void hknpBSWorld::setBodyVelocity(hknpBodyId bodyId, hkVector4f const& linearVelocity, hkVector4f const& angularVelocity)
{
    if (hknpBSWorld_ShouldDeferCmds == 0)
    {
        hknpWorld::setBodyVelocity(bodyId, linearVelocity, angularVelocity);
    }
    else
    {
        hknpApiCommand command;
        command.m_sizePaddedTo16 = 48;
        command.m_filterBits = 0;
        command.m_primaryType = 1;
        command.m_secondaryType = 9;
        command.m_bodyId = bodyId;
        command.m_linearVelocity = linearVelocity.m_quad;
        command.m_angularVelocity = angularVelocity.m_quad;
        DeferredPhysicsWorld::AddCommand(command, this);
    }

    if (!linearVelocity.allEqual<3>(DAT_143828470, DAT_143828680) ||
        !angularVelocity.allEqual<3>(DAT_143828470, DAT_143828680))
    {
        deferActivationForPendingBody(bodyId);
    }
}
}   // namespace f4m_141d6cfd0

// @f4 0x141d6d0b0
// hknpBSWorld::setBodyLinearVelocity   bhkworld.cpp:3202
namespace f4m_141d6d0c0 {
// Sets a physics body's linear velocity through the Havok world, then, unless the new velocity is zero within
// epsilon, defers the body's activation until it is no longer pending.
// Written after the Havok 2014.1.0 SDK headers (src: Havok 2014.1.0 SDK, hkVector4f.h/.inl, hkSseVector4.inl,
// hkSseVector4Comparison.inl, hkSseMathFuncs.inl, hkMathHeaderConstantDefinitions.h), SSE2 code paths; the constant
// table keeps its placeholder (g_vectorfConstants, src: PDB 1.10.155). From the PDB (src: PDB 1.10.155):
// hknpBSWorld with setBodyLinearVelocity and deferActivationForPendingBody (in a comment), hknpWorld's
// setBodyLinearVelocity (in a comment), hknpBodyId. The world types are private stand-ins.

typedef uint32_t hkUint32;           // src: Havok 2014.1.0 SDK, hkBaseTypes.h
typedef hkUint32 hkBool32;           // src: Havok 2014.1.0 SDK, hkBaseTypes.h
typedef __m128 hkQuadFloat32;        // src: Havok 2014.1.0 SDK (SSE)

// src: Havok 2014.1.0 SDK, hkMathHeaderConstantDefinitions.h (the entries used here, at their positions)
enum hkVectorConstant
{
    HK_QUADREAL_BEGIN,
    HK_QUADREAL_MINUS1,
    HK_QUADREAL_0,
    HK_QUADREAL_EPS = 35
};

extern const hkQuadFloat32 g_vectorfConstants_f[];   // g_vectorfConstants (src: PDB 1.10.155)

// src: Havok 2014.1.0 SDK
struct hkVector4ComparisonMask
{
    enum Mask
    {
        MASK_XYZ = 7
    };
};

// src: Havok 2014.1.0 SDK, hkSseVector4Comparison.inl
class hkVector4fComparison
{
public:
    template <int M>
    hkBool32 allAreSet() const { return (_mm_movemask_ps(m_mask) & M) == M; }

    __m128 m_mask;
};

// src: Havok 2014.1.0 SDK, hkSimdFloat32.h
class hkSimdFloat32
{
public:
    template <int vectorConstant>
    static const hkSimdFloat32 getConstant() { return *(const hkSimdFloat32*)(g_vectorfConstants_f + vectorConstant); }

    hkQuadFloat32 m_real;
};

// src: Havok 2014.1.0 SDK, hkVector4f.h/.inl, hkSseVector4.inl, hkSseMathFuncs.inl
class hkVector4f
{
public:
    template <int vectorConstant>
    static const hkVector4f& getConstant() { return *(const hkVector4f*)(g_vectorfConstants_f + vectorConstant); }

    static const hkVector4f& getZero() { return getConstant<HK_QUADREAL_0>(); }

    void setSub(const hkVector4f& v0, const hkVector4f& v1) { m_quad = _mm_sub_ps(v0.m_quad, v1.m_quad); }

    void setAbs(const hkVector4f& v)
    {
        m_quad = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v.m_quad), 1), 1));
    }

    void setAll(const hkSimdFloat32& a) { m_quad = a.m_real; }

    const hkVector4fComparison lessEqual(const hkVector4f& a) const
    {
        hkVector4fComparison c;
        c.m_mask = _mm_cmple_ps(m_quad, a.m_quad);
        return c;
    }

    template <int N>
    hkBool32 allEqual(const hkVector4f& v, const hkSimdFloat32& epsilon) const;

    hkQuadFloat32 m_quad;
};

template <>
inline hkBool32 hkVector4f::allEqual<3>(const hkVector4f& v, const hkSimdFloat32& epsilon) const
{
    // non-euclidean, manhattan based
    hkVector4f t;
    t.setSub(*this, v);
    t.setAbs(t);
    hkVector4f epsilon_v;
    epsilon_v.setAll(epsilon);
    return t.lessEqual(epsilon_v).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

// src: PDB 1.10.155
struct hknpBodyId
{
    uint32_t m_value;
};

// src: PDB 1.10.155
class hknpWorld
{
public:
    void hknpWorld_setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);   // hknpWorld::setBodyLinearVelocity
};

// src: PDB 1.10.155
class hknpBSWorld : public hknpWorld
{
public:
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);
    void hknpBSWorld_deferActivationForPendingBody(hknpBodyId bodyId);   // deferActivationForPendingBody
};

void hknpBSWorld::setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity)
{
    hknpWorld::hknpWorld_setBodyLinearVelocity(bodyId, linearVelocity);
    if (!linearVelocity.allEqual<3>(hkVector4f::getZero(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        hknpBSWorld_deferActivationForPendingBody(bodyId);
}
}   // namespace f4m_141d6d0c0

// @f4 0x141d6d110
// hknpBSWorld::setBodyAngularVelocity   bhkworld.cpp:3218
namespace f4m_141d6d120 {
struct TransformController;
struct BodyId { int32_t index; };
extern const __m128 DAT_143828470;
extern const __m128 DAT_143828680;

void hknpWorld_setBodyAngularVelocity(TransformController* controller, BodyId body, const __m128& scale);
void hknpBSWorld_deferActivationForPendingBody(TransformController* controller, BodyId body);

struct TransformController
{
    void hknpBSWorld_setBodyAngularVelocity(BodyId body, const __m128& scale);
};

void TransformController::hknpBSWorld_setBodyAngularVelocity(BodyId body, const __m128& scale)
{
    hknpWorld_setBodyAngularVelocity(this, body, scale);
    const __m128 difference = _mm_sub_ps(scale, DAT_143828470);
    const __m128i bits = _mm_castps_si128(difference);
    const __m128 absolute = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(bits, 1), 1));
    const int matchingAxes = _mm_movemask_ps(_mm_cmple_ps(absolute, DAT_143828680)) & 7;
    if (matchingAxes != 7)
        hknpBSWorld_deferActivationForPendingBody(this, body);
}
}   // namespace f4m_141d6d120

// @f4 0x141d6d170
// hknpBSWorld::applyBodyLinearImpulse   bhkworld.cpp:3234
namespace f4m_141d6d180 {
// A 4-byte value passed by value.
struct Value141d6d180 {
    int value;
};
void hknpWorld_applyBodyLinearImpulse(void* object);
void hknpBSWorld_deferActivationForPendingBody(void* object, Value141d6d180 value);

void hknpBSWorld_applyBodyLinearImpulse(void* object, Value141d6d180 value)
{
    hknpWorld_applyBodyLinearImpulse(object);
    hknpBSWorld_deferActivationForPendingBody(object, value);
}
}   // namespace f4m_141d6d180

// @f4 0x141d6d1a0
// hknpBSWorld::applyBodyAngularImpulse   bhkworld.cpp:3241
namespace f4m_141d6d1b0 {
// A 4-byte value passed by value.
struct Value141d6d1b0 {
    int value;
};
void hknpWorld_applyBodyAngularImpulse(void* object);
void hknpBSWorld_deferActivationForPendingBody(void* object, Value141d6d1b0 value);

void hknpBSWorld_applyBodyAngularImpulse(void* object, Value141d6d1b0 value)
{
    hknpWorld_applyBodyAngularImpulse(object);
    hknpBSWorld_deferActivationForPendingBody(object, value);
}
}   // namespace f4m_141d6d1b0

// @f4 0x141d6d1d0
// hknpBSWorld::applyBodyImpulseAt   bhkworld.cpp:3248
namespace f4m_141d6d1e0 {
// A 4-byte value passed by value.
struct Value141d6d1e0 {
    int value;
};
void hknpWorld_applyBodyImpulseAt(void* object);
void hknpBSWorld_deferActivationForPendingBody(void* object, Value141d6d1e0 value);

void hknpBSWorld_applyBodyImpulseAt(void* object, Value141d6d1e0 value)
{
    hknpWorld_applyBodyImpulseAt(object);
    hknpBSWorld_deferActivationForPendingBody(object, value);
}
}   // namespace f4m_141d6d1e0

// @f4 0x141d6d200
// hknpBSWorld::applyHardKeyFrame   bhkworld.cpp:3255
namespace f4m_141d6d210 {
extern __declspec(thread) char hknpBSWorld_ShouldDeferCmds;
extern const __m128 DAT_143828470;
extern const __m128 DAT_143828680;

struct hknpBodyId
{
public:
    int m_value;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hknpWorld
{
public:
    void computeHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation, float deltaTime, hkVector4f& angularVelocity, hkVector4f& linearVelocity) const;
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity);
};

class hknpApiCommand
{
public:
    unsigned short m_size;
    unsigned short m_type;
    unsigned short m_flags;
    unsigned short m_reserved;
    hknpBodyId m_bodyId;
    hkVector4f m_angularVelocity;
    hkVector4f m_linearVelocity;
};

class hknpBSWorld;

namespace DeferredPhysicsWorld
{
    void AddCommand(const hknpApiCommand& command, hknpBSWorld* world);
}

class hknpBSWorld : public hknpWorld
{
public:
    void applyHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation, float deltaTime);

protected:
    void deferActivationForPendingBody(hknpBodyId bodyId);
};

static __forceinline bool isNearlyZero(const hkVector4f& v)
{
    __m128 diff = _mm_sub_ps(v.m_quad, DAT_143828470);
    diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
    __m128 cmp = _mm_cmple_ps(diff, DAT_143828680);
    return (_mm_movemask_ps(cmp) & 7) == 7;
}

// src: PC_PDB_2019 0x141d6d210
void hknpBSWorld::applyHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation, float deltaTime)
{
    hkVector4f angularVelocity;
    hkVector4f linearVelocity;
    computeHardKeyFrame(bodyId, targetPosition, targetOrientation, deltaTime, angularVelocity, linearVelocity);

    if (!hknpBSWorld_ShouldDeferCmds)
    {
        setBodyVelocity(bodyId, angularVelocity, linearVelocity);
    }
    else
    {
        hknpApiCommand command;
        __m128 av = angularVelocity.m_quad;
        __m128 lv = linearVelocity.m_quad;
        command.m_type = 0x0100;
        command.m_flags = 0x0009;
        command.m_size = 0x30;
        command.m_bodyId = bodyId;
        _mm_store_ps((float*)&command.m_angularVelocity, av);
        _mm_store_ps((float*)&command.m_linearVelocity, lv);
        DeferredPhysicsWorld::AddCommand(command, this);
    }

    if (!isNearlyZero(angularVelocity) || !isNearlyZero(linearVelocity))
    {
        deferActivationForPendingBody(bodyId);
    }
}
}   // namespace f4m_141d6d210

// @f4 0x141d6d450
// hknpBSWorld::setBodyCollisionFilterInfo   bhkworld.cpp:3289
namespace f4m_141d6d460 {
// hknpBSWorld_setBodyCollisionFilterInfo: a sort entry point: passes the range and the (empty) comparison object on to hknpWorld_setBodyCollisionFilterInfo. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_141d6d460 {
};

void hknpWorld_setBodyCollisionFilterInfo(void* a_first, void* a_last, Less_141d6d460 a_pred);

void hknpBSWorld_setBodyCollisionFilterInfo(void* a_first, void* a_last, Less_141d6d460 a_pred)
{
    hknpWorld_setBodyCollisionFilterInfo(a_first, a_last, a_pred);
}
}   // namespace f4m_141d6d460

// @f4 0x141d6d470
// hknpBSWorld::accessMotion   bhkworld.cpp:3294
namespace f4m_141d6d480 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct WriteAccessGuard
{
    WriteAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireWriteAccess(); }
    ~WriteAccessGuard() throw() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};

template <class T, unsigned int INVALID, class D>
struct hkHandle
{
    unsigned int value() const { return m_value; }
    T m_value;
};
struct hknpMotionIdBaseDiscriminant;
struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant> {};

template <class T>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpMotion
{
public:
    char data[0x80];
};

class hknpWorld
{
public:
    char pad00[0xe0];
    hkArray<hknpMotion> m_motions;          // 0xe0
    char pad0f0[0x690 - 0xf0];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690

};

class hknpBSWorld : public hknpWorld
{
public:
    hknpMotion& accessMotion(hknpMotionId motionId);
};

// src: PC_PDB_2019 0x141d6d480
hknpMotion& hknpBSWorld::accessMotion(hknpMotionId motionId)
{
    hknpMotionId id = motionId;
    WriteAccessGuard writeCheck(m_threadSafetyCheck);
    {
        ReadAccessGuard readCheck(m_threadSafetyCheck);
    }
    return m_motions[id.value()];
}
}   // namespace f4m_141d6d480

// @f4 0x141d6d4e0
// hknpBSWorld::createMotion   bhkworld.cpp:3299
namespace f4m_141d6d4f0 {
void hknpWorld_createMotion(void*, void*);

void* hknpBSWorld_createMotion(void* apArg1, void* apArg2)
{
    hknpWorld_createMotion(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141d6d4f0

// @f4 0x141d6d500
// hknpBSWorld::setBodyMotion   bhkworld.cpp:3304
namespace f4m_141d6d510 {
// hknpBSWorld_setBodyMotion: a sort entry point: passes the range and the (empty) comparison object on to hknpWorld_setBodyMotion. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_141d6d510 {
};

void hknpWorld_setBodyMotion(void* a_first, void* a_last, Less_141d6d510 a_pred);

void hknpBSWorld_setBodyMotion(void* a_first, void* a_last, Less_141d6d510 a_pred)
{
    hknpWorld_setBodyMotion(a_first, a_last, a_pred);
}
}   // namespace f4m_141d6d510

// @f4 0x141d6d580
// hknpBSWorld::setBodyKeyframed   bhkworld.cpp:3314
namespace f4m_141d6d590 {
extern __declspec(thread) char hknpBSWorld_ShouldDeferCmds;

struct hknpBodyId
{
    int m_value;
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

    void setBodyMass(hknpBodyId bodyId, float mass);
};

class hknpApiCommand
{
public:
    unsigned short m_size;
    unsigned short m_type;
    unsigned short m_flags;
    unsigned short m_reserved;
    hknpBodyId m_bodyId;
    float m_mass;
};

class hknpBSWorld;

namespace DeferredPhysicsWorld
{
    void AddCommand(const hknpApiCommand& command, hknpBSWorld* world);
}

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyKeyframed(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x141d6d590
void hknpBSWorld::setBodyKeyframed(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior)
{
    if (!hknpBSWorld_ShouldDeferCmds)
    {
        m_threadSafetyCheck.acquireWriteAccess();
        setBodyMass(bodyId, 0.0f);
        m_threadSafetyCheck.releaseWriteAccess();
        return;
    }

    hknpApiCommand command;
    command.m_type = 0x0100;
    command.m_flags = 0x0012;
    command.m_size = 0x10;
    command.m_bodyId = bodyId;
    command.m_mass = 0.0f;
    DeferredPhysicsWorld::AddCommand(command, this);
}
}   // namespace f4m_141d6d590

// @f4 0x141d6d620
// hknpBSWorld::setBodyMass   bhkworld.cpp:3326
namespace f4m_141d6d630 {
// hknpBSWorld_setBodyMass: a sort entry point: passes the range and the (empty) comparison object on to hknpWorld_setBodyMass. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_141d6d630 {
};

void hknpWorld_setBodyMass(void* a_first, void* a_last, Less_141d6d630 a_pred);

void hknpBSWorld_setBodyMass(void* a_first, void* a_last, Less_141d6d630 a_pred)
{
    hknpWorld_setBodyMass(a_first, a_last, a_pred);
}
}   // namespace f4m_141d6d630

// @f4 0x141d6d640
// hknpBSWorld::setScaledConvexShapeScale   bhkworld.cpp:3372
namespace f4m_141d6d650 {
extern __declspec(thread) bool hknpBSWorld_ShouldDeferCmds;
struct hknpBodyId : hkHandle<unsigned int, 2147483647, struct hknpBodyIdBaseDiscriminant> {};
struct hknpShapeType {
    enum Enum : int;
};
template <class T> class hkSignal1 {
public:
    void fire(T);
};
class hknpShapeSignals {
public:
    hkSignal1<unsigned char> uiUnknown00; // meaning unknown
};
class hkRefCountedProperties;
struct hknpCollisionDispatchType {
    enum Enum : int;
};
class hknpShape : public hkReferencedObject {
public:
    virtual void deleteThisReferencedObject() const;
    enum ScaleMode : int;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    enum FlagsEnum : int;
    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};
class hkcdVertex;
template <class T> class hkRelArray {
public:
    unsigned short uiUnknown00; // meaning unknown
    unsigned short uiUnknown02; // meaning unknown
};
class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpDecoratorShape : public hknpShape {
public:
    __declspec(align(16)) const hknpConvexShape* uiUnknown30; // meaning unknown
};
class hknpScaledConvexShapeBase : public hknpDecoratorShape {
public:
    hkVector4f m_scale;
    hkVector4f m_translation;
};
class hknpScaledConvexShape : public hknpScaledConvexShapeBase {};
class hknpShapeUtil {
public:
    static void calcScalingParameters(hknpShapeType::Enum, const hkcdVertex* __restrict, int,
        hknpShape::ScaleMode, hkVector4f* __restrict, float* __restrict, hkVector4f* __restrict);
};
class hknpBSWorld {
public:
    void setScaledConvexShapeScale(hknpBodyId, hknpScaledConvexShape*, hkVector4f const&, hknpShape::ScaleMode);
};
class hknpApiCommand {
public:
    unsigned short uiUnknown00; // meaning unknown
    unsigned char uiUnknown02; // meaning unknown
    unsigned char uiUnknown03; // meaning unknown
    unsigned short uiUnknown04; // meaning unknown
    hknpBodyId uiUnknown08; // meaning unknown
};
namespace DeferredPhysicsWorld {
    void AddCommand(hknpApiCommand const&, hknpBSWorld*);
    struct hknpBSScaleConvexShapeCommand : hknpApiCommand {
        hkVector4f uiUnknown10; // meaning unknown
        hknpScaledConvexShape* uiUnknown20; // meaning unknown
        hknpShape::ScaleMode uiUnknown28; // meaning unknown
    };
}

// src: PC_PDB_2019 0x141d6d650
void hknpBSWorld::setScaledConvexShapeScale(hknpBodyId aBodyId, hknpScaledConvexShape* apScaledConvexShape,
    hkVector4f const& arScale, hknpShape::ScaleMode aMode)
{
    if (!hknpBSWorld_ShouldDeferCmds) {
        const hknpConvexShape* child = apScaledConvexShape->uiUnknown30;
        apScaledConvexShape->m_scale = arScale;
        apScaledConvexShape->m_convexRadius = child->m_convexRadius;
        const hkRelArray<hkcdVertex>& vertices = child->m_vertices;
        int count = vertices.uiUnknown00;
        const hkcdVertex* data = reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(&vertices) + vertices.uiUnknown02);
        hknpShapeUtil::calcScalingParameters(child->getType(), data, count, aMode,
            &apScaledConvexShape->m_scale, &apScaledConvexShape->m_convexRadius, &apScaledConvexShape->m_translation);
        hkVector4f first;
        first.setBroadcast<0>(apScaledConvexShape->m_scale);
        const bool uniformScale = first.equal(apScaledConvexShape->m_scale).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
        apScaledConvexShape->m_scale.setInt24W(uniformScale);
        if (apScaledConvexShape->getMutationSignals())
            apScaledConvexShape->getMutationSignals()->uiUnknown00.fire(3);
    } else {
        DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand command;
        command.uiUnknown00 = sizeof(command);
        command.uiUnknown02 = 0;
        command.uiUnknown03 = 1;
        command.uiUnknown04 = 44;
        command.uiUnknown08 = aBodyId;
        command.uiUnknown10 = arScale;
        if (apScaledConvexShape)
            apScaledConvexShape->addReference();
        command.uiUnknown20 = apScaledConvexShape;
        command.uiUnknown28 = aMode;
        DeferredPhysicsWorld::AddCommand(command, this);
        if (command.uiUnknown20 && command.uiUnknown20->getMemorySizeAndFlags() != 0) {
            long* word = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(command.uiUnknown20) + 8);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | (((oldVal & 0xffff) - 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0)
                command.uiUnknown20->deleteThisReferencedObject();
        }
    }
}
}   // namespace f4m_141d6d650

// @f4 0x141d6d820
// hknpBSWorld::attachBodies   bhkworld.cpp:3331
namespace f4m_141d6d830 {
struct Arg5
{
    uint32_t value;
};

uint32_t hknpWorld_attachBodies(void* a, void* b, void* c, void* d, Arg5 e);

uint32_t hknpBSWorld_attachBodies(void* a, void* b, void* c, void* d, Arg5 e)
{
    return hknpWorld_attachBodies(a, b, c, d, e);
}
}   // namespace f4m_141d6d830

// @f4 0x141d6d840
// hknpBSWorld::detachBodies   bhkworld.cpp:3336
namespace f4m_141d6d850 {
void hknpWorld_detachBodies();

void hknpBSWorld_detachBodies(void)
{
    hknpWorld_detachBodies();
    return;
}
}   // namespace f4m_141d6d850

// @f4 0x141d6d850
// hknpBSWorld::rebuildBodyCollisionCaches   bhkworld.cpp:3341
namespace f4m_141d6d860 {
// hknpBSWorld_rebuildBodyCollisionCaches: a sort entry point: passes the range and the (empty) comparison object on to hknpWorld_rebuildBodyCollisionCaches. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_141d6d860 {
};

void hknpWorld_rebuildBodyCollisionCaches(void* a_first, void* a_last, Less_141d6d860 a_pred);

void hknpBSWorld_rebuildBodyCollisionCaches(void* a_first, void* a_last, Less_141d6d860 a_pred)
{
    hknpWorld_rebuildBodyCollisionCaches(a_first, a_last, a_pred);
}
}   // namespace f4m_141d6d860

// @f4 0x141d6d870
// hknpBSWorld::getActionManager   bhkworld.cpp:3346
namespace f4m_141d6d880 {
void hknpWorld_getActionManager();

void hknpBSWorld_getActionManager(void)
{
    hknpWorld_getActionManager();
    return;
}
}   // namespace f4m_141d6d880

// @f4 0x141d6d880
// hknpBSWorld::markForWrite   bhkworld.cpp:3381
namespace f4m_141d6d890 {
struct Object;

struct Object
{
    uint8_t pad0[0x6d8];
    unsigned char m6d8; // +0x6d8
};

void BSReadWriteLock_LockForWrite(void*);

void hknpBSWorld_markForWrite(Object* apArg1)
{
    BSReadWriteLock_LockForWrite(&apArg1->m6d8);
}
}   // namespace f4m_141d6d890

// @f4 0x141d6d8a0
// hknpBSWorld::unmarkForWrite   bhkworld.cpp:3386
namespace f4m_141d6d8b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x6d8];
    unsigned char m6d8; // +0x6d8
};

void BSReadWriteLock_UnlockWrite(void*);

void hknpBSWorld_unmarkForWrite(Object* apArg1)
{
    BSReadWriteLock_UnlockWrite(&apArg1->m6d8);
}
}   // namespace f4m_141d6d8b0

// @f4 0x141d6d8c0
// hknpBSWorld::markForRead   bhkworld.cpp:3391
namespace f4m_141d6d8d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x6d8];
    unsigned char m6d8; // +0x6d8
};

void BSReadWriteLock_LockForRead(void*);

void hknpBSWorld_markForRead(Object* apArg1)
{
    BSReadWriteLock_LockForRead(&apArg1->m6d8);
}
}   // namespace f4m_141d6d8d0

// @f4 0x141d6d8e0
// hknpBSWorld::unmarkForRead   bhkworld.cpp:3396
namespace f4m_141d6d8f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x6d8];
    unsigned char m6d8; // +0x6d8
};

void BSReadWriteLock_UnlockRead(void*);

void hknpBSWorld_unmarkForRead(Object* apArg1)
{
    BSReadWriteLock_UnlockRead(&apArg1->m6d8);
}
}   // namespace f4m_141d6d8f0

// @f4 0x141d6d900
// hknpBSWorld::registerForSignals   bhkworld.cpp:2951
namespace f4m_141d6d910 {
class hknpWorld;
class hknpSolverData;
class hknpConstraintCinfo;

struct hknpBodyId
{
    uint32_t value;
};

struct hknpConstraintId
{
    uint32_t value;
};

template <class EventArgument>
struct WorldSignal2
{
    uintptr_t taggedSlots;
};

struct ConstraintAddedSignal
{
    uintptr_t taggedSlots;
};

class hknpBSWorld
{
public:
    void hknpBSWorld_registerForSignals();
    void hknpBSWorld_activatePendingBodiesPostCollide(hknpWorld* world, hknpSolverData* solverData);
    void hknpBSWorld_addBodyManageConstrainedActivation(hknpWorld* world, hknpBodyId body);
    void hknpBSWorld_addConstraintBodyMapEntry(hknpWorld* world, const hknpConstraintCinfo* info, hknpConstraintId constraint);
    void hknpBSWorld_removeConstraintBodyMapEntry(hknpWorld* world, hknpConstraintId constraint);

private:
    enum SignalOffset
    {
        BodyAdded = 0x4d8,
        ConstraintAdded = 0x550,
        ConstraintRemoved = 0x558,
        PostCollide = 0x580
    };

    template <class SignalType>
    SignalType* SignalAt(SignalOffset offset)
    {
        return reinterpret_cast<SignalType*>(reinterpret_cast<char*>(this) + offset);
    }
};

typedef void (hknpBSWorld::*PostCollideHandler)(hknpWorld*, hknpSolverData*);
typedef void (hknpBSWorld::*BodyAddedHandler)(hknpWorld*, hknpBodyId);
typedef void (hknpBSWorld::*ConstraintAddedHandler)(hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId);
typedef void (hknpBSWorld::*ConstraintRemovedHandler)(hknpWorld*, hknpConstraintId);

void hkSignal2_subscribe(WorldSignal2<hknpSolverData*>* signal, hknpBSWorld* receiver, PostCollideHandler handler, const char* name);
void hkSignal2_subscribe_2(WorldSignal2<hknpBodyId>* signal, hknpBSWorld* receiver, BodyAddedHandler handler, const char* name);
void hkSignal3_subscribe(ConstraintAddedSignal* signal, hknpBSWorld* receiver, ConstraintAddedHandler handler, const char* name);
void hkSignal2_subscribe_3(WorldSignal2<hknpConstraintId>* signal, hknpBSWorld* receiver, ConstraintRemovedHandler handler, const char* name);

void hknpBSWorld::hknpBSWorld_registerForSignals()
{
    hkSignal2_subscribe(SignalAt<WorldSignal2<hknpSolverData*> >(PostCollide), this, &hknpBSWorld::hknpBSWorld_activatePendingBodiesPostCollide,
                  "hknpBSWorld::activatePendingBodiesPostCollide");
    hkSignal2_subscribe_2(SignalAt<WorldSignal2<hknpBodyId> >(BodyAdded), this, &hknpBSWorld::hknpBSWorld_addBodyManageConstrainedActivation,
                  "hknpBSWorld::addBodyManageConstrainedActivation");
    hkSignal3_subscribe(SignalAt<ConstraintAddedSignal>(ConstraintAdded), this, &hknpBSWorld::hknpBSWorld_addConstraintBodyMapEntry,
                  "hknpBSWorld::addConstraintBodyMapEntry");
    hkSignal2_subscribe_3(SignalAt<WorldSignal2<hknpConstraintId> >(ConstraintRemoved), this, &hknpBSWorld::hknpBSWorld_removeConstraintBodyMapEntry,
                  "hknpBSWorld::removeConstraintBodyMapEntry");
}
}   // namespace f4m_141d6d910

// @f4 0x141d6d990
// hknpBSWorld::deferActivationForPendingBody   bhkworld.cpp:2836
namespace f4m_141d6d9a0 {
// Private stand-ins for Havok types the shared headers do not define yet.
struct hknpBodyId {
    int value;
};

struct hknpThreadSafetyCheck {
    void acquireReadAccess();   // 0x1414b2500
    void releaseReadAccess();   // 0x1414b2640
};

struct hknpBody {
    char pad0[0x40];
    uint32_t flags;             // 0x40
    char pad1[0x28];
    int motionId;               // 0x6c
    char pad2[0x20];
};

struct BodyIdSet {
    char pad0[0x20];
    void* entries;              // 0x20
};

class hknpBSWorld {
protected:
    void deferActivationForPendingBody(hknpBodyId aBodyId);   // src: PC_PDB_2019 0x141d6d9a0

    int isBodyValid(int index);

    char pad0[0x20];
    hknpBody* bodies;           // 0x20
    char pad1[0x4];
    uint32_t bodyCapacityAndFlags;   // 0x2c
    char pad2[0x660];
    hknpThreadSafetyCheck threadSafetyCheck;   // 0x690
    char pad3[0x57];
    BodyIdSet activateBodyPostCollideSet;      // 0x6e8
    BSSpinLock activateBodyPostCollideLock;    // 0x710
};

struct BSCRC32Dummy;
void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t data, uint32_t seed) throw();   // Q14
bool BSTScatterTableKernel_SetAt(BodyIdSet* set, void* entries, uint32_t hash, const hknpBodyId& key, const hknpBodyId& value, void* functor) throw();   // Q14: nothrow so no unwind frame
void BSTScatterTableBase_Rehash(BodyIdSet* set) throw();   // Q14

__forceinline int hknpBSWorld::isBodyValid(int index)
{
    threadSafetyCheck.acquireReadAccess();
    int valid = (index != 0x7fffffff && (uint32_t)index < (bodyCapacityAndFlags & 0x3fffffff) && (bodies[index].flags & 3)) ? 1 : 0;
    threadSafetyCheck.releaseReadAccess();
    return valid;
}

void hknpBSWorld::deferActivationForPendingBody(hknpBodyId aBodyId)
{
    const int index = aBodyId.value;
    threadSafetyCheck.acquireReadAccess();
    int hasMotion = (isBodyValid(index) && bodies[index].motionId + 1 != 0) ? 1 : 0;
    threadSafetyCheck.releaseReadAccess();
    if (hasMotion)
        return;

    const int64_t bodyIndex = aBodyId.value;
    threadSafetyCheck.acquireReadAccess();
    const hknpBody& body = bodies[bodyIndex];
    threadSafetyCheck.releaseReadAccess();
    const uint8_t bodyFlag = (uint8_t)(body.flags >> 18) & 1;
    if (!bodyFlag)
        return;

    BSAutoLock<BSSpinLock> lock(activateBodyPostCollideLock);
    BodyIdSet* set = &activateBodyPostCollideSet;
    uint32_t crc;
    BSCRC32_GenerateCRC(crc, aBodyId.value, 0);
    uint32_t hash = crc;
    char functor[1];
    while (!BSTScatterTableKernel_SetAt(set, set->entries, hash, aBodyId, aBodyId, functor))
        BSTScatterTableBase_Rehash(set);
}
}   // namespace f4m_141d6d9a0

// @f4 0x141d6db30
// hknpBSWorld::activatePendingBodiesPostCollide   bhkworld.cpp:2851
namespace f4m_141d6db40 {
// src: PC_PDB_2019 0x141d6db40
// hknpBSWorld::activatePendingBodiesPostCollide
//
// Activates the bodies the collide step left pending: the set of pending body ids is
// walked while the post-collide lock is held (the guard takes it and releases it), and
// the set is emptied afterwards.

class hknpWorld;
class hknpSolverData;

struct hknpBodyId {
    unsigned int m_value;
};

// The set walker and the scatter table's trivial element destructor, both compiled out of
// line in this build.
extern "C" void BSTScatterTableBase_ForEachImpl(const void* table, const void* shim);
extern "C" void BSTScatterTableKernel_NoOpFunctor(const hknpBodyId& key, const hknpBodyId& value);

// One slot of the pending-body set: the id is both the key and the value of the set, and
// the chain link is null while the slot is unused.
struct BodyIdSetEntry {
    hknpBodyId m_id;      // 0x00
    void* m_next;         // 0x08
};

// The storage of BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy>.
class BodyIdSetTable {
public:
    template <class Functor>
    void ForEach(const Functor& functor) const {
        const Functor* pFunctor = &functor;
        BSTScatterTableBase_ForEachImpl(this, &pFunctor);
    }

    unsigned int m_size;          // 0x00
    unsigned int m_capacity;      // 0x04  slot count, a power of two
    unsigned int m_freeCount;     // 0x08  filled back up by a clear
    unsigned int m_probeLimit;    // 0x0c  restored to the capacity by a clear
    void* m_chainEnd;             // 0x10
    unsigned char m_pad18[8];     // 0x18
    BodyIdSetEntry* m_entries;    // 0x20  slot array
};

// A BSTSet<hknpBodyId, ...>: the hash policy object, then the scatter table.
class BodyIdSet {
public:
    template <class Functor>
    void ForEach(const Functor& functor) const {
        m_table.ForEach(functor);
    }

    unsigned __int64 m_hashSeed;  // 0x00
    BodyIdSetTable m_table;       // 0x08
};

// The part of the world the block world is built on. Only its size matters here; the
// per-body work happens in the out-of-line walker.
class hknpWorld {
public:
    unsigned char m_fields[0x6D0];
};

// The functor the walker hands every pending body id to; it carries the world whose
// bodies are activated.
struct ActivatePendingBody {
    hknpWorld* m_world;
};

class hknpBSWorld : public hknpWorld {
public:
    void activatePendingBodiesPostCollide(hknpWorld* world, hknpSolverData* solverData);

private:
    void* m_userData;                        // 0x6D0
    unsigned char m_worldLock[8];            // 0x6D8  BSReadWriteLock
    BodyIdSet ActivateBodyPostCollideSet;    // 0x6E0
    BSSpinLock ActivateBodyPostCollideLock;  // 0x710
};

void hknpBSWorld::activatePendingBodiesPostCollide(hknpWorld* world, hknpSolverData* solverData)
{
    BSAutoLock<BSSpinLock> lock(ActivateBodyPostCollideLock);
    ActivatePendingBody visitor = { this };
    ActivateBodyPostCollideSet.ForEach(visitor);

    BodyIdSetTable& table = ActivateBodyPostCollideSet.m_table;
    if (table.m_entries) {
        unsigned int remaining = table.m_capacity;
        BodyIdSetEntry* slot = table.m_entries;
        while (remaining != 0) {
            --remaining;
            if (slot->m_next) {
                BSTScatterTableKernel_NoOpFunctor(slot->m_id, slot->m_id);
                slot->m_next = 0;
            }
            ++slot;
        }
    } else {
        table.m_capacity = 0;
    }
    table.m_freeCount = table.m_capacity;
    table.m_probeLimit = table.m_capacity;
}
}   // namespace f4m_141d6db40

// @f4 0x141d6dfa0
// hknpBSWorld::addConstraintBodyMapEntry   bhkworld.cpp:2933
namespace f4m_141d6dfb0 {
struct Pair_141d6dfb0
{
    uint8_t  unk00[8];
    uint32_t a; // 0x08
    uint32_t b; // 0x0c
};

void hkMultiMap_insert(void* links, uint32_t from, uint32_t to);

// An 8-byte value passed by value (unused here).
struct Arg_141d6dfb0
{
    void* value;
};

struct Object_141d6dfb0
{
    void hknpBSWorld_addConstraintBodyMapEntry(Arg_141d6dfb0 unused, const Pair_141d6dfb0* pair);

    uint8_t unk000[0x718];
    uint8_t links[8]; // 0x718
};

// Links the pair both ways.
void Object_141d6dfb0::hknpBSWorld_addConstraintBodyMapEntry(Arg_141d6dfb0 unused, const Pair_141d6dfb0* pair)
{
    hkMultiMap_insert(links, pair->a, pair->b);
    hkMultiMap_insert(links, pair->b, pair->a);
}
}   // namespace f4m_141d6dfb0

// @f4 0x141d6dff0
// hknpBSWorld::removeConstraintBodyMapEntry   bhkworld.cpp:2942
namespace f4m_141d6e000 {
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    uint32_t m_state;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hknpConstraint {
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    uint64_t m_data[6];
};

template <typename KEY>
struct hkMultiMapOperations {
    static __forceinline unsigned int hash(KEY key, unsigned int mod) { return ((unsigned int)key >> 4) * 2654435761u & mod; }
    static __forceinline hkBool32 isValid(KEY key) { return key != KEY(-1); }
    static __forceinline hkBool32 equal(KEY key0, KEY key1) { return key0 == key1; }
};

class Dummy;

template <typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap {
public:
    typedef Dummy* Iterator;

    struct KeyValuePair {
        KEY key;
        VAL val;
    };

    void remove(Iterator it);

    __forceinline Iterator findKeyValue(KEY key, VAL val) const
    {
        for (unsigned int i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod) {
            const KeyValuePair& pair = m_elem[i];
            if (OPS::equal(pair.key, key) && pair.val == val) {
                return (Iterator)(uint64_t)i;
            }
        }
        return (Iterator)(int64_t)(m_hashMod + 1);
    }

    __forceinline bool isValid(Iterator it) const { return (int)(int64_t)it <= m_hashMod; }

    __forceinline void removeKeyValue(KEY key, VAL val)
    {
        Iterator it = findKeyValue(key, val);
        if (isValid(it)) {
            remove(it);
        }
    }

    KeyValuePair* m_elem;
    int m_numElems;
    int m_hashMod;
};

class hknpWorld;

class hknpBSWorld {
public:
    void removeConstraintBodyMapEntry(hknpWorld* world, hknpConstraintId aConstraintId);

    const hknpConstraint& getConstraint(const hknpConstraintId& id)
    {
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        const hknpConstraint& constraint = m_constraints[id.value()];
        m_threadSafetyCheck.releaseReadAccess();
        return constraint;
    }

    uint64_t m_header[37];
    hknpConstraint* m_constraints;
    uint64_t m_managers[172];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    uint64_t m_world[16];
    hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator> ConstrainedBodyFromBody;
};

// src: PC_PDB_2019 0x141d6e000
void hknpBSWorld::removeConstraintBodyMapEntry(hknpWorld*, hknpConstraintId aConstraintId)
{
    const hknpConstraint& constraint = getConstraint(aConstraintId);
    ConstrainedBodyFromBody.removeKeyValue(constraint.m_bodyIdA, constraint.m_bodyIdB);
    ConstrainedBodyFromBody.removeKeyValue(constraint.m_bodyIdB, constraint.m_bodyIdA);
}
}   // namespace f4m_141d6e000

// @f4 0x141d6e120
// BSClothJobs::Clear   bhkworld.cpp:531
namespace f4m_141d6e130 {
// A Havok reference-counted object.  src: modding community (hkReferencedObject)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject();

    void removeReference() {
        if (memSizeAndFlags != 0) {
            long old;
            long updated;
            do {
                old = referenceCount;
                updated = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&referenceCount, updated, old) != old);
            if (static_cast<uint16_t>(updated) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        volatile long referenceCount;
        struct {
            uint16_t count;
            uint16_t memSizeAndFlags;
        };
    };
};

// A counted Havok pointer.  src: modding community (hkRefPtr)
struct hkRefPtr {
    ~hkRefPtr() { object->removeReference(); }

    hkReferencedObject* object;
};

struct ShapeEntry {
    uint8_t unk00[0x20];
    hkRefPtr shape;
    uint8_t unk28[0x18];
};

// A Havok array.  src: modding community (hkArray)
struct ShapeEntryArray {
    ShapeEntry* data;
    int32_t size;
    int32_t capacityAndFlags;
};

extern ShapeEntryArray BSClothJobs_ClothJobA;

// Releases every cached shape and empties the cache.
void BSClothJobs_Clear() {
    ShapeEntry* entry = BSClothJobs_ClothJobA.data;
    ShapeEntry* last = BSClothJobs_ClothJobA.data + BSClothJobs_ClothJobA.size;
    for (; entry != last; ++entry) {
        entry->~ShapeEntry();
    }
    BSClothJobs_ClothJobA.size = 0;
}
}   // namespace f4m_141d6e130

// @f4 0x141d6e690
// bhkWorld::SetOrigin   bhkworld.cpp:1631
namespace f4m_141d6e6a0 {
extern "C" float fBS2HkScaleSC_f;

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

extern "C" void bhkWorld_SethkOrigin(void* object, Vector4* value);

void bhkWorld_SetOrigin(void* object, Vector4* source)
{
    float scale = fBS2HkScaleSC_f;
    Vector4 result;
    result.x = scale * source->x;
    result.y = scale * source->y;
    result.z = scale * source->z;
    result.w = 0.0f;
    bhkWorld_SethkOrigin(object, &result);
}
}   // namespace f4m_141d6e6a0

// @f4 0x141d6e6e0
// bhkWorld::GetOrigin   bhkworld.cpp:1643
namespace f4m_141d6e6f0 {
extern __declspec(align(16)) unsigned char DAT_142e3d180[];
extern __declspec(align(16)) unsigned char DAT_142e3d190[];
extern __declspec(align(16)) unsigned char DAT_142e3d1b0[];
extern unsigned char fHk2BSScaleSC[];

void bhkWorld_GetOrigin(__int64 a0, __int64 a1)
{
    __m128 v1001;
    float v1002;
    __m128 v1003;
    __m128 v1004;
    __m128 v1005;
    __m128 v1006;
    __m128 v1007;
    __m128 v1008;
    __m128 v1009;
    __m128 t5001;
    __m128 v1010;
    __m128 v1011;
    __m128 v1012;
    __m128 v1013;
    __m128 v1014;
    __m128 v1015;
    __m128 v1016;
    __m128 v1017;
    __m128 v1018;
    __m128 t5002;
    __m128 v1019;
    __m128 v1020;
    __m128 v1021;
    __m128 v1022;
    __m128 v1023;
    __m128 v1024;
    __m128 v1025;
    __m128 v1026;
    __m128 v1027;
    __m128 t5003;
    __m128 v1028;
    v1001 = (__m128)((__m128)(*(__m128*)DAT_142e3d180));
    v1002 = (float)((float)(*(float*)fHk2BSScaleSC));
    v1003 = _mm_and_ps(v1001, *(__m128*)((char*)((__int64)(a0)) + 80));
    v1004 = (__m128)(v1003);
    v1005 = _mm_shuffle_ps(v1004, v1003, (int)78);
    v1006 = _mm_or_ps(v1005, v1003);
    v1007 = (__m128)(v1006);
    v1008 = _mm_shuffle_ps(v1007, v1006, (int)177);
    v1009 = _mm_or_ps(v1008, v1006);
    t5001 = _mm_set_ss(v1002);
    v1010 = _mm_mul_ss(v1009, t5001);
    _mm_store_ss((float*)((__int64)&*(float*)((char*)((__int64)(a1)))), v1010);
    v1011 = (__m128)((__m128)(*(__m128*)DAT_142e3d190));
    v1012 = _mm_and_ps(v1011, *(__m128*)((char*)((__int64)(a0)) + 80));
    v1013 = (__m128)(v1012);
    v1014 = _mm_shuffle_ps(v1013, v1012, (int)78);
    v1015 = _mm_or_ps(v1014, v1012);
    v1016 = (__m128)(v1015);
    v1017 = _mm_shuffle_ps(v1016, v1015, (int)177);
    v1018 = _mm_or_ps(v1017, v1015);
    t5002 = _mm_set_ss(v1002);
    v1019 = _mm_mul_ss(v1018, t5002);
    _mm_store_ss((float*)((__int64)&*(float*)((char*)((__int64)(a1)) + 4)), v1019);
    v1020 = (__m128)((__m128)(*(__m128*)DAT_142e3d1b0));
    std::atomic_signal_fence(std::memory_order_seq_cst); v1021 = _mm_and_ps(v1020, *(__m128*)((char*)((__int64)(a0)) + 80));
    v1022 = (__m128)(v1021);
    v1023 = _mm_shuffle_ps(v1022, v1021, (int)78);
    v1024 = _mm_or_ps(v1023, v1021);
    v1025 = (__m128)(v1024);
    v1026 = _mm_shuffle_ps(v1025, v1024, (int)177);
    v1027 = _mm_or_ps(v1026, v1024);
    t5003 = _mm_set_ss(v1002);
    v1028 = _mm_mul_ss(v1027, t5003);
    _mm_store_ss((float*)((__int64)&*(float*)((char*)((__int64)(a1)) + 8)), v1028);
    return;
}
}   // namespace f4m_141d6e6f0

// @f4 0x141d6e770
// bhkWorld::SethkOrigin   bhkworld.cpp:1652
namespace f4m_141d6e780 {
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
void hknpWorld_shiftBroadPhase(__int64, __int64, __int64, int);
void BSReadWriteLock_LockForWrite(__int64);
void BSReadWriteLock_UnlockRead(__int64);
void BSReadWriteLock_UnlockWrite(__int64);

__declspec(align(16)) struct Frame
{
    __int64 q[2];
};

float bhkWorld_SethkOrigin(__int64 a0, __int64 a1)
{
    Frame lframe;
    __int64 v1007;
    unsigned int v1009;
    __int64 v1010;
    unsigned int v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1027;
    __int64 v1028;
    unsigned int v1029;
    __int64 v1030;
    __int64 v1044;
    __m128 v1071;
    float t5001;
    v1007 = (__int64)((__int64)(a0));
    v1009 = (unsigned int)((int)5433);
    v1010 = (__int64)((__int64)(a1));
    v1011 = (unsigned int)((int)1);
    if (bhkAutoWorldMark_UseEmptyMarks == 0) {
        if (v1007 == (__int64)0) goto L141d6e7df;
        v1012 = (__int64)(*(__int64*)((char*)(v1007) + 96));
        if (v1012 == (__int64)0) goto L141d6e7e1;
        v1013 = (__int64)(v1012 + (__int64)1752);
        BSReadWriteLock_LockForWrite((__int64)(v1013));
        goto L141d6e7e1;
    }
    v1011 = (unsigned int)((int)2);
    L141d6e7df:;
    v1012 = (unsigned int)((unsigned int)0);
    L141d6e7e1:;
    v1027 = (__int64)(*(__int64*)((char*)(v1007) + 96));
    v1028 = (__int64)((__int64)&lframe);
    v1029 = (unsigned int)((unsigned int)0);
    v1030 = (__int64)(v1010);
    hknpWorld_shiftBroadPhase((__int64)(v1027), (__int64)(v1030), (__int64)(v1028), (int)((int)(v1029)));
    if (v1012 != (__int64)0) {
        v1044 = (__int64)(v1012 + (__int64)1752);
        if (v1011 == (unsigned int)0) {
            BSReadWriteLock_UnlockRead((__int64)(v1044));
            goto L141d6e811;
        }
        BSReadWriteLock_UnlockWrite((__int64)(v1044));
    }
    L141d6e811:;
    v1071 = (__m128)(*(__m128*)((char*)((__int64)&lframe)));
    *(__m128*)((char*)(v1007) + 80) = (__m128)(v1071);
    t5001 = _mm_cvtss_f32(v1071);
    return (float)(t5001);
}
}   // namespace f4m_141d6e780

// @f4 0x141d6fcb0
// bhkWorld::BuildClothJobsForStep   bhkworld.cpp:1332
namespace f4m_141d6fcc0 {
namespace BSClothUtils {
struct BSTransformSet;
}

namespace BSClothJobs {
void SolveClothJob(void* apData);
}

namespace BSJobs {
enum SyncType {
    SYNC_NONE,
    SYNC_FENCE,
    SYNC_BARRIER
};

class JobList {
public:
    void AddJob(void (*apFunc)(void*), void* apData, const char* apName);
    void InsertSyncPoint(SyncType aeType);
    void* pJob;
};
}

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct ClothTransformArray {
    BSClothUtils::BSTransformSet** m_data;
    int m_size;
};

struct ClothInstance {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ClothTransformArray TransformSets;
};

struct ClothEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ClothInstance* pInstance;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern unsigned long hkMonitorStream_m_instance;
extern unsigned int bhkWorld_uiNumClothStepsS;
extern int DAT_143851fa8;
extern ClothEntry* BSClothJobs_ClothJobA;
extern const char DAT_142c630d0[];

struct hkMonitorTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
    uint32_t m_time1;
    void setTime() { m_time0 = (uint32_t)__rdtsc(); }
};

static inline void MonitorTimer(hkMonitorStream* apStream, const char* apName)
{
    if (apStream->m_end < apStream->m_capacityMinus16) {
        hkMonitorTimerCommand* pCommand = (hkMonitorTimerCommand*)apStream->m_end;
        pCommand->m_commandAndMonitor = apName;
        pCommand->setTime();
        apStream->m_end = (char*)(pCommand + 1);
    }
}

class bhkWorld {
public:
    void BuildClothJobsForStep(BSJobs::JobList* apJobList, bool (*apFilter)(BSClothUtils::BSTransformSet*));
};

// src: PC_PDB_2019 0x141d6fcc0
void bhkWorld::BuildClothJobsForStep(BSJobs::JobList* apJobList, bool (*apFilter)(BSClothUtils::BSTransformSet*))
{
    hkMonitorStream* pStream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    MonitorTimer(pStream, "TtbhkWorld::BuildClothJobsForStep");
    if (apJobList) {
        for (unsigned int iIteration = 0; iIteration < bhkWorld_uiNumClothStepsS; ++iIteration) {
            for (int i = 0; i < DAT_143851fa8; ++i) {
                ClothInstance* pInstance = BSClothJobs_ClothJobA[i].pInstance;
                BSClothUtils::BSTransformSet* pSet = pInstance->TransformSets.m_size ? pInstance->TransformSets.m_data[0] : nullptr;
                if (!apFilter || apFilter(pSet)) {
                    apJobList->AddJob(BSClothJobs::SolveClothJob, (void*)(int64_t)i, nullptr);
                }
            }
            if (iIteration < bhkWorld_uiNumClothStepsS - 1) {
                apJobList->InsertSyncPoint(BSJobs::SYNC_FENCE);
                apJobList->InsertSyncPoint(BSJobs::SYNC_BARRIER);
            }
        }
    }
    MonitorTimer(pStream, DAT_142c630d0);
}
}   // namespace f4m_141d6fcc0

// @f4 0x141d6fe10
// bhkWorld::FinishClothStep   bhkworld.cpp:1359
namespace f4m_141d6fe20 {
void hclWorld_firePostSimulateCallback(void* target, float value);

struct Object_141d6fe20 {
    char unk000[0x148];
    void* target;  // 148
};

// src: reasoned; hclWorld_firePostSimulateCallback on the target with 0.016 (one 60 Hz frame), when there is one. Name unknown.
void bhkWorld_FinishClothStep(const Object_141d6fe20* object)
{
    void* target = object->target;
    if (target) {
        hclWorld_firePostSimulateCallback(target, 0.016f);
    }
}
}   // namespace f4m_141d6fe20

// @f4 0x141d705b0
// bhkWorld::GarbageCollectHavokThreadMemory   bhkworld.cpp:1096
namespace f4m_141d705c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* imp_TlsGetValue;
extern "C" void* pmemSysS;
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void bhkWorld_GarbageCollectHavokThreadMemory()
{
    if (pmemSysS == nullptr)
        return;
    void* value = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    if (value == nullptr)
        return;
    void* obj = pmemSysS;
    void** vtable = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xC])(obj, value);
}
}   // namespace f4m_141d705c0

// @f4 0x141d705f0
// bhkWorld::GarbageCollectHavokMemory   bhkworld.cpp:1105
namespace f4m_141d70600 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

extern "C" void* pmemSysS;
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void bhkWorld_GarbageCollectHavokMemory()
{
    if (pmemSysS == nullptr)
        return;
    void* value = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    if (value == nullptr)
        return;
    void** obj = reinterpret_cast<void**>(pmemSysS);
    void** vtable = reinterpret_cast<void**>(*obj);
    typedef void (*Func)(void*);
    Func func = reinterpret_cast<Func>(vtable[0x70 / 8]);
    func(obj);
}
}   // namespace f4m_141d70600

// @f4 0x141d70a40
// bhkWorld::AddObjects   bhkworld.cpp:1866
namespace f4m_141d70a50 {
class NiNode;
class NiCollisionObject;
class NiTimeController;
class bhkNPCollisionObject;
class bhkWorld;
struct bhkIAddToWorld;

class NiIntegerExtraData : public NiExtraData // src: reasoned from BSXFlags base
{
public:
    int m_iValue;
};

class BSXFlags : public NiIntegerExtraData // src: PC_PDB_2019 0x141cadef0
{
public:
    static BSXFlags* Find(NiObjectNET* apObject); // src: PC_PDB_2019 0x141cadef0

    enum { Havok = 2 }; // src: modding community, BSX Havok flag
};

class hkTaskQueue;
class hkbnpPhysicsInterface;
class hknpBSWorld;
class hclBSWorld;
class bhkIWorldStepListener;
class bhkTrapListener;
class bhkCharProxyController;
class bhkCharRigidBodyController;

class hknpWorld // src: PC_PDB_2019 bhkWorld member type
{
public:
    enum AdditionMode : int;
};

// src: PC_PDB_2019 bhkWorld::CharProxyManager layout
class bhkCharProxyManager
{
    struct ThreadLocalCharRBDeferredCmds;
    struct DeferredHkObjectInteractionsCmd;
    struct HandleBumpedCharacterCmd;

public:
    virtual ~bhkCharProxyManager();
private:
    bhkWorld* pWorld;
    BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator> Controllers;
    BSTArray<ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> ThreadCommands;
    BSTArray<DeferredHkObjectInteractionsCmd, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> InteractionCommands;
    BSTArray<HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> BumpedCharacterCommands;
};

// src: PC_PDB_2019 bhkWorld::CharRigidBodyManager layout
class bhkCharRigidBodyManager
{
    struct ThreadLocalCharRBDeferredCmds;
    struct AddConstraintImmediateCmd;
    struct SetCharRBLinVelCmd;

public:
    virtual ~bhkCharRigidBodyManager();
private:
    bhkWorld* pWorld;
    BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator> Controllers;
    BSTArray<ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> ThreadCommands;
    BSTArray<AddConstraintImmediateCmd, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> ConstraintCommands;
    BSTArray<SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> VelocityCommands;
};

namespace bhkWorldNS
{
    enum OBJECTACTION // src: PDB 1.10.155
    {
        OA_ADD = 0,
    };

    union UDATA // src: PDB 1.10.155
    {
        unsigned int i;
        void* p;
    };

    struct ObjectRecData // src: PDB 1.10.155
    {
        bhkWorld* pWorld;
        OBJECTACTION eAction;
        UDATA uDataA[5];
        bool bRecurse;
    };

    typedef void (*POBJECTRECFUNC)(bhkNPCollisionObject*, ObjectRecData&);
}

extern bhkWorldNS::POBJECTRECFUNC bhkWorld_pRecFunctionA;

class bhkWorld : public NiObject // src: PC_PDB_2019 0x141d70a50
{
public:
    bool AddObjects(NiAVObject* apObject, bool abRecurse, bool abNotify, unsigned int aiGroup, bool abForce,
        const bhkIAddToWorld* apAddToWorld);
    static void DoObjectRec(NiAVObject* apObject, bhkWorldNS::ObjectRecData& arData,
        bhkWorldNS::POBJECTRECFUNC apFunc); // src: PC_PDB_2019 0x141d71b90

private:
    hkRefPtr<hkTaskQueue> spTaskQueue;
    BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator> StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
    bhkCharProxyManager CharProxyManager;
    bhkCharRigidBodyManager CharRigidBodyManager;
    hkRefPtr<hclBSWorld> spClothWorld;
    char* pClothStepBuffer;
    int iClothStepBufferSize;
    hknpWorld::AdditionMode eAdditionMode;
    bhkTrapListener* pTrapListener;
    float fOriginalTau;
    float fOriginalDamping;
    bool bGlobalWindActivated;
    bool bAdded;
    bool bEnabled;
};

// src: PC_PDB_2019 0x141d70a50
bool bhkWorld::AddObjects(NiAVObject* apObject, bool abRecurse, bool abNotify, unsigned int aiGroup, bool abForce,
    const bhkIAddToWorld* apAddToWorld)
{
    bool bRet = false;
    if (apObject) {
        // Q14: Keep the masked flag as an integer until the branch.
        int iFlags = BSXFlags::Havok;
        if (!abForce) {
            const BSXFlags* pFlags = BSXFlags::Find(apObject);
            iFlags = pFlags ? pFlags->m_iValue & BSXFlags::Havok : 0;
        }
        if (iFlags != 0) {
            bRet = true;
            bAdded = true;

            bhkWorldNS::ObjectRecData recData;
            recData.pWorld = this;
            recData.bRecurse = abRecurse;
            recData.eAction = bhkWorldNS::OA_ADD;
            recData.uDataA[0].i = abNotify ? 1u : 0u;
            if (!apObject->m_spCollisionObject) {
                recData.uDataA[0].i = 0;
            }
            recData.uDataA[1].i = aiGroup;
            recData.uDataA[2].i = 0;
            recData.uDataA[3].i = 1;
            recData.uDataA[4].p = const_cast<bhkIAddToWorld*>(apAddToWorld);

            bhkWorldNS::POBJECTRECFUNC pFunc = bhkWorld_pRecFunctionA;
            if (pFunc) {
                DoObjectRec(apObject, recData, pFunc);
            }
        }
    }
    return bRet;
}
}   // namespace f4m_141d70a50

// @f4 0x141d70d50
// bhkWorld::RemoveObjects   bhkworld.cpp:1918
namespace f4m_141d70d60 {
class bhkNPCollisionObject;

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);

    char m_pad0[0x18];
    int iFlags;
};

namespace bhkWorldNS
{
    struct ObjectRecData
    {
        void* pWorld;
        int iCount;
        char m_pad0c[0x38 - 0x0c];
        bool bRecurse;
    };
}

extern void (*DAT_143851e98)(bhkNPCollisionObject*, bhkWorldNS::ObjectRecData&);

class bhkWorld
{
public:
    static bool RemoveObjects(NiAVObject* apObject, bool abRecurse, bool abForce);
    static void DoObjectRec(NiAVObject* apObject, bhkWorldNS::ObjectRecData& arData,
        void (*apFunc)(bhkNPCollisionObject*, bhkWorldNS::ObjectRecData&));
};

// src: PC_PDB_2019 0x141d70d60
bool bhkWorld::RemoveObjects(NiAVObject* apObject, bool abRecurse, bool abForce)
{
    bool bResult = false;
    if (apObject)
    {
        int iRemove = 1;
        if (!abForce)
        {
            BSXFlags* pFlags = BSXFlags::Find((NiObjectNET*)apObject);
            iRemove = pFlags ? pFlags->iFlags & 2 : 0;
        }
        if (iRemove)
        {
            bhkWorldNS::ObjectRecData recData;
            recData.pWorld = 0;
            recData.bRecurse = abRecurse;
            recData.iCount = 1;
            if (DAT_143851e98)
                DoObjectRec(apObject, recData, DAT_143851e98);
            bResult = abForce;
        }
    }
    return bResult;
}
}   // namespace f4m_141d70d60

// @f4 0x141d70de0
// bhkWorld::SetCollisionGroup   bhkworld.cpp:2116
namespace f4m_141d70df0 {
extern unsigned char DAT_143851ec0[];
uint64_t BSXFlags_Find();
void* bhkWorld_DoObjectRec(uint64_t, uint64_t, uint64_t);

struct Flags
{
    uint64_t m0;
    uint64_t m8;
    uint64_t m10;
    volatile uint32_t m18;
};

template<class T> inline T QLoad(const T& v) { return v; }

bool bhkWorld_SetCollisionGroup(void* apObject, unsigned int aiGroup, uint8_t abRecurse, uint8_t abForce)
{
    struct { __int64 q[8]; } recData;
    bool result = false;
    if (apObject != nullptr)
    {
        if (abForce == 0)
        {
            Flags* pFlags = (Flags*)BSXFlags_Find();
            unsigned int af1 = (pFlags) ? (unsigned int)((QLoad(pFlags->m18)) & 2) : 0;
            if ((af1) == 0) goto done;
        }
        {
          __int64 zero;
          zero = (unsigned int)((unsigned int)0);
          *(__int64*)((char*)((__int64)&recData)) = (__int64)(zero);
          *(unsigned char*)((char*)((__int64)&recData) + 0x38) = (unsigned char)((unsigned char)(abRecurse));
          *(int*)((char*)((__int64)&recData) + 0x8) = (int)((int)6);
          *(int*)((char*)((__int64)&recData) + 0x10) = (int)((unsigned int)(aiGroup));
        }
        if (*(void**)DAT_143851ec0 != nullptr)
        {
            auto t1 = *(uint64_t*)DAT_143851ec0;
            bhkWorld_DoObjectRec((uint64_t)apObject, (uint64_t)&recData, t1);
        }
        result = true;
    }
done:
    return result;
}
}   // namespace f4m_141d70df0

// @f4 0x141d70e80
// bhkWorld::SetMotion   bhkworld.cpp:2081
namespace f4m_141d70e90 {
// Reference: saved FNV creature_o2_variant.cpp conditional traversal-context callback; target gate tests state bit2 and uses a 64-byte context prefix.
struct Object;struct State {void* field0;void* field8;void* field10;unsigned flags;};extern State* BSXFlags_Find(Object*);
struct Context {Object* current;unsigned traversalFlags,fieldc;int value;unsigned field14;int option;unsigned field1c;void* field20;void* field28;void* field30;bool recurse;};
struct Callback;extern Callback* DAT_143851eb8;extern void bhkWorld_DoObjectRec(Object*,Context*,Callback*);
inline unsigned IsEnabled(Object* object){State* state=BSXFlags_Find(object);return state?(state->flags&2):0;}
bool bhkWorld_SetMotion(Object* object,int value,bool recurse,bool force,bool option){bool result=false;if(object && (force || IsEnabled(object))){Context context;result=true;context.current=0;context.recurse=recurse;context.traversalFlags=5;context.value=value;context.option=option;if(DAT_143851eb8)bhkWorld_DoObjectRec(object,&context,DAT_143851eb8);}return result;}
}   // namespace f4m_141d70e90

// @f4 0x141d70f20
// bhkWorld::UpdatePosition   bhkworld.cpp:1949
namespace f4m_141d70f30 {
struct NiRTTI;
class NiIntegerExtraData : public NiExtraData {
public:
    int value;
};
class BSXFlags : public NiIntegerExtraData {
public:
    enum { kHavok = 1 << 1 };
    static BSXFlags* Find(NiObjectNET* object);
    static int GetFlags(NiObjectNET* object, int mask)
    {
        const BSXFlags* extra = Find(object);
        return extra ? (extra->value & mask) : 0;
    }
};

class bhkWorld;
class bhkNPCollisionObject;
struct bhkIAddToWorld;
namespace bhkWorldNS {
    struct ObjectRecData {
        enum Operation { kUpdatePosition = 2 };
        bhkWorld* world;
        Operation operation;
        uintptr_t operationArguments[4];
        const bhkIAddToWorld* addFilter;
        bool recurse;
    };
    typedef void (*ObjectCallback)(bhkNPCollisionObject*, ObjectRecData&);
}

// Indexed by ObjectRecData::Operation.
extern "C" bhkWorldNS::ObjectCallback bhkWorld_pRecFunctionA[];

class bhkWorld {
public:
    static bool UpdatePosition(NiAVObject* object, bool recurse, bool skipFlagsCheck);
    static void DoObjectRec(NiAVObject* object, bhkWorldNS::ObjectRecData& data,
                            bhkWorldNS::ObjectCallback callback);
};

// src: PC_PDB_2019 0x141d70f30
bool bhkWorld::UpdatePosition(NiAVObject* object, bool recurse, bool skipFlagsCheck)
{
    bool updated = false;
    if (object && (skipFlagsCheck || BSXFlags::GetFlags(object, BSXFlags::kHavok))) {
        bhkWorldNS::ObjectRecData data;
        data.world = 0;
        data.recurse = recurse;
        data.operation = bhkWorldNS::ObjectRecData::kUpdatePosition;
        bhkWorldNS::ObjectCallback callback = bhkWorld_pRecFunctionA[data.operation];
        if (callback)
            DoObjectRec(object, data, callback);
        updated = true;
    }
    return updated;
}
}   // namespace f4m_141d70f30

// @f4 0x141d70fa0
// bhkWorld::Enable   bhkworld.cpp:1982
namespace f4m_141d70fb0 {
class BSXFlags {
public:
    uint8_t pad0[0x18];
    int m_iValue;

    static BSXFlags* Find(NiObjectNET* apObject);
    static int GetFlags(NiObjectNET* apObject) { BSXFlags* pFlags = Find(apObject); return pFlags ? pFlags->m_iValue : 0; }
    static bool HasHavok(NiObjectNET* apObject) { BSXFlags* pFlags = Find(apObject); return pFlags && (pFlags->m_iValue & 2); }
    static int GetHavok(NiObjectNET* apObject) { BSXFlags* pFlags = Find(apObject); return pFlags ? (pFlags->m_iValue & 2) : 0; }
};

struct Node;
struct WalkArg {
    void* pCallback;
    uint32_t uiType;
    uint32_t pad0c;
    uint32_t uiValue;
    uint8_t pad14[0x24];
    bool bRecurse;
    uint8_t pad39[7];
};

extern void* DAT_143851ea8;

void WalkTree(Node* apNode, WalkArg* apArg, void (*apCallback)(void*, WalkArg*));

class bhkWorld {
public:
    static bool Enable(NiAVObject* apObject, bool abEnable, bool abRecurse, bool abForce);
};

// src: PC_PDB_2019 0x141d70fb0
bool bhkWorld::Enable(NiAVObject* apObject, bool abEnable, bool abRecurse, bool abForce)
{
    bool bResult = false;
    if (apObject && (abForce || BSXFlags::GetHavok(apObject)))
    {
        bResult = true;
        void (*pCallback)(void*, WalkArg*) = (void (*)(void*, WalkArg*))DAT_143851ea8;
        WalkArg recData;
        recData.pCallback = 0;
        recData.bRecurse = abRecurse;
        recData.uiType = 3;
        recData.uiValue = abEnable;
        if (pCallback)
            WalkTree((Node*)apObject, &recData, pCallback);
    }
    return bResult;
}
}   // namespace f4m_141d70fb0

// @f4 0x141d71040
// bhkWorld::SetDismemberedLimb   bhkworld.cpp:2015
namespace f4m_141d71050 {
struct Localm48;

struct Localm48
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	char pad14[0x24];
	unsigned char u38;
};

extern unsigned __int64 DAT_143851ee0;
void bhkWorld_DoObjectRec(unsigned __int64, void*, unsigned __int64);

unsigned char bhkWorld_SetDismemberedLimb(unsigned __int64 auiArg0, unsigned char auiArg1, unsigned char auiArg2)
{
	Localm48 kLocalm48;
	if (auiArg0)
	{
	kLocalm48.u38 = (unsigned char)auiArg2;
	unsigned __int64 v0 = DAT_143851ee0;
	kLocalm48.u0 = 0;
	kLocalm48.u8 = 0xa;
	kLocalm48.u10 = (unsigned char)auiArg1;
	if (v0)
	{
	bhkWorld_DoObjectRec(auiArg0, &kLocalm48, v0);
	}
	return 1;
	}
	return 0;
}
}   // namespace f4m_141d71050

// @f4 0x141d71090
// bhkWorld::KillHavok   bhkworld.cpp:2042
namespace f4m_141d710a0 {
struct NiRTTI;
class NiObjectNET : public NiObject {};
class NiCollisionObject;
class NiAVObject : public NiObjectNET {
public:
    void SetCollisionObject(NiCollisionObject* collision);
};

class NiIntegerExtraData : public NiExtraData {
public:
    int value;
};
class BSXFlags : public NiIntegerExtraData {
public:
    enum { kHavok = 1 << 1 };
    static BSXFlags* Find(NiObjectNET* object);
    static int GetFlags(NiObjectNET* object, int mask)
    {
        const BSXFlags* extra = Find(object);
        return extra ? (extra->value & mask) : 0;
    }
};

namespace BSVisit { enum BSVisitControl { kContinue, kStop }; }
struct RemoveCollisionVisitor {
    BSVisit::BSVisitControl operator()(NiAVObject* object) const
    {
        object->SetCollisionObject(0);
        return BSVisit::kContinue;
    }
};
// Scene traversal specialized for removing each object's collision attachment.
extern "C" BSVisit::BSVisitControl BSVisit_TraverseScenegraphAVObjects(NiAVObject* root, const RemoveCollisionVisitor& visitor);

class bhkWorld {
public:
    static bool KillHavok(NiAVObject* object, bool skipFlagsCheck);
};

// src: PC_PDB_2019 0x141d710a0
bool bhkWorld::KillHavok(NiAVObject* object, bool skipFlagsCheck)
{
    bool removed = false;
    if (object && (skipFlagsCheck || BSXFlags::GetFlags(object, BSXFlags::kHavok))) {
        removed = true;
        BSVisit_TraverseScenegraphAVObjects(object, RemoveCollisionVisitor());
    }
    return removed;
}
}   // namespace f4m_141d710a0

// @f4 0x141d710e0
// bhkWorld::Activate   bhkworld.cpp:2539
namespace f4m_141d710f0 {
// Reference: saved FNV missileprojectile_o2_variant.cpp conditional traversal callback; own task0916 context/gate helper. Target flag8 and separate callback independently checked.
struct Object;struct State {void* field0;void* field8;void* field10;unsigned flags;};extern State* BSXFlags_Find(Object*);
struct Context {Object* current;unsigned traversalFlags,fieldc;int value;unsigned field14;int option;unsigned field1c;void* field20;void* field28;void* field30;bool recurse;};
struct Callback;extern Callback* DAT_143851ed0;extern void bhkWorld_DoObjectRec(Object*,Context*,Callback*);
inline unsigned IsEnabled(Object* object){State* state=BSXFlags_Find(object);return state?(state->flags&2):0;}
bool bhkWorld_Activate(Object* object,bool value,bool recurse,bool force){bool result=false;if(object && (force || IsEnabled(object))){Context context;result=true;context.current=0;context.recurse=recurse;context.traversalFlags=8;context.value=value;if(DAT_143851ed0)bhkWorld_DoObjectRec(object,&context,DAT_143851ed0);}return result;}
}   // namespace f4m_141d710f0

// @f4 0x141d71180
// bhkWorld::IsActive   bhkworld.cpp:2646
namespace f4m_141d71190 {
extern unsigned char DAT_143851ec8[];
uint64_t BSXFlags_Find();
void* bhkWorld_DoObjectRec(uint64_t, uint64_t, uint64_t);

struct Flags
{
    uint64_t m0; // +0x0
    uint64_t m8; // +0x8
    uint64_t m10; // +0x10
    volatile uint32_t m18; // +0x18
};

template<class T> inline T QLoad(const T& v) { return v; }

bool bhkWorld_IsActive(void* apObject, uint8_t abRecurse, uint8_t abForce)
{
    struct { __int64 q[8]; } recData;
    bool result = false;
    if (apObject != nullptr)
    {
        if (abForce == 0)
        {
            Flags* pFlags = (Flags*)BSXFlags_Find();
            unsigned int af1 = (pFlags) ? (unsigned int)((QLoad(pFlags->m18)) & 2) : 0;
            if ((af1) == 0) goto done;
        }
        {
          __int64 zero;
          zero = (unsigned int)((unsigned int)0);
          *(unsigned char*)((char*)((__int64)&recData) + 0x38) = (unsigned char)((unsigned char)(abRecurse));
          *(__int64*)((char*)((__int64)&recData)) = (__int64)(zero);
          *(int*)((char*)((__int64)&recData) + 0x8) = (int)((int)7);
          *(int*)((char*)((__int64)&recData) + 0x10) = (int)((unsigned int)(zero));
        }
        if (*(void**)DAT_143851ec8 != nullptr)
        {
            auto t1 = *(uint64_t*)DAT_143851ec8;
            bhkWorld_DoObjectRec((uint64_t)apObject, (uint64_t)&recData, t1);
        }
        result = *(int*)((char*)((__int64)&recData) + 0x10) != 0;
    }
done:
    return result;
}
}   // namespace f4m_141d71190

// @f4 0x141d71210
// bhkWorld::EnableCollision   bhkworld.cpp:2584
namespace f4m_141d71220 {
// Reference: saved FNV missileprojectile_o2_variant.cpp conditional traversal callback; own tasks0916/0937 context/gate helpers. Target flag9 and separate callback independently checked.
struct Object;struct State {void* field0;void* field8;void* field10;unsigned flags;};extern State* BSXFlags_Find(Object*);
struct Context {Object* current;unsigned traversalFlags,fieldc;int value;unsigned field14;int option;unsigned field1c;void* field20;void* field28;void* field30;bool recurse;};
struct Callback;extern Callback* DAT_143851ed8;extern void bhkWorld_DoObjectRec(Object*,Context*,Callback*);
inline unsigned IsEnabled(Object* object){State* state=BSXFlags_Find(object);return state?(state->flags&2):0;}
bool bhkWorld_EnableCollision(Object* object,bool value,bool recurse,bool force){bool result=false;if(object && (force || IsEnabled(object))){Context context;result=true;context.current=0;context.recurse=recurse;context.traversalFlags=9;context.value=value;if(DAT_143851ed8)bhkWorld_DoObjectRec(object,&context,DAT_143851ed8);}return result;}
}   // namespace f4m_141d71220

// @f4 0x141d712b0
// bhkWorld::Init   bhkworld.cpp:2142
namespace f4m_141d712c0 {
// Construction and teardown have no exception cleanup paths in this routine.
class hkTaskQueue : public hkReferencedObject {
  char queueState[0xe0 - sizeof(hkReferencedObject)];

public:
  hkTaskQueue(int) throw();
};
class hkThreadPool;
class hkBlockStreamAllocator;
class hknpWorld;
class hkbnpPhysicsInterface : public hkReferencedObject {
  char state[0xa0 - sizeof(hkReferencedObject)];

public:
  hkbnpPhysicsInterface(hknpWorld *, hkTaskQueue *, hkThreadPool *,
                        hkBlockStreamAllocator *) throw();
};
class hknpBSBroadPhaseConfig : public hkReferencedObject {
  char config[0x48 - sizeof(hkReferencedObject)];

public:
  hknpBSBroadPhaseConfig() throw();
};
struct hknpBodyQualityId
    : hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdBaseDiscriminant> {
  hknpBodyQualityId(int id)
      : hkHandle<hkUint8, 0xff, hknpBodyQualityIdBaseDiscriminant>(id) {}
};

extern int hkString_memCmp(void const *buf1, void const *buf2, int n) throw();
class hknpBodyQuality {
public:
  enum FlagsEnum : unsigned;
  int m_priority;
  hkFlags<FlagsEnum, unsigned> m_supportedFlags, m_requestedFlags;
  float m_contactCachingRelativeMovementThreshold;
};
template <class T, class I, unsigned Mask> class hkPtrAndInt {
  hkUlong m_ptrAndInt;

public:
  T *getPtr() const { return reinterpret_cast<T *>(m_ptrAndInt & ~hkUlong(Mask)); }
  I getInt() const { return I(m_ptrAndInt & Mask); }
  void setPtr(T *p) { m_ptrAndInt = hkUlong(p) | getInt(); }
  void setInt(I value) { m_ptrAndInt = hkUlong(getPtr()) | value; }
};
struct hkSlot {
  virtual ~hkSlot();
  virtual void unsubscribe();
  hkPtrAndInt<hkSlot, unsigned, 3> m_next;
  void *m_object;
};
struct hkSignal {
  hkPtrAndInt<hkSlot, unsigned, 3> m_slots;
};
template <class T> struct hkSignal1 : hkSignal {
  struct Slot : hkSlot {
    virtual void fire(T);
  };
  __forceinline void fire(T id) {
    m_slots.setInt(1);
    hkPtrAndInt<hkSlot, unsigned, 3> *previous = &m_slots;
    hkSlot *slot = m_slots.getPtr();
    while (slot) {
      hkSlot *next = slot->m_next.getPtr();
      if (slot->m_next.getInt()) {
        delete slot;
        previous->setPtr(next);
      } else {
        static_cast<Slot *>(slot)->fire(id);
        if (slot->m_next.getInt()) {
          delete slot;
          previous->setPtr(next);
        } else
          previous = &slot->m_next;
      }
      slot = next;
    }
    m_slots.setInt(0);
  }
};

class hknpBodyQualityLibrary : public hkReferencedObject {
public:
  struct QualityModifiedSignal : hkSignal1<hknpBodyQualityId> {
  } m_qualityModifiedSignal;
  __declspec(align(16)) hknpBodyQuality m_qualities[32];
  hknpBodyQualityLibrary() throw();
  const hknpBodyQuality &getQuality(hknpBodyQualityId id) const {
    return m_qualities[id.value()];
  }
  __forceinline void updateQuality(hknpBodyQualityId id, const hknpBodyQuality &quality) {
    if (hkString_memCmp(&m_qualities[id.value()], &quality, sizeof(quality)) != 0) {
      m_qualities[id.value()] = quality;
      m_qualityModifiedSignal.fire(id);
    }
  }
};

struct hknpBodyQualityLibraryCinfo {
  float m_unitScale;
  hkBool m_enableWeldingForDefaultObjects, m_enableWeldingForCriticalObjects,
      m_enableContactCaching;
  hknpBodyQualityLibraryCinfo() throw();
};

struct hknpWorldCinfo {
  int m_bodyBufferCapacity;
  char buffers[0x2c];
  hkBlockStreamAllocator *m_persistentStreamAllocator;
  void *m_materialLibrary, *m_motionPropertiesLibrary;
  hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
  unsigned char m_simulationType;
  int m_numSplitterCells;
  hkVector4f m_gravity;
  hkBool m_enableContactCaching, m_mergeEventsBeforeDispatch;
  unsigned char m_leavingBroadPhaseBehavior;
  hkAabb m_broadPhaseAabb;
  hkRefPtr<hknpBSBroadPhaseConfig> m_broadPhaseConfig;
  hkRefPtr<hkReferencedObject> m_collisionFilter;
  void *m_shapeTagCodec;
  float m_collisionTolerance, m_relativeCollisionAccuracy;
  hkBool m_enableWeldingForDefaultObjects, m_enableWeldingForCriticalObjects;
  char solverSettings[42];
  float m_unitScale;
  char scaleSettings[16];
  hknpWorldCinfo() throw();
  ~hknpWorldCinfo() throw();
};

struct hknpMotionPropertiesId
    : hkHandle<hkUint16, 0xffff, struct hknpMotionPropertiesIdBaseDiscriminant> {
  explicit hknpMotionPropertiesId(int id)
      : hkHandle<hkUint16, 0xffff, hknpMotionPropertiesIdBaseDiscriminant>(id) {}
};
class __declspec(align(16)) hknpMotionProperties {
public:
  enum FlagsEnum : unsigned;
  unsigned m_isExclusive;
  hkFlags<FlagsEnum, unsigned> m_flags;
  char deactivationAndSolverSettings[56];
};
class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
  hkUlong m_entryAddedSignal, m_entryModifiedSignal, m_entryRemovedSignal;
  struct MotionEntries {
    hkArray<hknpMotionProperties> m_slots;
    const hknpMotionProperties &operator[](hknpMotionPropertiesId id) const {
      return m_slots[id.value()];
    }
  } m_entries;
};
class hknpThreadSafetyCheck {
public:
  char state[64];
};
class bhkMultithreadedSystem {
public:
  char state[48];
  hkThreadPool *pJobThreadPool;
};

class hknpBSWorld;
class hknpShapeTagCodec;
struct hknpEventSignal;
class bhkWorld;
extern void hknpBodyQualityLibrary_initialize(hknpBodyQualityLibrary *self,
                          struct hknpBodyQualityLibraryCinfo const &cinfo) throw();
extern void hknpWorld_setThreadSafetyAccessChecksEnabled(hknpWorld *self, bool enabled) throw();
extern void hknpWorld_setShapeTagCodec(hknpWorld *self, class hknpShapeTagCodec *shapeTagCodec) throw();
extern void *hkSignal2_subscribe_4(void *self, void *method, char const *name) throw();
extern void *hkSignal2_subscribe_5(void *self, void *method, char const *name) throw();
extern void *hkSignal2_subscribe_6(void *self, void *method, char const *name) throw();
extern struct hknpEventSignal &hknpWorld_getEventSignal(hknpWorld *self, int eventType) throw();
extern void *hkSignal2_subscribe_7(void *self, void *method, char const *name) throw();
extern void hknpBSWorld_registerForSignals(hknpBSWorld *self) throw();
// The caller passes the Boolean result to AcquireMTResources without setting up arguments.
extern bool bhkVisualDebugger_QIsActive() throw();
extern void bhkMultithreadedSystem_AcquireMTResources(bhkMultithreadedSystem *self, bool abLargerSPUBufferSize) throw();
extern void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck *self) throw();
extern void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck *self) throw();
extern void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck *self) throw();
extern void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck *self) throw();
extern void hknpMotionPropertiesLibrary_updateEntry(hknpMotionPropertiesLibrary *self,
                          struct hknpMotionPropertiesId id,
                          class hknpMotionProperties const &motionProperties) throw();
extern void bhkVisualDebugger_AddWorld(class bhkWorld &arWorld) throw();

class __declspec(align(16)) hknpWorld : public hkReferencedObject {
public:
  char managers[0x4c0 - sizeof(hkReferencedObject)];
  char bodyBufferFull[0x30], motionBufferFull[0x50], constraintBufferFull[0x90];
  hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
  char dispatchState[0xb8];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  hknpWorld(const hknpWorldCinfo &) throw();
  struct ReadAccess {
    hknpThreadSafetyCheck &check;
    ReadAccess(hknpThreadSafetyCheck &c) : check(c) { hknpThreadSafetyCheck_acquireReadAccess(&check); }
    ~ReadAccess() { hknpThreadSafetyCheck_releaseReadAccess(&check); }
  };
  hknpMotionPropertiesLibrary *getMotionPropertiesLibrary() {
    ReadAccess read(m_threadSafetyCheck);
    hknpMotionPropertiesLibrary *lib = m_motionPropertiesLibrary;
    return lib;
  }
  hknpMotionPropertiesLibrary *accessMotionPropertiesLibrary() {
    hknpThreadSafetyCheck_acquireWriteAccess(&m_threadSafetyCheck);
    hknpThreadSafetyCheck_acquireReadAccess(&m_threadSafetyCheck);
    hknpThreadSafetyCheck_releaseReadAccess(&m_threadSafetyCheck);
    hknpMotionPropertiesLibrary *lib = m_motionPropertiesLibrary;
    hknpThreadSafetyCheck_releaseWriteAccess(&m_threadSafetyCheck);
    return lib;
  }
};

// The constructor returns the lock address. The caller reads the full state
// through that address because the lock word is volatile.
extern volatile BSReadWriteLock &BSReadWriteLock_ctor(BSReadWriteLock *self) throw();
// The map constructor takes the address of the embedded map.
extern void hkMultiMap_ctor(hkMultiMap<unsigned, unsigned> *self) throw();
extern char DAT_1437187b8;
struct hknpBodyId;
struct BSTScatterTableDefaultHashPolicy;
template <class Key, class HashPolicy> class BSTSet {
public:
  void *allocator;
  unsigned state, capacity, freeCount, freeIndex;
  const void *sentinel;
  void *heapState, *entries;
  void initialize() {
    capacity = 0;
    freeCount = 0;
    freeIndex = 0;
    sentinel = &DAT_1437187b8;
    entries = 0;
  }
};
class hknpBSWorld : public hknpWorld {
public:
  void *m_userData;
  BSReadWriteLock WorldLock;
  BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> ActivateBodyPostCollideSet;
  BSSpinLock ActivateBodyPostCollideLock;
  hkMultiMap<unsigned, unsigned> ConstrainedBodyFromBody;
  virtual ~hknpBSWorld();
  hknpBSWorld(const hknpWorldCinfo &info) throw() : hknpWorld(info) {
    BSReadWriteLock_ctor(&WorldLock);
    ActivateBodyPostCollideSet.initialize();
    ActivateBodyPostCollideLock.owningThread = 0;
    ActivateBodyPostCollideLock.lockCount = 0;
    // The volatile count requires a read of the initialized lock.
    ActivateBodyPostCollideLock;
    hkMultiMap_ctor(&ConstrainedBodyFromBody);
    m_userData = 0;
  }
};

class bhkWorld {
public:
  virtual ~bhkWorld();
  unsigned refCount;
  hkRefPtr<hkTaskQueue> spTaskQueue;
  char StepListenerA[24];
  hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
  char managerLocks[24];
  hkVector4f Origin;
  hkRefPtr<hknpBSWorld> spWorldNP;
  // No exception cleanup runs during world construction.
  virtual void Init(const hknpWorldCinfo &) throw();
};

extern __declspec(thread) unsigned etMemContextS;
extern hkBlockStreamAllocator *DAT_146542bf8, *DAT_146542bf0;
extern hkReferencedObject *DAT_1458e0ad8;
extern hkRefPtr<hknpBodyQualityLibrary> DAT_146542c68;
extern float fGravitySC;
extern hkBool DAT_143851f90;
extern hknpBodyQualityId DAT_143851f0c;
extern bool DAT_143851f48;
extern hknpShapeTagCodec *DAT_1465434b8;
extern bhkMultithreadedSystem *DAT_1459db6b0;
extern void onBodyBufferFullSignal_f(), onMotionBufferFullSignal_f(), onConstarintBufferFullSignal_f(), onBreakableConstraintForceExceeded_f();
struct Monitor {
  virtual ~Monitor();
  virtual void begin();
  virtual void end();
  virtual void enter();
  virtual void leave();
  virtual void enable(unsigned, bool);
};
extern Monitor *hkSingleton_s_instance;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x33; }
  ~MemoryContext() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x141d712c0
void bhkWorld::Init(const hknpWorldCinfo &arhknpWInfo) throw() {
  MemoryContext context;
  hknpWorldCinfo npCinfo;
  npCinfo.m_broadPhaseAabb = arhknpWInfo.m_broadPhaseAabb;
  npCinfo.m_simulationType = 1;
  npCinfo.m_persistentStreamAllocator = DAT_146542bf8;
  npCinfo.m_bodyBufferCapacity = 0x5000;
  npCinfo.m_gravity.set(0.f, 0.f, fGravitySC, 0.f);
  npCinfo.m_collisionFilter = DAT_1458e0ad8;
  npCinfo.m_enableContactCaching = DAT_143851f90;
  npCinfo.m_leavingBroadPhaseBehavior = arhknpWInfo.m_leavingBroadPhaseBehavior;
  npCinfo.m_broadPhaseConfig.setAndDontIncrementRefCount(new hknpBSBroadPhaseConfig);

  if (!DAT_146542c68.val()) {
    DAT_146542c68.setAndDontIncrementRefCount(new hknpBodyQualityLibrary);
    hknpBodyQualityLibraryCinfo bqtCinfo;
    bqtCinfo.m_unitScale = npCinfo.m_unitScale;
    bqtCinfo.m_enableContactCaching = npCinfo.m_enableContactCaching;
    bqtCinfo.m_enableWeldingForDefaultObjects = npCinfo.m_enableWeldingForDefaultObjects;
    bqtCinfo.m_enableWeldingForCriticalObjects = npCinfo.m_enableWeldingForCriticalObjects;
    hknpBodyQualityLibrary_initialize(DAT_146542c68, bqtCinfo);
    hknpBodyQualityLibrary *library = DAT_146542c68;
    hknpBodyQuality quality = library->getQuality(9);
    quality.m_requestedFlags.orWith(0x180);
    library->updateQuality(DAT_143851f0c, quality);
  }

  npCinfo.m_qualityLibrary = DAT_146542c68;
  hknpBSWorld *world = new hknpBSWorld(npCinfo);
  world->m_userData = this;
  hknpWorld_setThreadSafetyAccessChecksEnabled(world, DAT_143851f48);
  spWorldNP.setAndDontIncrementRefCount(world);
  hknpWorld_setShapeTagCodec(world, DAT_1465434b8);
  hkSignal2_subscribe_4(world->bodyBufferFull, &onBodyBufferFullSignal_f,
                "bhkWorld::AnonNS::onBodyBufferFullSignal");
  hkSignal2_subscribe_5(world->motionBufferFull, &onMotionBufferFullSignal_f,
                "bhkWorld::AnonNS::onMotionBufferFullSignal");
  hkSignal2_subscribe_6(world->constraintBufferFull, &onConstarintBufferFullSignal_f,
                "bhkWorld::AnonNS::onConstarintBufferFullSignal");
  hkSignal2_subscribe_7(&hknpWorld_getEventSignal(world, 22), &onBreakableConstraintForceExceeded_f,
                "bhkWorld::AnonNS::onBreakableConstraintForceExceeded");
  hknpBSWorld_registerForSignals(world);

  spTaskQueue.setAndDontIncrementRefCount(new hkTaskQueue(0));
  bhkMultithreadedSystem *system = DAT_1459db6b0;
  bhkMultithreadedSystem_AcquireMTResources(system, bhkVisualDebugger_QIsActive());
  hkThreadPool *pool = DAT_1459db6b0->pJobThreadPool;
  spBehaviorInterface.setAndDontIncrementRefCount(
      new hkbnpPhysicsInterface(world, spTaskQueue, pool, DAT_146542bf0));

  hkSingleton_s_instance->enable(0x49d11cab, false);
  hknpMotionProperties newKeyframe =
      world->getMotionPropertiesLibrary()->m_entries[hknpMotionPropertiesId(2)];
  newKeyframe.m_flags.orWith(2);
  hknpMotionPropertiesLibrary_updateEntry(world->accessMotionPropertiesLibrary(), hknpMotionPropertiesId(2),
                newKeyframe);
  hknpMotionProperties newStatic =
      world->getMotionPropertiesLibrary()->m_entries[hknpMotionPropertiesId(0)];
  newStatic.m_flags.orWith(2);
  hknpMotionPropertiesLibrary_updateEntry(world->accessMotionPropertiesLibrary(), hknpMotionPropertiesId(0),
                newStatic);
  hkSingleton_s_instance->enable(0x49d11cab, true);
  bhkVisualDebugger_AddWorld(*this);
}
}   // namespace f4m_141d712c0

// @f4 0x141d71b10
// bhkWorld::DoObjects   bhkworld.cpp:2344
namespace f4m_141d71b20 {
struct NiRTTI;
class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {};

class NiIntegerExtraData : public NiExtraData {
public:
    int value;
};
class BSXFlags : public NiIntegerExtraData {
public:
    enum { kHavok = 1 << 1 };
    static BSXFlags* Find(NiObjectNET* object);
    static int GetFlags(NiObjectNET* object, int mask)
    {
        const BSXFlags* extra = Find(object);
        return extra ? (extra->value & mask) : 0;
    }
};

class bhkNPCollisionObject;
namespace bhkWorldNS {
    struct ObjectRecData;
    typedef void (*ObjectCallback)(bhkNPCollisionObject*, ObjectRecData&);
}

class bhkWorld {
public:
    static bool DoObjects(NiAVObject* object, bhkWorldNS::ObjectRecData& data,
                          bhkWorldNS::ObjectCallback callback);
    static void DoObjectRec(NiAVObject* object, bhkWorldNS::ObjectRecData& data,
                            bhkWorldNS::ObjectCallback callback);
};

// src: PC_PDB_2019 0x141d71b20
bool bhkWorld::DoObjects(NiAVObject* object, bhkWorldNS::ObjectRecData& data,
                         bhkWorldNS::ObjectCallback callback)
{
    if (object && BSXFlags::GetFlags(object, BSXFlags::kHavok)) {
        DoObjectRec(object, data, callback);
        return true;
    }
    return false;
}
}   // namespace f4m_141d71b20

// @f4 0x141d71b80
// bhkWorld::DoObjectRec   bhkworld.cpp:2366
namespace f4m_141d71b90 {
extern "C" void* bhkNPCollisionObject_GetbhkNPCollisionObject(void* node);

// The child array a node exposes.
// src: reasoned name
struct KidsArray {
    char pad0[0x128];
    void** items;  // +0x128
    char pad130[2];
    uint16_t count;  // +0x132
};

// One node of the tree.
// src: reasoned name
struct Node {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual KidsArray* Children();  // vtable slot 4 (+0x20)
    char pad8[0x100];
    volatile uint64_t flags;  // +0x108
};

// The argument passed down the walk.
// src: reasoned name
struct WalkArg {
    char pad0[8];
    uint32_t mode;  // +0x08
    char padc[0x38 - 0xc];
    uint8_t deep;  // +0x38
};

typedef void (*WalkCallback)(void* value, WalkArg* arg);

// Walks the node, its payload and its children recursively.
// src: reasoned name
void WalkTree(Node* node, WalkArg* arg, WalkCallback callback)
{
    if (node == NULL)
        return;
    void* value = bhkNPCollisionObject_GetbhkNPCollisionObject(node);
    if (arg->mode == 0) {
        uint64_t flags = node->flags;
        flags &= ~0x10ULL;
        flags |= 6;
        node->flags = flags;
    }
    if (value != NULL)
        callback(value, arg);
    if (arg->deep != 0) {
        KidsArray* kids = node->Children();
        if (kids != NULL) {
            for (uint32_t i = 0; i < kids->count; ++i)
                WalkTree(static_cast<Node*>(kids->items[i]), arg, callback);
        }
    }
}
}   // namespace f4m_141d71b90

// @f4 0x141d71dd0
// bhkWorld::RemoveObject   bhkworld.cpp:2451
namespace f4m_141d71de0 {
class Node_141d71de0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    void* unk08;
    void* unk10;
    unsigned short flags;  // 18
};

// src: reasoned; sets flag 0x80 and runs vtable slot 47, when there is a node. Name unknown.
void bhkWorld_RemoveObject(Node_141d71de0* node)
{
    if (node) {
        node->flags |= 0x80;
        node->Slot47();
    }
}
}   // namespace f4m_141d71de0

// @f4 0x141d71df0
// bhkWorld::NI2HKObject   bhkworld.cpp:2465
namespace f4m_141d71e00 {
// Sets bit 0x40 of the 16-bit flag word at +0x18 of the object.
void bhkWorld_NI2HKObject(void *object)
{
    *(unsigned short *)((char *)object + 0x18) |= 0x40;
}
}   // namespace f4m_141d71e00

// @f4 0x141d71e00
// bhkWorld::EnableObject   bhkworld.cpp:2475
namespace f4m_141d71e10 {
// Does nothing (an empty override or callback).
void bhkWorld_EnableObject()
{
}
}   // namespace f4m_141d71e10

// @f4 0x141d71e10
// bhkWorld::DismemberedLimbObject   bhkworld.cpp:2485
namespace f4m_141d71e20 {
struct Node_141d71e20 {
    char unk00[0x18];
    unsigned short flags;  // 18
};

struct Source_141d71e20 {
    char unk00[0x10];
    int enabled;  // 10
};

// src: reasoned; copies the source enabled state into flag 0x800. Name unknown.
void bhkWorld_DismemberedLimbObject(Node_141d71e20* node, const Source_141d71e20* source)
{
    if (source->enabled) {
        node->flags |= 0x800;
        return;
    }
    node->flags &= 0xf7ff;
}
}   // namespace f4m_141d71e20

// @f4 0x141d71e30
// bhkWorld::KillHavokOnObject   bhkworld.cpp:2495
namespace f4m_141d71e40 {
struct Cls_141d71e40 {
    uint8_t unk00[0x10];
    void* ptr10;
};

struct Ref_141d71e40 {
    void* vtable;
    volatile long refCount;
    uint8_t unk0c[4];
    void* owner;
};

extern "C" void bhkWorld_KillHavokOnObject(Cls_141d71e40* self)
{
    void* p = self->ptr10;
    if (p == nullptr) {
        return;
    }
    Ref_141d71e40* r = *reinterpret_cast<Ref_141d71e40**>(reinterpret_cast<uint8_t*>(p) + 0x100);
    if (r != nullptr) {
        *reinterpret_cast<Ref_141d71e40**>(reinterpret_cast<uint8_t*>(p) + 0x100) = nullptr;
        if (_InterlockedDecrement(&r->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(r);
            reinterpret_cast<void(__fastcall*)(Ref_141d71e40*)>(vt[1])(r);
        }
    }
    Ref_141d71e40* r2 = *reinterpret_cast<Ref_141d71e40**>(reinterpret_cast<uint8_t*>(p) + 0x100);
    if (r2 == nullptr) {
        return;
    }
    if (r2->owner == p) {
        return;
    }
    void** vt2 = *reinterpret_cast<void***>(r2);
    reinterpret_cast<void(__fastcall*)(Ref_141d71e40*, void*)>(vt2[0x28])(r2, p);
}
}   // namespace f4m_141d71e40

// @f4 0x141d71ea0
// bhkWorld::SetMotionOnObject   bhkworld.cpp:2509
namespace f4m_141d71eb0 {
// Argument block read by the forwarder; only the field at 0x10 is used here.
struct ForwardedParam {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
};

void bhkNPCollisionObject_SetMotionType(void* target, uint32_t value);

// Forwards the field at 0x10 of the second argument to the handler.
void bhkWorld_SetMotionOnObject(void* target, ForwardedParam* param) {
    bhkNPCollisionObject_SetMotionType(target, param->unk10);
}
}   // namespace f4m_141d71eb0

// @f4 0x141d71eb0
// bhkWorld::GroupObject   bhkworld.cpp:2520
namespace f4m_141d71ec0 {
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);

extern "C" void bhkWorld_GroupObject(void* self, void* arg)
{
    if (self == nullptr) {
        return;
    }
    uint32_t local;
    bhkNPCollisionObject_GetCollisionFilterInfo(self, &local);
    uint16_t lo = static_cast<uint16_t>(local);
    uint32_t hi = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(arg) + 0x10);
    uint32_t value = (hi << 16) | lo;
    local = value;
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Fn)(void*, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vtable[0x30]);
    fn(self, value);
}
}   // namespace f4m_141d71ec0

// @f4 0x141d71f00
// bhkWorld::QActiveObject   bhkworld.cpp:2674
namespace f4m_141d71f10 {
bool bhkNPCollisionObject_IsActive(void* a, void* b);

struct State_141d71f10 {
    char unk00[0x10];
    int count;      // 10
    char unk14[0x24];
    bool pending;   // 38
};

// src: reasoned; on bhkNPCollisionObject_IsActive success, counts the state and clears its pending flag. Name unknown.
void bhkWorld_QActiveObject(void* a, State_141d71f10* state)
{
    if (bhkNPCollisionObject_IsActive(a, state)) {
        ++state->count;
        state->pending = false;
    }
}
}   // namespace f4m_141d71f10

// @f4 0x141d71f30
// bhkWorld::ActivateObject   bhkworld.cpp:2567
namespace f4m_141d71f40 {
extern "C" void* bhkNPCollisionObject_AccessWorld(void* self);
extern "C" void* bhkNPCollisionObject_GetBodyId(void* self, void* out);
extern "C" void hknpBSWorld_activateBody(void* self, uint32_t value);

extern "C" void bhkWorld_ActivateObject(void* self)
{
    if (self == nullptr) {
        return;
    }
    void* p = bhkNPCollisionObject_AccessWorld(self);
    if (p == nullptr) {
        return;
    }
    void* out;
    void* r = bhkNPCollisionObject_GetBodyId(self, &out);
    void* q = bhkNPCollisionObject_AccessWorld(self);
    hknpBSWorld_activateBody(q, *reinterpret_cast<uint32_t*>(r));
}
}   // namespace f4m_141d71f40

// @f4 0x141d71f80
// bhkWorld::DoEnableCollision   bhkworld.cpp:2612
namespace f4m_141d71f90 {
struct PhysicsObject;

struct PhysicsDispatch
{
    void* inheritedMethods[48];
    void (*setFlags)(PhysicsObject* object, uint32_t flags);
};

struct PhysicsObject
{
    PhysicsDispatch* dispatch;
};

struct ShapeState
{
    void* body;
    void* shape;
    uint32_t activeCount;
};

uint32_t* bhkNPCollisionObject_GetCollisionFilterInfo(PhysicsObject* object, uint32_t* flags);

void bhkWorld_DoEnableCollision(PhysicsObject* object, const ShapeState* shapeState)
{
    if (object)
    {
        uint32_t flags;
        bhkNPCollisionObject_GetCollisionFilterInfo(object, &flags);
        const uint32_t inactiveFlag = 1u << 14;
        if (!shapeState->activeCount)
            flags |= inactiveFlag;
        else
            flags &= ~inactiveFlag;
        object->dispatch->setFlags(object, flags);
    }
}
}   // namespace f4m_141d71f90

// @f4 0x141d71fe0
// bhkWorld::SaveSnapshot   bhkworld.cpp:2627
namespace f4m_141d71ff0 {
struct Object;
struct Localm158;
struct Local8;
struct Result1;

struct Object
{
	char pad00[0x60];
	unsigned __int64 u60;
};

struct Localm158
{
	char pad00[0x150];
};

struct Local8
{
	char pad00[0x8];
};

struct Result1
{
	unsigned int u0;
};

void hknpWorldSnapshot_ctor(void*, unsigned __int64);
Result1* hknpWorldSnapshot_save(void*, void*, unsigned __int64);
void hknpWorldSnapshot_dtor(void*);

unsigned char bhkWorld_SaveSnapshot(Object* apThis, unsigned __int64 auiArg1)
{
	Localm158 kLocalm158;
	Local8 kLocal8;
	unsigned __int64 v0 = apThis->u60;
	if (v0)
	{
	hknpWorldSnapshot_ctor(&kLocalm158, v0);
	Result1* r1 = hknpWorldSnapshot_save(&kLocalm158, &kLocal8, auiArg1);
	unsigned char v1 = !r1->u0;
	hknpWorldSnapshot_dtor(&kLocalm158);
	return (unsigned char)v1;
	}
	return 0;
}
}   // namespace f4m_141d71ff0

// @f4 0x141d72070
// bhkWorld::SetPickCountOverride   bhkworld.cpp:1187
namespace f4m_141d72080 {
// mov byte ptr [rip -> bhkWorld_bPickCountOverride], cl. // src: reasoned name

extern "C" { extern unsigned char bhkWorld_bPickCountOverride; }

void bhkWorld_SetPickCountOverride(char v)
{
    bhkWorld_bPickCountOverride = v;
}
}   // namespace f4m_141d72080

// @f4 0x141d72290
// bhkWorld::RegisterCharacterForNextUpdate   bhkworld.cpp:2712
namespace f4m_141d722a0 {
// src: PC_PDB_2019 0x141d722a0
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
    uint32_t previous;
};

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    unsigned int uiWriterThread;
    volatile long iLock;
};

template <class T> struct BSWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class bhkCharacterController
{
public:
    bool IsRBController() const throw();
    char data[0x450];
};

class bhkCharRigidBodyController : public bhkCharacterController {};

struct bhkCharProxyControllerBase_141d722a0 { char pad[0x10]; };
class bhkCharProxyController : public bhkCharProxyControllerBase_141d722a0, public bhkCharacterController {};

class bhkCharProxyManager
{
public:
    bool RegisterCharProxyController(bhkCharProxyController* apController) throw();
    char data[0x70];
};

class bhkCharRigidBodyManager
{
public:
    bool RegisterCharRigidBodyController(bhkCharRigidBodyController* apController) throw();
    char data[0x70];
};

class bhkWorld
{
public:
    bool RegisterCharacterForNextUpdate(bhkCharacterController& arCon);
    char pad00[0x38];
    BSReadWriteLock CharProxyManagerLock;      // +0x38
    BSReadWriteLock CharRigidBodyManagerLock;  // +0x40
    BSReadWriteLock StepListenerALock;         // +0x48
    char pad50[0x18];
    bhkCharProxyManager CharProxyManager;      // +0x68
    bhkCharRigidBodyManager CharRigidBodyManager; // +0xd8
};

bool bhkWorld::RegisterCharacterForNextUpdate(bhkCharacterController& arCon)
{
    MemoryContextScope kContext(0x33);
    if (arCon.IsRBController())
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> kLock(CharRigidBodyManagerLock);
        return CharRigidBodyManager.RegisterCharRigidBodyController(static_cast<bhkCharRigidBodyController*>(&arCon));
    }
    else
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> kLock(CharProxyManagerLock);
        return CharProxyManager.RegisterCharProxyController(static_cast<bhkCharProxyController*>(&arCon));
    }
}
}   // namespace f4m_141d722a0

// @f4 0x141d72360
// bhkWorld::UnregisterCharacterForNextUpdate   bhkworld.cpp:2734
namespace f4m_141d72370 {
// src: PC_PDB_2019 0x141d72370
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
    uint32_t previous;
};

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    unsigned int uiWriterThread;
    volatile long iLock;
};

template <class T> struct BSWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class bhkCharacterController
{
public:
    bool IsRBController() const throw();
    char data[0x450];
};

class bhkCharRigidBodyController : public bhkCharacterController {};

struct bhkCharProxyControllerBase_141d72370 { char pad[0x10]; };
class bhkCharProxyController : public bhkCharProxyControllerBase_141d72370, public bhkCharacterController {};

class bhkCharProxyManager
{
public:
    bool UnregisterCharProxyController(bhkCharProxyController* apController) throw();
    char data[0x70];
};

class bhkCharRigidBodyManager
{
public:
    bool UnregisterCharRigidBodyController(bhkCharRigidBodyController* apController) throw();
    char data[0x70];
};

class bhkWorld
{
public:
    bool UnregisterCharacterForNextUpdate(bhkCharacterController& arCon);
    char pad00[0x38];
    BSReadWriteLock CharProxyManagerLock;      // +0x38
    BSReadWriteLock CharRigidBodyManagerLock;  // +0x40
    BSReadWriteLock StepListenerALock;         // +0x48
    char pad50[0x18];
    bhkCharProxyManager CharProxyManager;      // +0x68
    bhkCharRigidBodyManager CharRigidBodyManager; // +0xd8
};

bool bhkWorld::UnregisterCharacterForNextUpdate(bhkCharacterController& arCon)
{
    MemoryContextScope kContext(0x33);
    if (arCon.IsRBController())
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> kLock(CharRigidBodyManagerLock);
        return CharRigidBodyManager.UnregisterCharRigidBodyController(static_cast<bhkCharRigidBodyController*>(&arCon));
    }
    else
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> kLock(CharProxyManagerLock);
        return CharProxyManager.UnregisterCharProxyController(static_cast<bhkCharProxyController*>(&arCon));
    }
}
}   // namespace f4m_141d72370

// @f4 0x141d72430
// bhkWorld::IsCharacterRegisteredForNextUpdate   bhkworld.cpp:2756
namespace f4m_141d72440 {
// src: PC_PDB_2019 0x141d72440
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
    uint32_t previous;
};

class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
    unsigned int uiWriterThread;
    volatile long iLock;
};

template <class T> struct BSReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class bhkCharacterController
{
public:
    bool IsRBController() const throw();
    char data[0x450];
};

class bhkCharRigidBodyController : public bhkCharacterController {};

struct bhkCharProxyControllerBase_141d72440 { char pad[0x10]; };
class bhkCharProxyController : public bhkCharProxyControllerBase_141d72440, public bhkCharacterController {};

class bhkCharProxyManager
{
public:
    bool IsCharProxyControllerRegistered(bhkCharProxyController* apController) const throw();
    char data[0x70];
};

class bhkCharRigidBodyManager
{
public:
    bool IsCharRigidBodyControllerRegistered(bhkCharRigidBodyController* apController) const throw();
    char data[0x70];
};

class bhkWorld
{
public:
    bool IsCharacterRegisteredForNextUpdate(bhkCharacterController& arCon);
    char pad00[0x38];
    BSReadWriteLock CharProxyManagerLock;      // +0x38
    BSReadWriteLock CharRigidBodyManagerLock;  // +0x40
    BSReadWriteLock StepListenerALock;         // +0x48
    char pad50[0x18];
    bhkCharProxyManager CharProxyManager;      // +0x68
    bhkCharRigidBodyManager CharRigidBodyManager; // +0xd8
};

bool bhkWorld::IsCharacterRegisteredForNextUpdate(bhkCharacterController& arCon)
{
    MemoryContextScope kContext(0x33);
    if (arCon.IsRBController())
    {
        BSAutoLock<BSReadWriteLock, BSReadLockPolicy> kLock(CharRigidBodyManagerLock);
        return CharRigidBodyManager.IsCharRigidBodyControllerRegistered(static_cast<bhkCharRigidBodyController*>(&arCon));
    }
    else
    {
        BSAutoLock<BSReadWriteLock, BSReadLockPolicy> kLock(CharProxyManagerLock);
        return CharProxyManager.IsCharProxyControllerRegistered(static_cast<bhkCharProxyController*>(&arCon));
    }
}
}   // namespace f4m_141d72440

// @f4 0x141d725d0
// bhkWorld::RemovePhysicsSystem   bhkworld.cpp:2810
namespace f4m_141d725e0 {
// bhkWorld_RemovePhysicsSystem - bhkWorld::RemovePhysicsSystem (context only)

struct BSReadWriteLock {
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
};

struct hknpPhysicsSystem {
    void removeFromWorld();
};

struct hknpWorld {
    unsigned char reserved[0x6d8];
    BSReadWriteLock m_lock;
};

struct bhkWorld {
    unsigned char reserved[0x60];
    hknpWorld* m_world;
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

void bhkWorld_RemovePhysicsSystem(bhkWorld* self, hknpPhysicsSystem* system) {
    hknpWorld* world = self->m_world;
    int mode = 1;
    if (!bhkAutoWorldMark_UseEmptyMarks) {
        if (world) {
            world->m_lock.LockForWrite();
        }
    } else {
        world = 0;
        mode = 2;
    }
    hknpPhysicsSystem* sys = system;
    sys->removeFromWorld();
    if (world) {
        if (!mode) {
            world->m_lock.UnlockRead();
            return;
        }
        world->m_lock.UnlockWrite();
    }
}
}   // namespace f4m_141d725e0

// @f4 0x141d72670
// bhkWorld::CreatePhysicsSystemInstance   bhkworld.cpp:2815
namespace f4m_141d72680 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

struct Allocator
{
    virtual void Release();
    virtual void* Allocate(size_t bytes);
};

struct ThreadData
{
    void* allocatorSlots[11];
    Allocator* allocator;
};

struct WorldLock
{
    uint32_t ownerThread;
    uint32_t state;
};
struct PhysicsWorld
{
    uint8_t worldState[0x6d8];
    WorldLock lock;
};

void BSReadWriteLock_LockForWrite(WorldLock*);
void BSReadWriteLock_UnlockRead(WorldLock*);
void BSReadWriteLock_UnlockWrite(WorldLock*);

struct WorldLockScope
{
    PhysicsWorld* world;
    enum Mode { kRead, kWrite, kBypass } mode;

    void Enter(PhysicsWorld* target)
    {
        world = target;
        mode = kWrite;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (world)
                BSReadWriteLock_LockForWrite(&world->lock);
        }
        else
        {
            world = 0;
            mode = kBypass;
        }
    }

    void Leave()
    {
        if (world)
        {
            if (mode == kRead)
                BSReadWriteLock_UnlockRead(&world->lock);
            else
                BSReadWriteLock_UnlockWrite(&world->lock);
        }
    }
};

struct PhysicsSystemData;
struct PhysicsTransform;
struct PhysicsSystem
{
    const void* dispatch;
    uint32_t references;
    PhysicsSystemData* data;
    PhysicsWorld* world;
    struct IndexArray
    {
        uint32_t* entries;
        int32_t count;
        int32_t capacityAndFlags;
    };
    IndexArray bodies;
    IndexArray constraints;
};

PhysicsSystem* hknpPhysicsSystem_ctor(void* storage, PhysicsSystemData* data, PhysicsWorld* world,
    const PhysicsTransform* transform, uint32_t collisionFilter, bool activate, uint32_t options);

struct PhysicsContext
{
    uint8_t contextState[0x60];
    PhysicsWorld* world;

    PhysicsSystem* bhkWorld_CreatePhysicsSystemInstance(PhysicsSystemData* data, const PhysicsTransform* transform);
};

PhysicsSystem* PhysicsContext::bhkWorld_CreatePhysicsSystemInstance(PhysicsSystemData* data, const PhysicsTransform* transform)
{
    WorldLockScope scope;
    scope.Enter(world);
    ThreadData* thread = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* storage = thread->allocator->Allocate(sizeof(PhysicsSystem));
    PhysicsSystem* system = storage ? hknpPhysicsSystem_ctor(storage, data, world, transform, 0, false, 5) : 0;
    scope.Leave();
    return system;
}
}   // namespace f4m_141d72680

// @f4 0x141d72850
// bhkWorld::GetRandomWindActionFromPool   bhkworld.cpp:898
namespace f4m_141d72860 {
uint64_t BSRandom_UnsignedInt(uint32_t, uint64_t, uint64_t, uint64_t);

extern uint32_t bhkWorld_uiactionPoolSize;
extern uint64_t bhkWorld_WindActionPoolA;

uint64_t bhkWorld_GetRandomWindActionFromPool(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = bhkWorld_uiactionPoolSize;
    const uint64_t value2 = BSRandom_UnsignedInt(value1, arg2, arg3, arg4);
    const uint64_t value3 = bhkWorld_WindActionPoolA;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>(static_cast<uint32_t>(value2)) * 8));
    return value4;
}
}   // namespace f4m_141d72860

// @f4 0x141d729d0
// bhkWorld::SetGlobalWindActivated   bhkworld.cpp:1399
namespace f4m_141d729e0 {
extern "C" uint32_t bhkWorld_uiactionPoolSize;
extern "C" void** bhkWorld_WindActionPoolA;

extern "C" void bhkWorld_SetGlobalWindActivated(void* self, uint8_t value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (value == p[0x170]) {
        return;
    }
    p[0x170] = value;
    uint32_t count = bhkWorld_uiactionPoolSize;
    uint32_t i = 0;
    if (count == 0) {
        return;
    }
    do {
        void* entry = bhkWorld_WindActionPoolA[i];
        if (entry != nullptr) {
            *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(entry) + 0x58) = value;
            count = bhkWorld_uiactionPoolSize;
        }
        ++i;
    } while (i < count);
}
}   // namespace f4m_141d729e0

// @f4 0x141d72a20
// bhkWorld::ScaleSolverInfo   bhkworld.cpp:1193
namespace f4m_141d72a30 {
// src: PC_PDB_2019, class and lock methods
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void LockForWrite() throw();
    void UnlockRead() throw();
    void UnlockWrite() throw();

private:
    uint32_t writerThread;
    uint32_t lockCount;
};

// src: PC_PDB_2019, solver type and method; reasoned name for the step count
struct hknpSolverInfo
{
    void setTauAndDamping(float tau, float damping) throw();

    std::aligned_storage<0xb4, 4>::type solverParameters;
    uint32_t m_numSteps;
};

// src: PC_PDB_2019, class; reasoned names for the partially reconstructed layouts
class hknpWorld : public hkReferencedObject
{
public:
    std::aligned_storage<0x320, 8>::type simulationState;
    hknpSolverInfo m_solverInfo;
    std::aligned_storage<0x2f0, 8>::type worldState;
};

class hknpBSWorld : public hknpWorld
{
public:
    BSReadWriteLock worldLock;
};

class hkTaskQueue;
class hkbnpPhysicsInterface;
class bhkIWorldStepListener;

// src: PC_PDB_2019, array specialization and member layout
template <class T, class Allocator>
class BSTArray : private Allocator, public BSTArrayBase
{
};

class bhkWorld : public NiObject
{
protected:
    void ScaleSolverInfo();

private:
    hkRefPtr<hkTaskQueue> spTaskQueue;
    BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator> StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

extern const float DAT_142c97370;
extern const float DAT_142c4b1b4;
extern const float DAT_142c48d60;
extern float bhkWorld_fStepTimeS;
extern const float DAT_142c66f24;
extern const float DAT_142cc01c4;
extern const float DAT_142c5fdb0;

// src: reasoned name for the scoped physics world lock
class ScopedPhysicsWorldLock
{
public:
    enum Mode
    {
        Read,
        Write,
        Unlocked
    };

    ScopedPhysicsWorldLock(hknpBSWorld* world, Mode mode) throw() :
        world(world), mode(mode)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (world)
            {
                if (mode == Read)
                    world->worldLock.LockForRead();
                else
                    world->worldLock.LockForWrite();
            }
        }
        else
        {
            this->world = nullptr;
            this->mode = Unlocked;
        }
    }

    ~ScopedPhysicsWorldLock() throw()
    {
        if (world)
        {
            if (mode == Read)
                world->worldLock.UnlockRead();
            else
                world->worldLock.UnlockWrite();
        }
    }

private:
    hknpBSWorld* world;
    Mode mode;
};

// src: PC_PDB_2019 0x141d72a30
void bhkWorld::ScaleSolverInfo()
{
    hknpBSWorld* world = spWorldNP.val();
    ScopedPhysicsWorldLock lock(world, ScopedPhysicsWorldLock::Write);

    const float baseStep = DAT_142c97370;
    const float targetTime = DAT_142c4b1b4;
    const float damping = DAT_142c48d60;
    const uint32_t minSteps = 4;
    const float stepTime = baseStep / bhkWorld_fStepTimeS;
    const float targetSteps = targetTime / stepTime + DAT_142c66f24;
    uint32_t numSteps = static_cast<uint32_t>(targetSteps);
    if (numSteps < minSteps)
        numSteps = minSteps;

    hknpSolverInfo& solverInfo = world->m_solverInfo;
    const float simulatedTime = static_cast<float>(numSteps) * stepTime;
    const float tau = DAT_142cc01c4 / (simulatedTime * DAT_142c5fdb0);
    solverInfo.setTauAndDamping(tau, damping);
    solverInfo.m_numSteps = numSteps;
}
}   // namespace f4m_141d72a30

// @f4 0x141d72b20
// bhkWorld::ResizeClothBuffer   bhkworld.cpp:1218
namespace f4m_141d72b30 {
struct Object;
struct Result1;
struct Result3;

struct Object
{
	char pad00[0x148];
	unsigned __int64 u148;
	unsigned __int64 u150;
	unsigned int u158;
};

struct Result1
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Result3
{
	char pad00[0x58];
	unsigned __int64 u58;
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
unsigned int hclWorld_calcStepBufferSize(unsigned __int64);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void hkMemoryRouter_alignedFree(unsigned __int64, unsigned __int64);
unsigned __int64 hkMemoryRouter_alignedAlloc(unsigned __int64, unsigned int, unsigned int);

void bhkWorld_ResizeClothBuffer(Object* apThis)
{
	unsigned int r0 = hclWorld_calcStepBufferSize(apThis->u148);
	unsigned int v0 = (unsigned int)r0;
	if ((int)((unsigned int)r0) > (int)apThis->u158)
	{
	unsigned __int64 v1 = apThis->u150;
	if (v1)
	{
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	hkMemoryRouter_alignedFree(r1->u58, v1);
	}
	Result3* r3 = (Result3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	unsigned __int64 r4 = hkMemoryRouter_alignedAlloc(r3->u58, v0, 0x10);
	apThis->u158 = v0;
	apThis->u150 = r4;
	}
}
}   // namespace f4m_141d72b30

// @f4 0x141d72bd0
// bhkPickData::Reset   bhkworld.cpp:2313
namespace f4m_141d72be0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    int m80; // +0x80
    uint8_t pad84[0x4];
    int m88; // +0x88
    unsigned short m8c; // +0x8c
    uint8_t pad8e[0x2];
    unsigned int m90; // +0x90
    int m94; // +0x94
    void* m98; // +0x98
    int ma0; // +0xa0
    unsigned short ma4; // +0xa4
    uint8_t pada6[0x2];
    unsigned int ma8; // +0xa8
    int mac; // +0xac
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    uint8_t padc0[0x10];
    Object2* md0; // +0xd0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual int vf2(int);
};



void bhkPickData_Reset(Object* apArg1)
{
    apArg1->m80 = 0x7f7fffee;
    (&apArg1->mb8)[0] = 0;
    apArg1->m60 = _mm_setzero_ps();
    apArg1->m70 = _mm_setzero_ps();
    (&apArg1->m88)[0] = 0x7fffffff;
    apArg1->m90 = 0xffffffff;
    apArg1->m8c = 0xffff;
    apArg1->m94 = 0;
    apArg1->m98 = 0;
    apArg1->ma0 = 0x7fffffff;
    apArg1->ma8 = 0xffffffff;
    apArg1->ma4 = 0xffff;
    apArg1->mac = 0;
    apArg1->mb0 = 0;
    if (apArg1->md0 != 0)
    {
        apArg1->md0->vf2(0); return;
    }
}
}   // namespace f4m_141d72be0

// @f4 0x141d72c60
// bhkPickData::GetBody   bhkworld.cpp:2220
namespace f4m_141d72c70 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpAutoReadAccess
{
public:
    explicit hknpAutoReadAccess(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
    ~hknpAutoReadAccess() { check->releaseReadAccess(); }
    hknpThreadSafetyCheck* check;
};

class hknpBody { public: uint8_t data[0x90]; };

class hknpBSWorld
{
public:
    uint8_t pad00[0x20];
    hknpBody* m_bodies;                      // 0x20
    uint8_t pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_check;           // 0x690
};

class bhkPickData
{
public:
    const hknpBody* GetBody() const;

    uint8_t npCastQuery[0xa0];
    int bodyId;                              // 0xa0
    uint8_t pad[0x1c];
    hknpBSWorld* spCastWorld;          // 0xc0
};

// src: PC_PDB_2019 0x141d72c70
const hknpBody* bhkPickData::GetBody() const
{
    const hknpBody* body = 0;
    hknpBSWorld* world = spCastWorld;
    if (world) {
        int id = bodyId;
        if (id != 0x7fffffff) {
            hknpAutoReadAccess access(&world->m_check);
            body = &world->m_bodies[id];
        }
    }
    return body;
}
}   // namespace f4m_141d72c70

// @f4 0x141d72d00
// bhkPickData::GetNiAVObject   bhkworld.cpp:2215
namespace f4m_141d72d10 {
uint64_t bhkUtilFunctions_GetAVObjectFromBodyID(uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t bhkPickData_GetNiAVObject(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xbc);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc0);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xa0);
            return bhkUtilFunctions_GetAVObjectFromBodyID(value2, value3, arg3, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_141d72d10

// @f4 0x141d72d30
// bhkPickData::GetNiAVObject   bhkworld.cpp:2256
namespace f4m_141d72d40 {
class NiAVObject;

struct hknpBodyId
{
    int m_serialAndIndex;
};

class hknpBody
{
public:
    unsigned char pad00[0x40];
    unsigned int m_flags;
    unsigned char pad44[0x4c];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld
{
public:
    unsigned char pad00[0x20];
    hknpBody* m_bodies;
    unsigned int m_bodiesSize;
    unsigned int m_bodiesCapacityAndFlags;
    unsigned char pad30[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[aBodyId.m_serialAndIndex];
    }
};

class hknpBSWorld : public hknpWorld
{
};

struct hknpRayCastQueryResult
{
    unsigned char pad00[0x40];
    hknpBodyId m_bodyId;
    unsigned char pad44[0x1c];
};

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x10];
    NiAVObject* m_pkSceneObject;

    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
};

class bhkPickData
{
public:
    unsigned char pad00[0xc0];
    const hknpBSWorld* spCastWorld;

    NiAVObject* GetNiAVObject(const hknpRayCastQueryResult& arResult) const;
};

// src: PC_PDB_2019 0x141d72d40
NiAVObject* bhkPickData::GetNiAVObject(const hknpRayCastQueryResult& arResult) const
{
    NiAVObject* pResult = 0;
    if (spCastWorld)
    {
        unsigned int bValid;
        {
            const hknpBSWorld* pWorld = spCastWorld;
            hknpBodyId bodyId = arResult.m_bodyId;
            hknpWorld::ReadGuard g(&pWorld->m_threadSafetyCheck);
            bValid = bodyId.m_serialAndIndex != 0x7fffffff
                && static_cast<unsigned int>(bodyId.m_serialAndIndex) < (pWorld->m_bodiesCapacityAndFlags & 0x3fffffff)
                && (pWorld->m_bodies[bodyId.m_serialAndIndex].m_flags & 3) != 0;
        }
        if (bValid)
        {
            const hknpBody& body = spCastWorld->getBody(arResult.m_bodyId);
            bhkNPCollisionObject* pCol = bhkNPCollisionObject::Getbhk(body);
            if (pCol)
                pResult = pCol->m_pkSceneObject;
        }
    }
    return pResult;
}
}   // namespace f4m_141d72d40

// @f4 0x141d72e30
// bhkPickData::GetAllCollectorRayHitSize   bhkworld.cpp:2246
namespace f4m_141d72e40 {
class Target_141d72e40 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void* Slot05();
};

struct Object_141d72e40 {
    char unk00[0xd0];
    Target_141d72e40* target;  // d0
    int disabled;              // d8
};

// src: reasoned; slot 5 of the target unless disabled (then null). Name unknown.
void* bhkPickData_GetAllCollectorRayHitSize(const Object_141d72e40* object)
{
    if (object->disabled == 0) {
        return object->target->Slot05();
    }
    return 0;
}
}   // namespace f4m_141d72e40

// @f4 0x141d72e50
// bhkPickData::GetAllCollectorRayHitAt   bhkworld.cpp:2298
namespace f4m_141d72e60 {
struct hknpBodyIdDiscriminant;
struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpCollisionQueryType {
    enum Enum : int;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hkUint32 m_shapeKey;
        hkUint32 m_collisionFilterInfo;
        hkUlong m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkUint32 m_hitFlags;
};

struct hknpRayCastQueryResult : hknpCollisionResult {};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {};

class bhkPickData {
public:
    bool GetAllCollectorRayHitAt(unsigned int index, hknpRayCastQueryResult& hit) const;

private:
    enum CollectorType { ALL_HITS };

    unsigned char m_queryState[0xd0];
    hknpAllHitsCollector* m_allHitsCollector;
    CollectorType m_collectorType;
};

// src: PC_PDB_2019 0x141d72e60
bool bhkPickData::GetAllCollectorRayHitAt(unsigned int index, hknpRayCastQueryResult& hit) const
{
    bool found = false;
    if (m_collectorType == ALL_HITS && m_allHitsCollector &&
        m_allHitsCollector->getNumHits() > static_cast<int>(index)) {
        found = true;
        static_cast<hknpCollisionResult&>(hit) = m_allHitsCollector->getHits()[index];
    }
    return found;
}
}   // namespace f4m_141d72e60

// @f4 0x141d72f50
// bhkPickData::SortAllCollectorHits   bhkworld.cpp:2238
namespace f4m_141d72f60 {
void hknpAllHitsCollector_sortHits(void* target);

struct Object_141d72f60 {
    char unk00[0xd0];
    void* target;   // d0
    int disabled;   // d8
};

// src: reasoned; hknpAllHitsCollector_sortHits on the target unless disabled. Name unknown.
void bhkPickData_SortAllCollectorHits(const Object_141d72f60* object)
{
    if (object->disabled == 0) {
        hknpAllHitsCollector_sortHits(object->target);
    }
}
}   // namespace f4m_141d72f60

// @f4 0x141d72f70
// bhkPickData::AddAllCollectorRayHit   bhkworld.cpp:2307
namespace f4m_141d72f80 {
class Target_141d72f80 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
};

struct Object_141d72f80 {
    char unk00[0xd0];
    Target_141d72f80* target;  // d0
    int disabled;              // d8
};

// src: reasoned; slot 3 of the target unless disabled or missing. Name unknown.
void bhkPickData_AddAllCollectorRayHit(const Object_141d72f80* object)
{
    if (object->disabled == 0) {
        Target_141d72f80* target = object->target;
        if (target) {
            target->Slot03();
        }
    }
}
}   // namespace f4m_141d72f80

// @f4 0x141d72fa0
// bhkPickData::SetHitFraction   bhkworld.cpp:2228
namespace f4m_141d72fb0 {
float bhkPickData_SetHitFraction(uint64_t arg1, float arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x3c);
    *reinterpret_cast<float*>(arg1 + 0x80) = (value1 * arg2);
    return (value1 * arg2);
}
}   // namespace f4m_141d72fb0

// @f4 0x141d72fc0
// bhkPickData::HasHit   bhkworld.cpp:2269
namespace f4m_141d72fd0 {
// bhkPickData_HasHit: whether the 32-bit value at +0xBC is not zero.
// src: reasoned (name unknown)
struct Object_141d72fd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint32_t unkB8;  // B8
    uint32_t value;  // BC

    bool bhkPickData_HasHit();
};

bool Object_141d72fd0::bhkPickData_HasHit()
{
    return value != 0;
}
}   // namespace f4m_141d72fd0

// @f4 0x141d72fe0
// bhkPickData::GetHitFraction   bhkworld.cpp:2274
namespace f4m_141d72ff0 {
extern "C" __m128 hkMath_hkSse_floatTwo;

struct QuaternionSource
{
    uint8_t unknown000[0x30];
    __m128 components;
    uint8_t unknown040[0x40];
    float scalar;
};

extern "C" __m128 bhkPickData_GetHitFraction(QuaternionSource* object)
{
    float scalar = object->scalar;
    __m128 components = object->components;
    __m128 scalarVector = _mm_load_ss(&scalar);
    __m128 zero = _mm_setzero_ps();
    __m128 wComponent = _mm_shuffle_ps(components, components, 0xff);
    scalarVector = _mm_shuffle_ps(scalarVector, scalarVector, 0);
    __m128 reciprocal = _mm_rcp_ps(wComponent);
    __m128 zeroMask = _mm_cmpeq_ps(wComponent, zero);
    __m128 product = _mm_mul_ps(reciprocal, wComponent);
    __m128 result = _mm_sub_ps(hkMath_hkSse_floatTwo, product);
    result = _mm_mul_ps(result, reciprocal);
    result = _mm_mul_ps(result, scalarVector);
    return _mm_andnot_ps(zeroMask, result);
}
}   // namespace f4m_141d72ff0

// @f4 0x141d73030
// bhkPickData::GetHitFraction   bhkworld.cpp:2278
namespace f4m_141d73040 {
extern "C" __m128 hkMath_hkSse_floatTwo;

struct Source
{
    uint8_t unknown000[0x20];
    float numerator;
};

struct Object
{
    uint8_t unknown000[0x30];
    __m128 denominator;
};

__m128 bhkPickData_GetHitFraction_2(Object* object, Source* source)
{
    float numerator = source->numerator;
    __m128 denominator = object->denominator;
    __m128 numeratorVector = _mm_load_ss(&numerator);
    __m128 zero = _mm_setzero_ps();
    denominator = _mm_shuffle_ps(denominator, denominator, 0xff);
    numeratorVector = _mm_shuffle_ps(numeratorVector, numeratorVector, 0);
    __m128 denominatorForMask = denominator;
    __m128 reciprocal = _mm_rcp_ps(denominator);
    __m128 isZero = _mm_cmpeq_ps(denominatorForMask, zero);
    __m128 product = _mm_mul_ps(reciprocal, denominator);
    __m128 refined = _mm_sub_ps(hkMath_hkSse_floatTwo, product);
    refined = _mm_mul_ps(refined, reciprocal);
    refined = _mm_mul_ps(refined, numeratorVector);
    return _mm_andnot_ps(isZero, refined);
}
}   // namespace f4m_141d73040

// @f4 0x141d73080
// bhkPickData::IsHitTriggerVolume   bhkworld.cpp:2282
namespace f4m_141d73090 {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpMaterial
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned char m_triggerType;
    unsigned char unk11;
    unsigned short unk12;
    unsigned int unk14;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
};

struct hknpMaterialPalette
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    hknpMaterial* m_entries;
};

class hknpWorld
{
public:
    Block64 blk000;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    unsigned long long unk5c0;
    hknpMaterialPalette* m_materialPalette;
    unsigned long long unk5d0;
    unsigned long long unk5d8;
    unsigned long long unk5e0;
    unsigned long long unk5e8;
    unsigned long long unk5f0;
    unsigned long long unk5f8;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpMaterialPalette* getMaterialPalette() const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_materialPalette;
    }
};

class hknpBSWorld : public hknpWorld
{
};

struct hknpRayCastQueryResult
{
    Block64 blk00;
    unsigned int unk40;
    struct hknpMaterialId { unsigned short v; bool isValid() const { return v != 0xffff; } } m_materialId;
    unsigned short unk46;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
};

class bhkPickData
{
public:
    bool IsHitTriggerVolume(const hknpRayCastQueryResult& arResult) const;

    Block64 blk00;
    Block64 blk40;
    Block64 blk80;
    const hknpBSWorld* spCastWorld;
};

// src: PC_PDB_2019 0x141d73090
bool bhkPickData::IsHitTriggerVolume(const hknpRayCastQueryResult& arResult) const
{
    bool bResult = false;
    if (spCastWorld)
    {
        hknpRayCastQueryResult::hknpMaterialId matId = arResult.m_materialId;
        if (matId.isValid())
        {
            bResult = spCastWorld->getMaterialPalette()->m_entries[matId.v].m_triggerType != 0;
        }
    }
    return bResult;
}
}   // namespace f4m_141d73090

// @f4 0x141d73110
// bhkPickData::IsMotionDynamic   bhkworld.cpp:2290
namespace f4m_141d73120 {
struct hknpRayCastQueryResult {
    char pad00[0x40];
    int32_t index;
};

struct hknpThreadSafetyCheck {
    char pad00[0x690];
};

struct hknpMotion {
    char pad00[0x40];
    uint32_t flags;
};

struct hknpBSWorld {
    char pad00[0x20];
    hknpMotion* motions;
    char pad28[0x668];
    hknpThreadSafetyCheck threadSafetyCheck;
};

class bhkPickData {
public:
    char pad00[0xc0];
    hknpBSWorld* spCastWorld;
    bool IsMotionDynamic(hknpRayCastQueryResult const& arResult) const;
};

void hknpThreadSafetyCheck_acquireReadAccess(void* check);
void hknpThreadSafetyCheck_releaseReadAccess(void* check);

// src: PC_PDB_2019 0x141d73120
bool bhkPickData::IsMotionDynamic(hknpRayCastQueryResult const& arResult) const
{
    hknpBSWorld* world = spCastWorld;
    bool result = false;
    if (world) {
        int64_t motionIndex = arResult.index;
        void* check = (uint8_t*)world + 0x690;
        hknpThreadSafetyCheck_acquireReadAccess(check);
        int64_t offset = motionIndex + motionIndex * 8;
        offset <<= 4;
        hknpMotion* motion = (hknpMotion*)((uint8_t*)world->motions + offset);
        hknpThreadSafetyCheck_releaseReadAccess(check);
        result = (uint8_t)(motion->flags >> 1) & 1;
    }
    return result;
}
}   // namespace f4m_141d73120

// @f4 0x141d73180
// `anonymous namespace'::onBodyBufferFullSignal   bhkworld.cpp:183
namespace f4m_141d73190 {
// The record the query runs against.  src: reasoned name
struct QueryRecord
{
    char pad0[0x58];
    int m_iField58;  // +0x58
};

// Runs the query for the record.  src: reasoned name
void hknpBodyManager_relocateBodyBuffer(QueryRecord* aRecord, int* aOut, unsigned int aFlags, int aLimit);

// Starts the query for the record with the raised limit.  src: reasoned name
void onBodyBufferFullSignal_f(void* aUnused, QueryRecord* aRecord)
{
    int out;
    hknpBodyManager_relocateBodyBuffer(aRecord, &out, 0, aRecord->m_iField58 + 0x1000);
}
}   // namespace f4m_141d73190

// @f4 0x141d731b0
// `anonymous namespace'::onMotionBufferFullSignal   bhkworld.cpp:192
namespace f4m_141d731c0 {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x24];
	unsigned int u24;
};

struct Local10
{
	char pad00[0x8];
};

void hknpMotionManager_relocateMotionBuffer(Arg1*, void*, unsigned int, unsigned int);

void onMotionBufferFullSignal_f(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	hknpMotionManager_relocateMotionBuffer(apArg1, &kLocal10, 0, apArg1->u24 + 0x1000);
}
}   // namespace f4m_141d731c0

// @f4 0x141d731e0
// `anonymous namespace'::onConstarintBufferFullSignal   bhkworld.cpp:201
namespace f4m_141d731f0 {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x20];
	unsigned int u20;
};

struct Local10
{
	char pad00[0x8];
};

void hknpConstraintManager_relocateConstraintBuffer(Arg1*, void*, unsigned int, unsigned int);

void onConstarintBufferFullSignal_f(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	hknpConstraintManager_relocateConstraintBuffer(apArg1, &kLocal10, 0, apArg1->u20 + 0x1000);
}
}   // namespace f4m_141d731f0

// @f4 0x141d73210
// `anonymous namespace'::onBreakableConstraintForceExceeded   bhkworld.cpp:210
namespace f4m_141d73220 {
struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned, 0x7fffffff, hknpConstraintIdDiscriminant> ConstraintHandle;
class hknpWorld { public: void disableConstraint(ConstraintHandle); };
struct ConstraintEntry { unsigned char unknown[8]; ConstraintHandle id; };

void onBreakableConstraintForceExceeded_f(hknpWorld** world, const ConstraintEntry* entry)
{
    (*world)->disableConstraint(entry->id);
}
}   // namespace f4m_141d73220

// @f4 0x141d73230
// `anonymous namespace'::ProcessTaskScheduleFn   bhkworld.cpp:469
namespace f4m_141d73240 {
// Same code as 0x14019c020 (matched). Original name unknown.
void bhkTaskSchedule_Process();

void ProcessTaskScheduleFn_f(void)
{
    bhkTaskSchedule_Process();
    return;
}
}   // namespace f4m_141d73240

// @f4 0x141d73240
// BSClothJobs::KillSDM   bhkworld.cpp:540
namespace f4m_141d73250 {
// src: PC_PDB_2019 0x141d73250
// void BSClothJobs::KillSDM()
// Original source file: BSHavok/bhkWorld.cpp

// The cloth system object: a vtable pointer at [0], the kill routine at slot 4.
class BSClothSystem
{
public:
	virtual void Function0();
	virtual void Function1();
	virtual void Function2();
	virtual void Function3();
	virtual void Kill(void* pJobData, unsigned int uiCount);
};

extern char         hkContainerHeapAllocator_s_alloc;
extern void*        BSClothJobs_ClothJobA;
extern int          DAT_143851fa8;
extern int          DAT_143851fac;

namespace BSClothJobs
{
	struct JobFlags
	{
		unsigned int uiCount : 30;
		unsigned int uiKill  : 2;
	};

	void KillSDM();
}

void BSClothJobs::KillSDM()
{
	int iFlags = DAT_143851fac;
	DAT_143851fa8 = 0;
	if (iFlags >= 0) {
		((BSClothSystem*)&hkContainerHeapAllocator_s_alloc)->Kill(BSClothJobs_ClothJobA, (iFlags & 0x3fffffff) * 64);
	}
	BSClothJobs_ClothJobA = 0;
	DAT_143851fac = (int)0x80000000;
}
}   // namespace f4m_141d73250

// @f4 0x141d739c0
// bhkSystemFree   bhkworld.cpp:955
namespace f4m_141d739d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkSystemFree(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141d739d0

// @f4 0x141d73f20
// <lambda_d08994a9741b0b3ea81a443f0002dc4f>::operator()   bhkworld.cpp:2051
namespace f4m_141d73f30 {
struct RefCounted_141d73f30 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
    void* owner;
};

struct Object_141d73f30 {
    uint8_t unk00[0x100];
    RefCounted_141d73f30* ptr;
};

typedef void (*FUN_VTABLE_DTOR_141d73f30)(void*);
typedef void (*FUN_VTABLE_DETACH_141d73f30)(void*, void*);

extern "C" int32_t lambda_d08994a9_op_call(Object_141d73f30* self, Object_141d73f30* param)
{
    RefCounted_141d73f30* obj = param->ptr;
    if (obj != nullptr) {
        param->ptr = nullptr;
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR_141d73f30 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_141d73f30>(obj->vtable[1]);
            dtor(obj);
        }
    }
    RefCounted_141d73f30* obj2 = param->ptr;
    if (obj2 != nullptr && obj2->owner != param) {
        FUN_VTABLE_DETACH_141d73f30 detach =
            reinterpret_cast<FUN_VTABLE_DETACH_141d73f30>(
                reinterpret_cast<void**>(obj2->vtable)[0x140 / 8]);
        detach(obj2, param);
    }
    return 0;
}
}   // namespace f4m_141d73f30

// @f4 0x141d73f80
// <lambda_d08994a9741b0b3ea81a443f0002dc4f>::<helper_func_cdecl>   bhkworld.cpp:2054
namespace f4m_141d73f90 {
struct Cls_141d73f90;

struct RefCounted_141d73f90 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140(Cls_141d73f90* obj);

    volatile long refCount;
    uint32_t unk0c;
    Cls_141d73f90* owner;
};

struct Cls_141d73f90 {
    uint8_t unk00[0x100];
    RefCounted_141d73f90* ptr100;
};

extern "C" uint32_t lambda_d08994a9(Cls_141d73f90* self)
{
    RefCounted_141d73f90* p = self->ptr100;
    if (p != nullptr) {
        self->ptr100 = nullptr;
        if (_InterlockedDecrement(&p->refCount) == 0) {
            p->Unk08();
        }
    }
    RefCounted_141d73f90* q = self->ptr100;
    if (q != nullptr && q->owner != self) {
        q->Unk140(self);
    }
    return 0;
}
}   // namespace f4m_141d73f90

// @f4 0x141d74000
// <lambda_6efd7864b5cb1c160e98f310993cd3bf>::operator()   bhkworld.cpp:2855
namespace f4m_141d74010 {
struct hknpBodyId
{
    uint32_t m_serialAndIndex;

    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    int32_t getIndex() const { return static_cast<int32_t>(m_serialAndIndex); }
};

struct hknpThreadSafetyCheck
{
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadAccess
    {
        hknpThreadSafetyCheck& m_check;
        ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }
    };
};

struct hknpBody
{
    uint64_t unk00[8];
    uint8_t m_flags;
    uint8_t unk41[0x4f];
};

struct hknpWorld
{
    enum RebuildCachesMode
    {
        kRebuildNone = 0
    };

    uint64_t unk00[4];
    hknpBody* m_bodies;
    uint32_t m_bodySize;
    uint32_t m_bodyCapacityAndFlags;
    uint8_t unk30[0x660];
    hknpThreadSafetyCheck m_threadSafety;

    void activateBody(hknpBodyId bodyId);

    int isBodyValid(hknpBodyId bodyId)
    {
        hknpThreadSafetyCheck::ReadAccess guard(m_threadSafety);
        return bodyId.isValid()
            && static_cast<uint32_t>(bodyId.getIndex()) < (m_bodyCapacityAndFlags & 0x3fffffff)
            && (m_bodies[bodyId.getIndex()].m_flags & 3) != 0;
    }
};

struct ActivateBody
{
    hknpWorld* world;
    int lambda_6efd7864_op_call(hknpBodyId aBodyId) const;
};

// src: PC_PDB_2019 0x141d74010
int ActivateBody::lambda_6efd7864_op_call(hknpBodyId aBodyId) const
{
    if (world->isBodyValid(aBodyId))
        world->activateBody(aBodyId);
    return 1;
}
}   // namespace f4m_141d74010

// @f4 0x141d740a0
// DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand::executeCommand   bhkworld.cpp:2980
namespace f4m_141d740b0 {
class hknpWorld;
class hkcdVertex;
class hkAabb;
struct hknpShapeType { enum Enum : int; };

template <class T> class hkSignal1 {
public:
    void fire(T flags);
};

class hknpShapeSignals {
public:
    hkSignal1<hkUint8> m_shapeMutated;
};

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode : int;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();

    hkUint32 shapeProperties;
    hkReal m_convexRadius;
    hkUint8 remainingShapeData[0x18];
};

template <class T> struct hkRelArray {
    hkUint16 m_size;
    hkUint16 m_offset;

    const T* begin() const {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpConvexShape : public hknpShape {
public:
    hkRelArray<hkcdVertex> m_vertices;
};

class hknpScaledConvexShape : public hknpShape {
public:
    const hknpConvexShape* m_childShape;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

class hknpShapeUtil {
public:
    static void calcScalingParameters(hknpShapeType::Enum, const hkcdVertex* __restrict, int,
        hknpShape::ScaleMode, hkVector4f* __restrict, float* __restrict, hkVector4f* __restrict);
};

struct hknpApiCommand { hkUint8 commandHeader[0x10]; };
namespace DeferredPhysicsWorld {
    struct hknpBSScaleConvexShapeCommand : hknpApiCommand {
        hkVector4f m_scale;
        hkRefPtr<hknpScaledConvexShape> spScaledConvexShape;
        hknpShape::ScaleMode m_scaleMode;
        void executeCommand(hknpWorld*) const;
    };
}

// src: PC_PDB_2019 0x141d740b0
void DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand::executeCommand(hknpWorld*) const {
    hknpScaledConvexShape& shape = *spScaledConvexShape.val();
    const hknpConvexShape& child = *shape.m_childShape;
    // Q14: Bind the in/out radius and snapshot the mode before copying the scale.
    hkReal& radius = shape.m_convexRadius;
    const hknpShape::ScaleMode mode = m_scaleMode;

    shape.m_scale = m_scale;
    radius = child.m_convexRadius;
    hknpShapeUtil::calcScalingParameters(child.getType(), child.m_vertices.begin(),
        child.m_vertices.m_size, mode, &shape.m_scale, &radius, &shape.m_translation);

    hkVector4f scaleX;
    scaleX.setBroadcast<0>(shape.m_scale);
    shape.m_scale.setInt24W(scaleX.equal(shape.m_scale).allAreSet<hkVector4ComparisonMask::MASK_XYZ>());

    if (shape.getMutationSignals())
        shape.getMutationSignals()->m_shapeMutated.fire(3);
}
}   // namespace f4m_141d740b0

// @f4 0x141d746d0
// <lambda_dfcf8f7c4caefce714415872774ce214>::operator()   bhkworld.cpp:3104
namespace f4m_141d746e0 {
// Reader/writer lock: the writing thread and the lock count.  src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lockValue;
};

// BSReadWriteLock::LockWrite (named after its bound neighbours TryLockWrite/UnlockWrite).
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

// Visitor step: takes the write lock that sits at offset 0x6D8 of the visited object, and asks to keep going.
uint32_t lambda_dfcf8f7c_op_call(void* visitor, char* object)
{
    BSReadWriteLock_LockForWrite(reinterpret_cast<BSReadWriteLock*>(object + 0x6d8));
    return 1;
}
}   // namespace f4m_141d746e0

// @f4 0x141d746f0
// <lambda_dfcf8f7c4caefce714415872774ce214>::<helper_func_cdecl>   bhkworld.cpp:3104
namespace f4m_141d74700 {
struct Member6d8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x6d8];
	Member6d8 k6d8;
};
void BSReadWriteLock_LockForWrite(void* apThis);

int lambda_dfcf8f7c(Object* apThis)
{
	BSReadWriteLock_LockForWrite(&apThis->k6d8);
	return 1;
}
}   // namespace f4m_141d74700

// @f4 0x141d74720
// <lambda_7f50d2d3ba789759cae9318b2c922824>::operator()   bhkworld.cpp:3152
namespace f4m_141d74730 {
class BSReadWriteLock
{
public:
    void UnlockWrite();
};

union ReferenceWord
{
    long raw;
    struct
    {
        uint32_t count : 16;
        uint32_t memSize : 16;
    } bits;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThisReferencedObject();

    union
    {
        long memSizeAndRefCount;
        struct
        {
            uint16_t refCount;
            uint16_t memSize;
        } halves;
    };

    void RemoveReference()
    {
        if (halves.memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = memSizeAndRefCount;
                ReferenceWord word;
                word.raw = oldValue;
                word.bits.count = word.bits.count - 1;
                newValue = word.raw;
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0)
                DeleteThisReferencedObject();
        }
    }
};

class LockedWorld : public hkReferencedObject
{
public:
    BSReadWriteLock& GetLock() { return *reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<uint8_t*>(this) + 0x6d8); }
};

struct WorldUnlocker
{
    int lambda_7f50d2d3_op_call(LockedWorld* world);
};

int WorldUnlocker::lambda_7f50d2d3_op_call(LockedWorld* world)
{
    world->GetLock().UnlockWrite();
    world->RemoveReference();
    return 1;
}
}   // namespace f4m_141d74730

// @f4 0x141d74780
// <lambda_7f50d2d3ba789759cae9318b2c922824>::<helper_func_cdecl>   bhkworld.cpp:3152
namespace f4m_141d74790 {
struct BSReadWriteLock
{
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

class Shared_141d74790
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

class Owner_141d74790 : public Shared_141d74790
{
public:
    char pad[0x6d8 - 0x10];
    BSReadWriteLock lock;           // 0x6d8

    int lambda_7f50d2d3() throw();
};

int Owner_141d74790::lambda_7f50d2d3() throw()
{
    lock.UnlockWrite();
    Release();
    return 1;
}
}   // namespace f4m_141d74790

// @f4 0x141d749f0
// BSCRC32::CRC<hknpBSWorld *>   bscrc32.h:107
namespace f4m_141d74a00 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141d74a00

// @f4 0x141d74a10
// BSCRC32::CRC<hknpBSWorld *>   bscrc32.h:96
namespace f4m_141d74a20 {
void BSCRC32_GenerateCRC_2(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_2(&value, *source, scale);
    return value;
}
}   // namespace f4m_141d74a20

// @f4 0x141d74a30
// Find<bhkIWorldStepListener *,ArrayEqualFunctor<bhkIWorldStepListener *,bhkIWorldStepListener *>,BSTArrayHeapAllocator,bhkIWorldStepListener *>   bstarrayalg.h:197
namespace f4m_141d74a40 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141d74a40

// @f4 0x141d74a80
// Find<bhkIWorldStepListener *,BSTArrayHeapAllocator,bhkIWorldStepListener *>   bstarrayalg.h:220
namespace f4m_141d74a90 {
// A qword array with its element count. The element data pointer is at offset 0
// and the count at offset 0x10; the layout follows from the search's accesses.
struct QwordArray {
    uint64_t* data;    // +0x00
    uint64_t unk08;    // +0x08
    uint32_t count;    // +0x10
};

// Returns the index of the first element equal to *value, or -1 if absent.
int Find_2(QwordArray* array, uint64_t* value) {
    int found = -1;
    uint32_t i = 0;
    while (i < array->count && found == -1) {
        if (array->data[i] == *value) {
            found = static_cast<int>(i);
        }
        ++i;
    }
    return found;
}
}   // namespace f4m_141d74a90

// @f4 0x141d74ad0
// BSTSetBase<BSTSetTraits<hknpBodyId,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_6efd7864b5cb1c160e98f310993cd3bf> >   bstset.h:102
namespace f4m_141d74ae0 {
void BSTScatterTableBase_ForEachImpl(void* self, void** value);

void BSTSetBase_ForEach(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_141d74ae0

// @f4 0x141d74af0
// BSTSetBase<BSTSetTraits<hknpBSWorld *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_7f50d2d3ba789759cae9318b2c922824> >   bstset.h:102
namespace f4m_141d74b00 {
void BSTScatterTableBase_ForEachImpl_2(void* self, void** value);

void BSTSetBase_ForEach_2(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_2((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_141d74b00

// @f4 0x141d74b10
// BSTSetBase<BSTSetTraits<hknpBSWorld *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_dfcf8f7c4caefce714415872774ce214> >   bstset.h:102
namespace f4m_141d74b20 {
extern "C" void BSReadWriteLock_LockForWrite(void* sub);
struct _141d74b20_Entry {
    uint8_t* key;
    _141d74b20_Entry* next;
};

struct _141d74b20_Iter {
    _141d74b20_Entry* cur;
    _141d74b20_Entry* end;

    _141d74b20_Iter(_141d74b20_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _141d74b20_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _141d74b20_Entry* entries;

    _141d74b20_Iter Begin() const {
        return _141d74b20_Iter(entries, cap);
    }

    _141d74b20_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x141d74b20
void _141d74b20_TraverseEntries(_141d74b20_Table* table) {
    _141d74b20_Iter it = table->Begin();
    _141d74b20_Entry* end = table->End();
    while (it.cur != end) {
        BSReadWriteLock_LockForWrite(it.cur->key + 0x6d8);
        it.Advance();
    }
}
}   // namespace f4m_141d74b20

// @f4 0x141d74bb0
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1505
namespace f4m_141d74bc0 {
struct hknpBodyId { int m_value; };
struct ScatterEntry { hknpBodyId value; int reserved; uint64_t key; };
struct ScatterTable {
    char reserved0[4];
    uint32_t entryCount;
    char reserved1[0x20 - 8];
    ScatterEntry* pTable;
};
// src: Havok Content Tools 2012.1.0
struct hknpThreadSafetyCheck {
    void acquireReadAccess();  // 0x1414b2500
    void releaseReadAccess();  // 0x1414b2640
};
// src: Havok Content Tools 2012.1.0
struct hknpBody { char reserved0[0x40]; uint8_t flags; char reserved1[0x90 - 0x41]; };
// src: Havok Content Tools 2012.1.0
struct hknpWorld {
    char reserved0[0x20];
    hknpBody* bodies;
    char reserved1[4];
    uint32_t numBodies;
    char reserved2[0x690 - 0x30];
    hknpThreadSafetyCheck threadSafetyCheck;
    void activateBody(hknpBodyId id);  // 0x1414c08d0
};
struct ForEachFunctor { hknpWorld** world; };
struct CheckPtr { hknpThreadSafetyCheck* p; };

// src: PC_PDB_2019 0x141d74bc0
void BSTScatterTableBase_ForEachImpl(const ScatterTable* table, const ForEachFunctor& functor)
{
    ScatterEntry* const base = table->pTable;
    ScatterEntry* entry = 0;
    ScatterEntry* end = 0;
    if (base) {
        end = base + table->entryCount;
        entry = base;
        while (entry < end ? entry->key == 0 : false)
            ++entry;
    }
    ScatterEntry* loopEnd;
    if (table->pTable)
        loopEnd = base + table->entryCount;
    else
        loopEnd = 0;
    if (entry == loopEnd)
        return;

    do {
        hknpWorld** captured = functor.world;
        hknpBodyId id = entry->value;
        hknpWorld* world = *captured;
        CheckPtr check = {&world->threadSafetyCheck};
        check.p->acquireReadAccess();

        int activate;
        if (id.m_value != 0x7fffffff &&
            static_cast<uint32_t>(id.m_value) < (world->numBodies & 0x3fffffffu) &&
            (world->bodies[id.m_value].flags & 3))
            activate = true;
        else
            activate = false;

        check.p->releaseReadAccess();
        if (activate)
            (*captured)->activateBody(id);

        do {
            ++entry;
        } while (entry < end && entry->key == 0);
    } while (entry != loopEnd);
}
}   // namespace f4m_141d74bc0

// @f4 0x141d74cc0
// BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld   bstscattertable.h:1505
namespace f4m_141d74cd0 {
// src: PC_PDB_2019 0x141d74cd0

// The game's reader/writer lock; only its unlock is called here.
class BSReadWriteLock
{
public:
	void UnlockWrite();

	long writerThread;  // 00
	long lockCount;     // 04
};

// The Havok world of the game: a reference-counted object that carries a lock at +0x6d8.
class hknpBSWorld_141d74cd0 : public hkReferencedObject
{
public:
	uint64_t unk010;
	uint64_t unk018;
	uint64_t unk020;
	uint64_t unk028;
	uint64_t unk030;
	uint64_t unk038;
	uint64_t unk040;
	uint64_t unk048;
	uint64_t unk050;
	uint64_t unk058;
	uint64_t unk060;
	uint64_t unk068;
	uint64_t unk070;
	uint64_t unk078;
	uint64_t unk080;
	uint64_t unk088;
	uint64_t unk090;
	uint64_t unk098;
	uint64_t unk0a0;
	uint64_t unk0a8;
	uint64_t unk0b0;
	uint64_t unk0b8;
	uint64_t unk0c0;
	uint64_t unk0c8;
	uint64_t unk0d0;
	uint64_t unk0d8;
	uint64_t unk0e0;
	uint64_t unk0e8;
	uint64_t unk0f0;
	uint64_t unk0f8;
	uint64_t unk100;
	uint64_t unk108;
	uint64_t unk110;
	uint64_t unk118;
	uint64_t unk120;
	uint64_t unk128;
	uint64_t unk130;
	uint64_t unk138;
	uint64_t unk140;
	uint64_t unk148;
	uint64_t unk150;
	uint64_t unk158;
	uint64_t unk160;
	uint64_t unk168;
	uint64_t unk170;
	uint64_t unk178;
	uint64_t unk180;
	uint64_t unk188;
	uint64_t unk190;
	uint64_t unk198;
	uint64_t unk1a0;
	uint64_t unk1a8;
	uint64_t unk1b0;
	uint64_t unk1b8;
	uint64_t unk1c0;
	uint64_t unk1c8;
	uint64_t unk1d0;
	uint64_t unk1d8;
	uint64_t unk1e0;
	uint64_t unk1e8;
	uint64_t unk1f0;
	uint64_t unk1f8;
	uint64_t unk200;
	uint64_t unk208;
	uint64_t unk210;
	uint64_t unk218;
	uint64_t unk220;
	uint64_t unk228;
	uint64_t unk230;
	uint64_t unk238;
	uint64_t unk240;
	uint64_t unk248;
	uint64_t unk250;
	uint64_t unk258;
	uint64_t unk260;
	uint64_t unk268;
	uint64_t unk270;
	uint64_t unk278;
	uint64_t unk280;
	uint64_t unk288;
	uint64_t unk290;
	uint64_t unk298;
	uint64_t unk2a0;
	uint64_t unk2a8;
	uint64_t unk2b0;
	uint64_t unk2b8;
	uint64_t unk2c0;
	uint64_t unk2c8;
	uint64_t unk2d0;
	uint64_t unk2d8;
	uint64_t unk2e0;
	uint64_t unk2e8;
	uint64_t unk2f0;
	uint64_t unk2f8;
	uint64_t unk300;
	uint64_t unk308;
	uint64_t unk310;
	uint64_t unk318;
	uint64_t unk320;
	uint64_t unk328;
	uint64_t unk330;
	uint64_t unk338;
	uint64_t unk340;
	uint64_t unk348;
	uint64_t unk350;
	uint64_t unk358;
	uint64_t unk360;
	uint64_t unk368;
	uint64_t unk370;
	uint64_t unk378;
	uint64_t unk380;
	uint64_t unk388;
	uint64_t unk390;
	uint64_t unk398;
	uint64_t unk3a0;
	uint64_t unk3a8;
	uint64_t unk3b0;
	uint64_t unk3b8;
	uint64_t unk3c0;
	uint64_t unk3c8;
	uint64_t unk3d0;
	uint64_t unk3d8;
	uint64_t unk3e0;
	uint64_t unk3e8;
	uint64_t unk3f0;
	uint64_t unk3f8;
	uint64_t unk400;
	uint64_t unk408;
	uint64_t unk410;
	uint64_t unk418;
	uint64_t unk420;
	uint64_t unk428;
	uint64_t unk430;
	uint64_t unk438;
	uint64_t unk440;
	uint64_t unk448;
	uint64_t unk450;
	uint64_t unk458;
	uint64_t unk460;
	uint64_t unk468;
	uint64_t unk470;
	uint64_t unk478;
	uint64_t unk480;
	uint64_t unk488;
	uint64_t unk490;
	uint64_t unk498;
	uint64_t unk4a0;
	uint64_t unk4a8;
	uint64_t unk4b0;
	uint64_t unk4b8;
	uint64_t unk4c0;
	uint64_t unk4c8;
	uint64_t unk4d0;
	uint64_t unk4d8;
	uint64_t unk4e0;
	uint64_t unk4e8;
	uint64_t unk4f0;
	uint64_t unk4f8;
	uint64_t unk500;
	uint64_t unk508;
	uint64_t unk510;
	uint64_t unk518;
	uint64_t unk520;
	uint64_t unk528;
	uint64_t unk530;
	uint64_t unk538;
	uint64_t unk540;
	uint64_t unk548;
	uint64_t unk550;
	uint64_t unk558;
	uint64_t unk560;
	uint64_t unk568;
	uint64_t unk570;
	uint64_t unk578;
	uint64_t unk580;
	uint64_t unk588;
	uint64_t unk590;
	uint64_t unk598;
	uint64_t unk5a0;
	uint64_t unk5a8;
	uint64_t unk5b0;
	uint64_t unk5b8;
	uint64_t unk5c0;
	uint64_t unk5c8;
	uint64_t unk5d0;
	uint64_t unk5d8;
	uint64_t unk5e0;
	uint64_t unk5e8;
	uint64_t unk5f0;
	uint64_t unk5f8;
	uint64_t unk600;
	uint64_t unk608;
	uint64_t unk610;
	uint64_t unk618;
	uint64_t unk620;
	uint64_t unk628;
	uint64_t unk630;
	uint64_t unk638;
	uint64_t unk640;
	uint64_t unk648;
	uint64_t unk650;
	uint64_t unk658;
	uint64_t unk660;
	uint64_t unk668;
	uint64_t unk670;
	uint64_t unk678;
	uint64_t unk680;
	uint64_t unk688;
	uint64_t unk690;
	uint64_t unk698;
	uint64_t unk6a0;
	uint64_t unk6a8;
	uint64_t unk6b0;
	uint64_t unk6b8;
	uint64_t unk6c0;
	uint64_t unk6c8;
	uint64_t unk6d0;
	BSReadWriteLock lock;  // 6d8
};

struct SetEntry_141d74cd0
{
	hknpBSWorld_141d74cd0* key;  // 00
	unsigned __int64 next;       // 08: zero when the slot is free
};

struct SetTable_141d74cd0
{
	static bool Skippable(const SetEntry_141d74cd0* p, const SetEntry_141d74cd0* e) { return p < e && p->next == 0; }

	unsigned int unk00;
	unsigned int size;  // 04
	unsigned __int64 unk08;
	unsigned __int64 unk10;
	unsigned __int64 unk18;
	SetEntry_141d74cd0* entries;  // 20

	void BSTScatterTableBase_ForEachImpl_2() const;
};

void SetTable_141d74cd0::BSTScatterTableBase_ForEachImpl_2() const
{
	SetEntry_141d74cd0* last = 0;
	SetEntry_141d74cd0* it = 0;
	SetEntry_141d74cd0* end = 0;
	if (entries) {
		end = entries + size;
		it = entries;
		while (Skippable(it, end))
			++it;
	}
	if (entries)
		last = entries + size;
	for (; it != last;) {
		hknpBSWorld_141d74cd0* world = it->key;
		world->lock.UnlockWrite();
		world->removeReference();
		do
			++it;
		while (it < end && it->next == 0);
	}
}
}   // namespace f4m_141d74cd0

// @f4 0x141d74d90
// BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld   bstscattertable.h:1505
namespace f4m_141d74da0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A lock that many readers or one writer can hold.  src: RTTI; layout src: reasoned (8 bytes)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForWrite  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_LockForWrite();

    uint32_t writerThread;
    volatile int32_t lockValue;
};

// A physics world.  src: RTTI; layout src: reasoned (lock at +0x6d8)
class hknpBSWorld {
public:
    uint8_t pad000[0x6d8];
    BSReadWriteLock lock;
};

// A hash table: a set of physics worlds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class WorldSet {
public:
    struct Entry {
        hknpBSWorld* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<hknpBSWorld*,BSTScatterTableDefaultHashPolicy,BSTScatt  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_3(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_dfcf8f7c4caefce714415872774ce214_>: write-locks each world (the lambda's type
// has no name in C++).
struct LockWorldsDfcf8f7c {
    BSContainer::ForEachResult operator()(hknpBSWorld* const& world)
    {
        world->lock.BSReadWriteLock_LockForWrite();
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void WorldSet::BSTScatterTableBase_ForEachImpl_3<LockWorldsDfcf8f7c>(LockWorldsDfcf8f7c& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_141d74da0

// @f4 0x141d74e30
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocator<   bstscattertable.h:962
namespace f4m_141d74e40 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141d74e40

// @f4 0x141d74ef0
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeapAl   bstscattertable.h:962
namespace f4m_141d74f00 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141d74f00

// @f4 0x141d74fb0
// BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld   bstscattertable.h:962
namespace f4m_141d74fc0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_3(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_141d74fc0

// @f4 0x141d75070
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWor   bstscattertable.h:527
namespace f4m_141d75080 {
struct ScatterEntry_141d75080 {
    uint64_t key;
    ScatterEntry_141d75080* next;
    ScatterEntry_141d75080(const uint64_t& newKey, ScatterEntry_141d75080* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_141d75080;
extern ScatterEntry_141d75080* BSTScatterTableKernel_GetNewEntry(ScatterTable_141d75080* table, ScatterEntry_141d75080* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141d75080 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141d75080* sentinel;
    int SetAtIfNotPresent(ScatterEntry_141d75080* entries, uint32_t hash, const uint64_t* key);
};

// src: PC_PDB_2019 0x141d75080
int ScatterTable_141d75080::SetAtIfNotPresent(ScatterEntry_141d75080* entries, uint32_t hash, const uint64_t* key) {
    int result = 0;
    if (entries) {
        ScatterEntry_141d75080* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141d75080(*key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_141d75080* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141d75080* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_141d75080* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141d75080(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141d75080), entry, sizeof(ScatterEntry_141d75080));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141d75080(*key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141d75080

// @f4 0x141d751c0
// BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld   bstscattertable.h:1098
namespace f4m_141d751d0 {
void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap_140bc0110_141d751d0
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int BSTScatterTableKernel_SetAtIfNotPresent(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_2();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool BSTScatterTableBase_SetAtIfNotPresentImpl(void** a_key, void* a_value, void* a_extra);
};

bool HashMap_140bc0110_141d751d0::BSTScatterTableBase_SetAtIfNotPresentImpl(void** a_key, void* a_value, void* a_extra)
{
    uint32_t hash = CalculateHash(*a_key);
    int result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hash, a_key, a_value, a_extra);
    while (result == 0) {
        BSTScatterTableBase_Rehash_2();
        result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hash, a_key, a_value, a_extra);
    }
    return result == 1;
}
}   // namespace f4m_141d751d0

// @f4 0x141d75260
// `anonymous namespace'::StepHelper<<lambda_6bb8fd8412e56f545ff9768f8ba2add0> >   bhkworld.cpp:482
namespace f4m_141d75270 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct Job {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t memSizeAndRefCount;
};

struct Entry {
    Job* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Batch {
    uint8_t pad_00[0x20];
    uint32_t count;
    uint32_t signalCount;
    uint32_t releaseCount;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void bhkTaskSchedule_ctor(Batch* batch, Queue* queue);
void BSJobs_JobList_Wait(Pool* pool);
void BSJobs_JobList_AddJob(Pool* pool, void* callback, Batch* batch, int flags);
void BSJobs_JobList_Submit(Pool* pool, int mode, bool wait);
void MemoryManager_AutoScrapBuffer_dtor(Batch* batch);

extern void* DAT_146542cb0;
extern Group* DAT_1459db6b0;
extern char ProcessTaskScheduleFn_2;

static inline void RemoveReference(Job* job)
{
    if (static_cast<uint16_t>(job->memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&job->memSizeAndRefCount), newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void StepHelper_f(Queue* queue, Pool* pool, uint32_t limit, bool flag)
{
    bool empty;
    do {
        empty = queue->count == 0;
        if (!empty) {
            if (queue->count == 1 && queue->entries[0].state == 1) {
                queue->entries[0].job->Run();
            } else {
                Batch batch;
                bhkTaskSchedule_ctor(&batch, queue);
                BSJobs_JobList_Wait(pool);
                uint32_t count = batch.count;
                if (limit < count)
                    count = limit;
                batch.signalCount = flag ? count : 0;
                if (batch.signalCount != 0) {
                    while (WaitForSingleObject(DAT_146542cb0, 0) != 0x102) {
                    }
                    ReleaseSemaphore(DAT_146542cb0, batch.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        BSJobs_JobList_AddJob(pool, &ProcessTaskScheduleFn_2, &batch, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                BSJobs_JobList_Submit(pool, 0, !flag);
                WaitForSingleObjectEx(DAT_1459db6b0->handle, 0xFFFFFFFF, 0);
                MemoryManager_AutoScrapBuffer_dtor(&batch);
            }
        }
        Entry* entries = queue->entries;
        for (int index = queue->count - 1; index >= 0; --index) {
            Job* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        queue->count = 0;
        queue->field_18 = 0;
    } while (!empty);
}
}   // namespace f4m_141d75270

// @f4 0x141d75400
// `anonymous namespace'::StepHelper<<lambda_9506c9881034f7dd5befb190d7c45141> >   bhkworld.cpp:482
namespace f4m_141d75410 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct Job {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t memSizeAndRefCount;
};

struct Entry {
    Job* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Batch {
    uint8_t pad_00[0x20];
    uint32_t count;
    uint32_t signalCount;
    uint32_t releaseCount;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void bhkTaskSchedule_ctor(Batch* batch, Queue* queue);
void BSJobs_JobList_Wait(Pool* pool);
void BSJobs_JobList_AddJob(Pool* pool, void* callback, Batch* batch, int flags);
void BSJobs_JobList_Submit(Pool* pool, int mode, bool wait);
void MemoryManager_AutoScrapBuffer_dtor(Batch* batch);

extern void* DAT_146542cb0;
extern Group* DAT_1459db6b0;
extern char ProcessTaskScheduleFn_2;

static inline void RemoveReference(Job* job)
{
    if (static_cast<uint16_t>(job->memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&job->memSizeAndRefCount), newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void StepHelper_2(Queue* queue, Pool* pool, uint32_t limit, bool flag)
{
    bool empty;
    do {
        empty = queue->count == 0;
        if (!empty) {
            if (queue->count == 1 && queue->entries[0].state == 1) {
                queue->entries[0].job->Run();
            } else {
                Batch batch;
                bhkTaskSchedule_ctor(&batch, queue);
                BSJobs_JobList_Wait(pool);
                uint32_t count = batch.count;
                if (limit < count)
                    count = limit;
                batch.signalCount = flag ? count : 0;
                if (batch.signalCount != 0) {
                    while (WaitForSingleObject(DAT_146542cb0, 0) != 0x102) {
                    }
                    ReleaseSemaphore(DAT_146542cb0, batch.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        BSJobs_JobList_AddJob(pool, &ProcessTaskScheduleFn_2, &batch, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                BSJobs_JobList_Submit(pool, 0, !flag);
                WaitForSingleObjectEx(DAT_1459db6b0->handle, 0xFFFFFFFF, 0);
                MemoryManager_AutoScrapBuffer_dtor(&batch);
            }
        }
        Entry* entries = queue->entries;
        for (int index = queue->count - 1; index >= 0; --index) {
            Job* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        queue->count = 0;
        queue->field_18 = 0;
    } while (!empty);
}
}   // namespace f4m_141d75410

// @f4 0x141d755a0
// `anonymous namespace'::StepHelper<<lambda_a931b903d99545e9d8627dc0ec3805e5> >   bhkworld.cpp:482
namespace f4m_141d755b0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct Job {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t memSizeAndRefCount;
};

struct Entry {
    Job* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Batch {
    uint8_t pad_00[0x20];
    uint32_t count;
    uint32_t signalCount;
    uint32_t releaseCount;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void bhkTaskSchedule_ctor(Batch* batch, Queue* queue);
void BSJobs_JobList_Wait(Pool* pool);
void BSJobs_JobList_AddJob(Pool* pool, void* callback, Batch* batch, int flags);
void BSJobs_JobList_Submit(Pool* pool, int mode, bool wait);
void MemoryManager_AutoScrapBuffer_dtor(Batch* batch);

extern void* DAT_146542cb0;
extern Group* DAT_1459db6b0;
extern char ProcessTaskScheduleFn_2;

static inline void RemoveReference(Job* job)
{
    if (static_cast<uint16_t>(job->memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&job->memSizeAndRefCount), newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void StepHelper_3(Queue* queue, Pool* pool, uint32_t limit, bool flag)
{
    bool empty;
    do {
        empty = queue->count == 0;
        if (!empty) {
            if (queue->count == 1 && queue->entries[0].state == 1) {
                queue->entries[0].job->Run();
            } else {
                Batch batch;
                bhkTaskSchedule_ctor(&batch, queue);
                BSJobs_JobList_Wait(pool);
                uint32_t count = batch.count;
                if (limit < count)
                    count = limit;
                batch.signalCount = flag ? count : 0;
                if (batch.signalCount != 0) {
                    while (WaitForSingleObject(DAT_146542cb0, 0) != 0x102) {
                    }
                    ReleaseSemaphore(DAT_146542cb0, batch.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        BSJobs_JobList_AddJob(pool, &ProcessTaskScheduleFn_2, &batch, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                BSJobs_JobList_Submit(pool, 0, !flag);
                WaitForSingleObjectEx(DAT_1459db6b0->handle, 0xFFFFFFFF, 0);
                MemoryManager_AutoScrapBuffer_dtor(&batch);
            }
        }
        Entry* entries = queue->entries;
        for (int index = queue->count - 1; index >= 0; --index) {
            Job* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        queue->count = 0;
        queue->field_18 = 0;
    } while (!empty);
}
}   // namespace f4m_141d755b0

// @f4 0x141d75740
// `anonymous namespace'::StepHelper<<lambda_b42a698c29869780bf3a2a8c5ec246bc> >   bhkworld.cpp:482
namespace f4m_141d75750 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct Job {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t memSizeAndRefCount;
};

struct Entry {
    Job* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Batch {
    uint8_t pad_00[0x20];
    uint32_t count;
    uint32_t signalCount;
    uint32_t releaseCount;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void bhkTaskSchedule_ctor(Batch* batch, Queue* queue);
void BSJobs_JobList_Wait(Pool* pool);
void BSJobs_JobList_AddJob(Pool* pool, void* callback, Batch* batch, int flags);
void BSJobs_JobList_Submit(Pool* pool, int mode, bool wait);
void MemoryManager_AutoScrapBuffer_dtor(Batch* batch);

extern void* DAT_146542cb0;
extern Group* DAT_1459db6b0;
extern char ProcessTaskScheduleFn_2;

static inline void RemoveReference(Job* job)
{
    if (static_cast<uint16_t>(job->memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&job->memSizeAndRefCount), newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void StepHelper_4(Queue* queue, Pool* pool, uint32_t limit, bool flag)
{
    bool empty;
    do {
        empty = queue->count == 0;
        if (!empty) {
            if (queue->count == 1 && queue->entries[0].state == 1) {
                queue->entries[0].job->Run();
            } else {
                Batch batch;
                bhkTaskSchedule_ctor(&batch, queue);
                BSJobs_JobList_Wait(pool);
                uint32_t count = batch.count;
                if (limit < count)
                    count = limit;
                batch.signalCount = flag ? count : 0;
                if (batch.signalCount != 0) {
                    while (WaitForSingleObject(DAT_146542cb0, 0) != 0x102) {
                    }
                    ReleaseSemaphore(DAT_146542cb0, batch.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        BSJobs_JobList_AddJob(pool, &ProcessTaskScheduleFn_2, &batch, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                BSJobs_JobList_Submit(pool, 0, !flag);
                WaitForSingleObjectEx(DAT_1459db6b0->handle, 0xFFFFFFFF, 0);
                MemoryManager_AutoScrapBuffer_dtor(&batch);
            }
        }
        Entry* entries = queue->entries;
        for (int index = queue->count - 1; index >= 0; --index) {
            Job* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        queue->count = 0;
        queue->field_18 = 0;
    } while (!empty);
}
}   // namespace f4m_141d75750

// @f4 0x141d75ab0
// `anonymous namespace'::StepHelper<<lambda_e182d59b7a1bcd26140d945c1cbe4f82> >   bhkworld.cpp:482
namespace f4m_141d75ac0 {

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

class hknpSolverData;
struct hkTaskGraph;

class hknpWorld {
public:
    void generateSolveTasks(hknpSolverData*& apSolverData, hkTaskGraph* apGraph);
};

class hkTask {
public:
    virtual ~hkTask();
    virtual void getClassType() const;
    virtual void calcContentStatistics() const;
    virtual void deleteThisReferencedObject() const;
    virtual void process();

    long m_memSizeAndRefCount;
};

struct hkTaskGraph {
    struct TaskInfo {
        hkTask* m_task;
        int32_t m_numSubtasks;
        int32_t m_pad0c;
    };

    TaskInfo* m_tasksData;
    int32_t m_tasksSize;
    int32_t m_tasksCapacity;
    void* m_dependenciesData;
    int32_t m_dependenciesSize;
    int32_t m_dependenciesCapacity;
};

namespace BSJobs {
    class JobList {
    public:
        void AddJob(void (*apJobFunc)(void*), void* apJobData, const char* apName);
        void Submit(JobList* apWaitList, bool abWait);
    };
}

struct bhkTaskSchedule {
    uint8_t pad00[0x20];
    uint32_t m_maxThreads;
    uint32_t m_signalCount;
    long m_releaseCount;
};

struct StepFunctor {
    hknpWorld* m_world;
    hknpSolverData** m_solverData;
};

struct ThreadWaitContext {
    uint8_t pad00[0x38];
    void* m_eventHandle;
};

void bhkTaskSchedule_ctor(bhkTaskSchedule* apSchedule, hkTaskGraph* apGraph);
void BSJobs_JobList_Wait(BSJobs::JobList* apJobList);
void ProcessTaskScheduleFn_2(void* apSchedule);

extern void* DAT_146542cb0;
extern ThreadWaitContext* DAT_1459db6b0;

// src: PC_PDB_2019 0x141d75ac0
void StepHelper_5(
    hkTaskGraph& arGraph,
    BSJobs::JobList* apJobList,
    unsigned int aTotalThreads,
    bool abThread,
    const StepFunctor& aFunctor)
{
    bool done;
    do {
        aFunctor.m_world->generateSolveTasks(*aFunctor.m_solverData, &arGraph);
        done = (arGraph.m_tasksSize == 0);
        if (!done) {
            if (arGraph.m_tasksSize == 1 && arGraph.m_tasksData[0].m_numSubtasks == 1) {
                arGraph.m_tasksData[0].m_task->process();
            } else {
                bhkTaskSchedule schedule;
                bhkTaskSchedule_ctor(&schedule, &arGraph);
                BSJobs_JobList_Wait(apJobList);
                uint32_t count = schedule.m_maxThreads;
                if (aTotalThreads < count) {
                    count = aTotalThreads;
                }
                schedule.m_signalCount = abThread ? count : 0;
                if (schedule.m_signalCount != 0) {
                    while (WaitForSingleObject(DAT_146542cb0, 0) != 0x102ul) {
                    }
                    ReleaseSemaphore(DAT_146542cb0, schedule.m_releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        apJobList->AddJob(ProcessTaskScheduleFn_2, &schedule, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                apJobList->Submit(0, !abThread);
                WaitForSingleObjectEx(DAT_1459db6b0->m_eventHandle, 0xFFFFFFFFul, 0);
                MemoryManager::AutoScrapBuffer* scrapBuffer = static_cast<MemoryManager::AutoScrapBuffer*>(static_cast<void*>(&schedule));
                scrapBuffer->~AutoScrapBuffer();
            }
        }
        hkTaskGraph::TaskInfo* tasks = arGraph.m_tasksData;
        for (int i = arGraph.m_tasksSize - 1; i >= 0; --i) {
            hkTask* task = tasks[i].m_task;
            if (task != 0) {
                if (static_cast<uint16_t>(static_cast<uint32_t>(task->m_memSizeAndRefCount) >> 16) != 0) {
                    uint32_t oldValue;
                    uint32_t newValue;
                    do {
                        oldValue = static_cast<uint32_t>(task->m_memSizeAndRefCount);
                        newValue = (oldValue & 0xFFFF0000u) | (((oldValue & 0xFFFFu) - 1u) & 0xFFFFu);
                    } while (_InterlockedCompareExchange(&task->m_memSizeAndRefCount, static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
                    if ((newValue & 0xFFFFu) == 0) {
                        task->deleteThisReferencedObject();
                    }
                }
            }
            tasks[i].m_task = 0;
        }
        arGraph.m_tasksSize = 0;
        arGraph.m_dependenciesSize = 0;
    } while (!done);
}
}   // namespace f4m_141d75ac0

// @f4 0x141d75c80
// `anonymous namespace'::StepHelper<<lambda_eb280a05b9e2918b43b2cca21b0ad85e> >   bhkworld.cpp:482
namespace f4m_141d75c90 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct Job {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t memSizeAndRefCount;
};

struct Entry {
    Job* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Batch {
    uint8_t pad_00[0x20];
    uint32_t count;
    uint32_t signalCount;
    uint32_t releaseCount;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void bhkTaskSchedule_ctor(Batch* batch, Queue* queue);
void BSJobs_JobList_Wait(Pool* pool);
void BSJobs_JobList_AddJob(Pool* pool, void* callback, Batch* batch, int flags);
void BSJobs_JobList_Submit(Pool* pool, int mode, bool wait);
void MemoryManager_AutoScrapBuffer_dtor(Batch* batch);

extern void* DAT_146542cb0;
extern Group* DAT_1459db6b0;
extern char ProcessTaskScheduleFn_2;

static inline void RemoveReference(Job* job)
{
    if (static_cast<uint16_t>(job->memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&job->memSizeAndRefCount), newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void StepHelper_6(Queue* queue, Pool* pool, uint32_t limit, bool flag)
{
    bool empty;
    do {
        empty = queue->count == 0;
        if (!empty) {
            if (queue->count == 1 && queue->entries[0].state == 1) {
                queue->entries[0].job->Run();
            } else {
                Batch batch;
                bhkTaskSchedule_ctor(&batch, queue);
                BSJobs_JobList_Wait(pool);
                uint32_t count = batch.count;
                if (limit < count)
                    count = limit;
                batch.signalCount = flag ? count : 0;
                if (batch.signalCount != 0) {
                    while (WaitForSingleObject(DAT_146542cb0, 0) != 0x102) {
                    }
                    ReleaseSemaphore(DAT_146542cb0, batch.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        BSJobs_JobList_AddJob(pool, &ProcessTaskScheduleFn_2, &batch, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                BSJobs_JobList_Submit(pool, 0, !flag);
                WaitForSingleObjectEx(DAT_1459db6b0->handle, 0xFFFFFFFF, 0);
                MemoryManager_AutoScrapBuffer_dtor(&batch);
            }
        }
        Entry* entries = queue->entries;
        for (int index = queue->count - 1; index >= 0; --index) {
            Job* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        queue->count = 0;
        queue->field_18 = 0;
    } while (!empty);
}
}   // namespace f4m_141d75c90

// @f4 0x141d75e20
// BSVisit::TraverseScenegraphAVObjects<<lambda_d08994a9741b0b3ea81a443f0002dc4f> >   bsnodevisitation.h:431
namespace f4m_141d75e30 {
struct SceneObject;
struct SceneNode;

// Reference-counted base: the count follows the vtable and slot 1 frees the object.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

// The object attached to a scene object at 0x100; it points back at its owner.
struct AttachedObject : RefCountedObject
{
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void SetOwner(SceneObject* owner);

    SceneObject* owner;
};

struct SceneObject : RefCountedObject
{
    virtual void Slot10();
    virtual void Slot18();
    virtual SceneNode* AsNode();

    void ClearAttached()
    {
        AttachedObject* old = attached;
        if (old != NULL)
        {
            attached = NULL;
            old->DecRefCount();
        }
        if (attached != NULL && attached->owner != this)
            attached->SetOwner(this);
    }

    uint8_t unknown010[0xF0];
    AttachedObject* attached;
};

struct SceneNode : SceneObject
{
    uint8_t unknown108[0x20];
    SceneObject** children;
    unsigned short capacity;
    unsigned short childCount;
};

int BSVisit_TraverseScenegraphAVObjects(SceneObject* object, void* context)
{
    int result = 0;
    if (object != NULL)
    {
        object->ClearAttached();

        SceneNode* node = object->AsNode();
        if (node != NULL)
        {
            unsigned int count = node->childCount;
            for (unsigned int i = 0; i < count && result != 1; ++i)
            {
                SceneObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects(child, context);
            }
        }
    }
    return result;
}
}   // namespace f4m_141d75e30

// @f4 0x141d75f10
// BSVisit::TraverseScenegraphNPCollision<<lambda_298d2b16212f3a00bb23f42e4b0a6c5f> >   bsnodevisitation.h:241
namespace f4m_141d75f20 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_298d2b16_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_298d2b16_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141d75f20

// @f4 0x141d76010
// hkAlignedAllocate<BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0> >   hkmemoryrouter.h:304
namespace f4m_141d76020 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_alignedAlloc(void* self, uint32_t offset, uint32_t value);

extern "C" void hkAlignedAllocate_f(uint32_t value, uint32_t index)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* base = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
    hkMemoryRouter_alignedAlloc(base, index * 0x8200, value);
}
}   // namespace f4m_141d76020

// @f4 0x141d76050
// hkAlignedDeallocate<BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0> >   hkmemoryrouter.h:312
namespace f4m_141d76060 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_alignedFree(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    void* m_heap;
};

void hkAlignedDeallocate_f(void* p) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_alignedFree(r->m_heap, p);
}
}   // namespace f4m_141d76060

// @f4 0x141d76100
// hkSignal2<hknpWorld *,hknpBodyManager *>::subscribe<void (__cdecl*)(hknpWorld *,hknpBodyManager *)>   hksignalslots.hxx:77
namespace f4m_141d76110 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern const void* DAT_142c86ac8[];
extern const void* DAT_142e3dcf0[];

class hknpWorld;
class hknpBodyManager;

class HeapAllocator
{
public:
    virtual void V00();
    virtual void* BlockAlloc(int numBytes);
};

struct MemoryRouter
{
    uint8_t unk00[0x58];
    HeapAllocator* heap;
};

typedef void (*BodyManagerCallback)(hknpWorld* world, hknpBodyManager* manager);

struct SignalSlot
{
    const void* const* vtable;
    SignalSlot* next;
    void* object;
    BodyManagerCallback function;

    void Init(SignalSlot* nextSlot, void* owner)
    {
        next = nextSlot;
        object = owner;
    }
};

struct BodyManagerSignal
{
    SignalSlot* slots;

    SignalSlot* GetFirst() const { return reinterpret_cast<SignalSlot*>(reinterpret_cast<uintptr_t>(slots) & ~static_cast<uintptr_t>(3)); }
    uint32_t GetFlags() const { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(slots)) & 3; }

    SignalSlot* hkSignal2_subscribe_4(BodyManagerCallback function);
};

SignalSlot* BodyManagerSignal::hkSignal2_subscribe_4(BodyManagerCallback function)
{
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    SignalSlot* slot = static_cast<SignalSlot*>(router->heap->BlockAlloc(sizeof(SignalSlot)));
    if (slot)
    {
        slot->vtable = DAT_142c86ac8;
        slot->next = GetFirst();
        void** owner = &slot->object;
        *owner = 0;
        slots = reinterpret_cast<SignalSlot*>(reinterpret_cast<uintptr_t>(slot) | GetFlags());
        slot->function = function;
        slot->vtable = DAT_142e3dcf0;
        return slot;
    }
    return 0;
}
}   // namespace f4m_141d76110

// @f4 0x141d76180
// hkSignal2<hknpWorld *,hknpConstraintManager *>::subscribe<void (__cdecl*)(hknpWorld *,hknpConstraintManager *)>   hksignalslots.hxx:77
namespace f4m_141d76190 {
// src: PDB 1.10.155 - hkSignal2<hknpWorld*,hknpConstraintManager*>::subscribe<void (*)(hknpWorld*,hknpConstraintManager*)>

extern const unsigned char DAT_142c86ac8[]; // hkSlot::`vftable'
extern const unsigned char DAT_142e3dd70[]; // GlobalSlot vftable

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    unsigned __int64 owner;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal2_subscribe_6(Signal* signal, const void* method)
{
    void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = DAT_142c86ac8;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->owner = 0;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = DAT_142e3dd70;
        return slot;
    }
    return nullptr;
}
}   // namespace f4m_141d76190

// @f4 0x141d76200
// hkSignal2<hknpWorld *,hknpMotionManager *>::subscribe<void (__cdecl*)(hknpWorld *,hknpMotionManager *)>   hksignalslots.hxx:77
namespace f4m_141d76210 {
// src: PDB 1.10.155 - hkSignal2<hknpWorld*,hknpMotionManager*>::subscribe<void (*)(hknpWorld*,hknpMotionManager*)>

extern const unsigned char DAT_142c86ac8[]; // hkSlot::`vftable'
extern const unsigned char DAT_142e3dd30[]; // GlobalSlot vftable

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    unsigned __int64 owner;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal2_subscribe_5(Signal* signal, const void* method)
{
    void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = DAT_142c86ac8;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->owner = 0;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = DAT_142e3dd30;
        return slot;
    }
    return nullptr;
}
}   // namespace f4m_141d76210

// @f4 0x141d76280
// hkSignal2<hknpWorld *,hknpBodyId>::subscribe<bhkTrapListener,void (__cdecl bhkTrapListener::*)(hknpWorld *,hknpBodyId)>   hksignalslots.hxx:97
namespace f4m_141d76290 {
// hkSignal2_subscribe_8: subscribes a member function of a bhkTrapListener to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_8(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t unknown000;
};

// src: RTTI (class name)
class __single_inheritance bhkTrapListener;

typedef hkSignal2<hknpWorld*, hknpBodyId> SignalType;
typedef void (bhkTrapListener::*SlotMethod)(hknpWorld*, hknpBodyId);

template SignalType::Slot* SignalType::hkSignal2_subscribe_8<bhkTrapListener, SlotMethod>(bhkTrapListener* object, SlotMethod method, const char* name);
}   // namespace f4m_141d76290

// @f4 0x141d76310
// hkSignal2<hknpWorld *,hknpSolverData *>::subscribe<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpSolverData *)>   hksignalslots.hxx:97
namespace f4m_141d76320 {
// hkSignal2_subscribe: subscribes a member function of a hknpBSWorld to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
class hknpSolverData;

// src: RTTI (class name)
class __single_inheritance hknpBSWorld;

typedef hkSignal2<hknpWorld*, hknpSolverData*> SignalType;
typedef void (hknpBSWorld::*SlotMethod)(hknpWorld*, hknpSolverData*);

template SignalType::Slot* SignalType::hkSignal2_subscribe<hknpBSWorld, SlotMethod>(hknpBSWorld* object, SlotMethod method, const char* name);
}   // namespace f4m_141d76320

// @f4 0x141d763a0
// hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::subscribe<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpConstraintCinfo    hksignalslots.hxx:97
namespace f4m_141d763b0 {
// hkSignal3_subscribe: subscribes a member function of a hknpBSWorld to a Havok three-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the three-argument signal)
template <typename P0, typename P1, typename P2>
struct hkSignal3 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1, P2 p2) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1, p2); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal3_subscribe(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
class hknpConstraintCinfo;
// src: Havok 2014.1.0 SDK, Common/Base/Types/hkHandle.h
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

// src: RTTI (class name)
class __single_inheritance hknpBSWorld;

typedef hkSignal3<hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId> SignalType;
typedef void (hknpBSWorld::*SlotMethod)(hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId);

template SignalType::Slot* SignalType::hkSignal3_subscribe<hknpBSWorld, SlotMethod>(hknpBSWorld* object, SlotMethod method, const char* name);
}   // namespace f4m_141d763b0

// @f4 0x141d76430
// hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::subscribe<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintI   hksignalslots.hxx:97
namespace f4m_141d76440 {
// src: PDB 1.10.155 - hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::subscribe<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>)>
// Registers: rcx = signal, rdx = observer, r8 = method, r9 = debug name (unused).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const unsigned char DAT_142c86ac8[]; // hkSlot::`vftable'
extern const unsigned char DAT_142e3de10[]; // member slot `vftable'
extern unsigned hkMemoryRouter_s_memoryRouter;              // hkMemoryRouter::s_memoryRouter.m_slotID

struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    void* observer;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal2_subscribe_3(Signal* signal, void* observer, const void* method, const char* name)
{
    (void)name;
    void** router = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)router[11];
    void* memory = allocator->vtable->allocate(allocator, 32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = DAT_142c86ac8;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->observer = observer;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = DAT_142e3de10;
        return slot;
    }
    return nullptr;
}
}   // namespace f4m_141d76440

// @f4 0x141d764c0
// hkSignal2<hknpWorld *,hknpBodyId>::subscribe<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpBodyId)>   hksignalslots.hxx:97
namespace f4m_141d764d0 {
// hkSignal2_subscribe_2: subscribes a member function of a hknpBSWorld to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_2(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t unknown000;
};

// src: RTTI (class name)
class __single_inheritance hknpBSWorld;

typedef hkSignal2<hknpWorld*, hknpBodyId> SignalType;
typedef void (hknpBSWorld::*SlotMethod)(hknpWorld*, hknpBodyId);

template SignalType::Slot* SignalType::hkSignal2_subscribe_2<hknpBSWorld, SlotMethod>(hknpBSWorld* object, SlotMethod method, const char* name);
}   // namespace f4m_141d764d0

// @f4 0x141d76550
// BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>::BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>   bsautolock.h:104
namespace f4m_141d76560 {
extern void BSReadWriteLock_LockForRead(void* object);

// src: reasoned name; initializes a retained pointer and acquires its non-null object.
void** InitializeRetainedObjectPointer(void** destination, void* object)
{
    *destination = object;
    if (object)
        BSReadWriteLock_LockForRead(object);
    return destination;
}
}   // namespace f4m_141d76560

// @f4 0x141d76580
// BSTArray<bhkCharProxyController *,BSTArrayHeapAllocator>::BSTArray<bhkCharProxyController *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141d76590 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141d76590

// @f4 0x141d765a0
// BSTArray<bhkCharRigidBodyController *,BSTArrayHeapAllocator>::BSTArray<bhkCharRigidBodyController *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141d765b0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d765b0

// @f4 0x141d765c0
// BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>::BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141d765d0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d765d0

// @f4 0x141d765e0
// BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::h   bstarray.inl:43
namespace f4m_141d765f0 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_4(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d765f0

// @f4 0x141d76600
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>,BSTAlignedHeapArrayAllocator   bstarray.inl:43
namespace f4m_141d76610 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_5: construct the array allocator and base, then return it.
void* BSTArray_ctor_5(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76610

// @f4 0x141d76620
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>,BSTAlignedHeapArrayA   bstarray.inl:43
namespace f4m_141d76630 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_6: construct the array allocator and base, then return it.
void* BSTArray_ctor_6(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76630

// @f4 0x141d76640
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArra   bstarray.inl:43
namespace f4m_141d76650 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_7: construct the array allocator and base, then return it.
void* BSTArray_ctor_7(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76650

// @f4 0x141d76660
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>,BSTAlignedHeapArrayA   bstarray.inl:43
namespace f4m_141d76670 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_8: construct the array allocator and base, then return it.
void* BSTArray_ctor_8(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76670

// @f4 0x141d76680
// BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::   bstarray.inl:43
namespace f4m_141d76690 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_9: construct the array allocator and base, then return it.
void* BSTArray_ctor_9(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76690

// @f4 0x141d766a0
// BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocat   bstarray.inl:43
namespace f4m_141d766b0 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_10: construct the array allocator and base, then return it.
void* BSTArray_ctor_10(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d766b0

// @f4 0x141d766c0
// BSTArray<DeferredPhysicsWorld::ThreadLocalCommands,BSTArrayHeapAllocator>::BSTArray<DeferredPhysicsWorld::ThreadLocalCommands,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141d766d0 {
// A heap-allocated BSTArray: allocator block, then the element count.
struct HeapArrayHeader {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// src: reasoned name (constructs the allocator, then the element count, and returns the array)
HeapArrayHeader* HeapArrayHeader_Construct(HeapArrayHeader* array)
{
    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    return array;
}
}   // namespace f4m_141d766d0

// @f4 0x141d766e0
// BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141d766f0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_11: construct the array allocator and base, then return it.
void* BSTArray_ctor_11(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d766f0

// @f4 0x141d76700
// BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>,BSTArrayHeapAllocator>::BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141d76710 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_12: construct the array allocator and base, then return it.
void* BSTArray_ctor_12(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76710

// @f4 0x141d76b90
// DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>
namespace f4m_141d76ba0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141d76ba0 {
    // Takes a reference.
    hkRefPtr_141d76ba0(const hkRefPtr_141d76ba0& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A Havok record: three ints, a vector, a reference-counted object, an int and a pointer.  src: reasoned (layout)
struct HavokReferenceRecord_141d76ba0 {
    HavokReferenceRecord_141d76ba0(const HavokReferenceRecord_141d76ba0& other);

    int32_t a;
    int32_t b;
    int32_t c;
    __m128 vector;
    hkRefPtr_141d76ba0 object;
    int32_t d;
    void* user;
};

// src: reasoned (copy constructor)
HavokReferenceRecord_141d76ba0::HavokReferenceRecord_141d76ba0(const HavokReferenceRecord_141d76ba0& other)
    : a(other.a), b(other.b), c(other.c), vector(other.vector), object(other.object), d(other.d), user(other.user)
{
}
}   // namespace f4m_141d76ba0

// @f4 0x141d76c10
// DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>   bhkworld.cpp:2994
namespace f4m_141d76c20 {
class hknpBSWorld;

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode {
        SCALE_SURFACE = 0
    };
};

class hknpScaledConvexShape : public hknpShape {
};

struct hknpApiCommand {
    uint32_t m_field0;
    uint32_t m_field4;
    uint32_t m_field8;
};

namespace DeferredPhysicsWorld {

struct hknpBSScaleConvexShapeCommand : public hknpApiCommand {
    hkVector4f m_scale;
    hkRefPtr<hknpScaledConvexShape> spScaledConvexShape;
    hknpShape::ScaleMode m_scaleMode;
};

template <class T>
struct Command {
    Command(const T& arNPCommand, hknpBSWorld* apPhysicsWorld);

    T NPCommand;
    hknpBSWorld* pPhysicsWorld;
};

// src: PC_PDB_2019 0x141d76c20
template <>
Command<hknpBSScaleConvexShapeCommand>::Command(
    const hknpBSScaleConvexShapeCommand& arNPCommand,
    hknpBSWorld* apPhysicsWorld)
    : NPCommand(arNPCommand)
    , pPhysicsWorld(apPhysicsWorld) {
}

} // namespace DeferredPhysicsWorld
}   // namespace f4m_141d76c20

// @f4 0x141d76c80
// DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>::Command<hknpSetBodyMassCommand>   bhkworld.cpp:2994
namespace f4m_141d76c90 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned __int64 u10;
};



Object* DeferredPhysicsWorld_Command_ctor(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	unsigned int v0 = apArg1->uc;
	apThis->u10 = auiArg2;
	apThis->uc = v0;
	return apThis;
}
}   // namespace f4m_141d76c90

// @f4 0x141d76ca0
// DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>::Command<hknpSetBodyPositionCommand>
namespace f4m_141d76cb0 {
struct VectorRecord
{
    uint32_t type;
    uint32_t flags;
    uint32_t index;
    uint32_t count;
    __m128 vector;
    void* payload;

    VectorRecord& DeferredPhysicsWorld_Command_ctor_2(const VectorRecord& source);
};

VectorRecord& VectorRecord::DeferredPhysicsWorld_Command_ctor_2(const VectorRecord& source)
{
    type = source.type;
    flags = source.flags;
    index = source.index;
    count = source.count;
    vector = source.vector;
    payload = source.payload;
    return *this;
}
}   // namespace f4m_141d76cb0

// @f4 0x141d76cd0
// DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>::Command<hknpSetBodyPositionCommand>   bhkworld.cpp:2994
namespace f4m_141d76ce0 {
uint64_t DeferredPhysicsWorld_Command_ctor_3(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value7;
    const __m128 value9 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x10), value9);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg3;
    return arg1;
}
}   // namespace f4m_141d76ce0

// @f4 0x141d76d00
// DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>::Command<hknpSetBodyTransformCommand>
namespace f4m_141d76d10 {
// src: reasoned name. Copies a fixed-size header block including its trailing word.
struct Base
{
    int field00;    // 0x00
    int field04;    // 0x04
    int field08;    // 0x08
    int field0C;    // 0x0C
    __m128 v10;     // 0x10
    __m128 v20;     // 0x20
    __m128 v30;     // 0x30
    __m128 v40;     // 0x40
    uint64_t field50;  // 0x50
};

Base* DeferredPhysicsWorld_Command_ctor_4(Base* self, Base* src)
{
    self->field00 = src->field00;
    self->field04 = src->field04;
    self->field08 = src->field08;
    self->field0C = src->field0C;
    __m128 a = src->v20;
    __m128 b = src->v30;
    __m128 c = src->v40;
    __m128 d = src->v10;
    self->v10 = d;
    self->v20 = a;
    self->v30 = b;
    self->v40 = c;
    self->field50 = src->field50;
    return self;
}
}   // namespace f4m_141d76d10

// @f4 0x141d76d50
// DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>::Command<hknpSetBodyTransformCommand>   bhkworld.cpp:2994
namespace f4m_141d76d60 {
// src: reasoned name. Copies a fixed-size header block and stores a trailing id.
struct Base
{
    int field00;    // 0x00
    int field04;    // 0x04
    int field08;    // 0x08
    int field0C;    // 0x0C
    __m128 v10;     // 0x10
    __m128 v20;     // 0x20
    __m128 v30;     // 0x30
    __m128 v40;     // 0x40
};

struct Big : Base
{
    uint64_t field50;  // 0x50
};

Big* DeferredPhysicsWorld_Command_ctor_5(Big* self, Base* src, uint64_t id)
{
    uint64_t* tail = &self->field50;
    self->field00 = src->field00;
    self->field04 = src->field04;
    self->field08 = src->field08;
    self->field0C = src->field0C;
    __m128 a = src->v20;
    __m128 b = src->v30;
    __m128 c = src->v40;
    __m128 d = src->v10;
    self->v10 = d;
    self->v20 = a;
    self->v30 = b;
    self->v40 = c;
    *tail = id;
    return self;
}
}   // namespace f4m_141d76d60

// @f4 0x141d76d90
// DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>::Command<hknpSetBodyVelocityCommand>
namespace f4m_141d76da0 {
struct FUN_141d76da0_Data
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint8_t unknown00c[0x4];
    __m128 unknown010;
    __m128 unknown020;
    uint64_t unknown030;
};

FUN_141d76da0_Data* DeferredPhysicsWorld_Command_ctor_6(FUN_141d76da0_Data* object, const FUN_141d76da0_Data& source)
{
    object->unknown000 = source.unknown000;
    object->unknown004 = source.unknown004;
    object->unknown008 = source.unknown008;
    object->unknown010 = source.unknown010;
    object->unknown020 = source.unknown020;
    object->unknown030 = source.unknown030;
    return object;
}
}   // namespace f4m_141d76da0

// @f4 0x141d76dc0
// DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>::Command<hknpSetBodyVelocityCommand>   bhkworld.cpp:2994
namespace f4m_141d76dd0 {
// src: reasoned name. Copies a short header block and stores a trailing id.
struct Data
{
    int field00;      // 0x00
    int field04;      // 0x04
    int field08;      // 0x08
    __m128 v10;       // 0x10
    __m128 v20;       // 0x20
    uint64_t field30; // 0x30
};

Data* DeferredPhysicsWorld_Command_ctor_7(Data* self, Data* src, uint64_t id)
{
    uint64_t* tail = &self->field30;
    self->field00 = src->field00;
    self->field04 = src->field04;
    self->field08 = src->field08;
    Data* result = self;
    self->v10 = src->v10;
    self->v20 = src->v20;
    *tail = id;
    return result;
}
}   // namespace f4m_141d76dd0

// @f4 0x141d76df0
// hkSignal2<hknpWorld *,hknpBodyManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpBodyManager *)>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpBodyManager *)>   hksignalslots.hxx:39
namespace f4m_141d76e00 {
// src: PC_PDB_2019 0x141d76e00 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c86ac8[];
extern uint8_t DAT_142e3dcf0[];

uint64_t hkSignal2_GlobalSlot_ctor(uint8_t* a0, uint8_t* a1, uint64_t a2)
{
    *(uint64_t*)(a0) = (uint64_t)DAT_142c86ac8;
    *(uint64_t*)(a0 + 0x8) = (*(uint64_t*)(a1) & 0xfffffffffffffffcull);
    ((uint64_t*)(a0 + 0x10))[0] = (uint64_t)0;
    *(uint64_t*)(a1) = ((uint64_t)(*(uint32_t*)(a1) & 3) | (uint64_t)a0);
    *(uint64_t*)(a0 + 0x18) = a2;
    *(uint64_t*)(a0) = (uint64_t)DAT_142e3dcf0;
    return (uint64_t)a0;
}
}   // namespace f4m_141d76e00

// @f4 0x141d76e30
// hkSignal2<hknpWorld *,hknpConstraintManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpConstraintManager *)>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpConstraintManager *)>   hksignalslots.hxx:39
namespace f4m_141d76e40 {
// src: PC_PDB_2019 0x141d76e40 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c86ac8[];
extern uint8_t DAT_142e3dd70[];

uint64_t hkSignal2_GlobalSlot_ctor_2(uint8_t* a0, uint8_t* a1, uint64_t a2)
{
    *(uint64_t*)(a0) = (uint64_t)DAT_142c86ac8;
    *(uint64_t*)(a0 + 0x8) = (*(uint64_t*)(a1) & 0xfffffffffffffffcull);
    ((uint64_t*)(a0 + 0x10))[0] = (uint64_t)0;
    *(uint64_t*)(a1) = ((uint64_t)(*(uint32_t*)(a1) & 3) | (uint64_t)a0);
    *(uint64_t*)(a0 + 0x18) = a2;
    *(uint64_t*)(a0) = (uint64_t)DAT_142e3dd70;
    return (uint64_t)a0;
}
}   // namespace f4m_141d76e40

// @f4 0x141d76e70
// hkSignal2<hknpWorld *,hknpMotionManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpMotionManager *)>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpMotionManager *)>   hksignalslots.hxx:39
namespace f4m_141d76e80 {
class hknpWorld;
class hknpMotionManager;

// A signal keeps a singly linked list of slots; the low two bits of the head pointer are flags.
struct hkSlot;
struct hkSignal {
    hkSlot* slots;
    uint32_t GetFlags() const { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(slots)) & 3; }
    hkSlot* GetFirst() const { return reinterpret_cast<hkSlot*>(reinterpret_cast<uintptr_t>(slots) & ~static_cast<uintptr_t>(3)); }
};

// src: RTTI
struct hkSlot {
    hkSlot(hkSignal* signal) : next(signal->GetFirst()) {
        void** slot = &object;
        *slot = 0;
        signal->slots = reinterpret_cast<hkSlot*>(reinterpret_cast<uintptr_t>(this) | signal->GetFlags());
    }

    virtual void Unk00();
    virtual void Unk01() = 0;

    hkSlot* next;  // +0x08
    void* object;  // +0x10
};

// src: RTTI
template <class P1, class P2>
struct hkSignal2 : hkSignal {
    template <class F>
    struct GlobalSlot : hkSlot {
        GlobalSlot(hkSignal2* signal, F function);

        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();

        F function;  // +0x18
    };
};

// src: RTTI (hkSignal2<hknpWorld*, hknpMotionManager*>::GlobalSlot vtable)
template <>
template <>
hkSignal2<hknpWorld*, hknpMotionManager*>::GlobalSlot<void (*)(hknpWorld*, hknpMotionManager*)>::GlobalSlot(
    hkSignal2* signal, void (*callback)(hknpWorld*, hknpMotionManager*))
    : hkSlot(signal), function(callback) {}
}   // namespace f4m_141d76e80

// @f4 0x141d76eb0
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<bhkTrapListener,void (__cdecl bhkTrapListener::*)(hknpWorld *,hknpBodyId)>::MemberSlot<bhkTrapListener,void (__cdecl bhkTrapListener::*)(hknpWorld *,hknpB   hksignalslots.hxx:55
namespace f4m_141d76ec0 {
// src: RTTI (??_7hkSlot@@6B@ at DAT_142c86ac8, and the MemberSlot vtable at DAT_142e3de30: MemberSlot of bhkTrapListener).
extern const void* const DAT_142c86ac8;
extern const void* const DAT_142e3de30;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class bhkTrapListener
{
};

// MemberSlot<bhkTrapListener, method, signal>: the slot with the subscriber's method.
struct MemberSlot_141d76ec0 : HavokSlot
{
	typedef void (bhkTrapListener::*Method)();
	Method m_method;              // 18

	MemberSlot_141d76ec0* hkSignal2_MemberSlot_ctor(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
MemberSlot_141d76ec0* MemberSlot_141d76ec0::hkSignal2_MemberSlot_ctor(HavokSignalHead* a_signal, void* a_object, Method a_method)
{
	m_vtable = &DAT_142c86ac8;
	m_next = a_signal->m_slots & ~static_cast<uintptr_t>(3);
	m_object = a_object;
	a_signal->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(a_signal->m_slots) & 3);
	m_method = a_method;
	m_vtable = &DAT_142e3de30;
	return this;
}
}   // namespace f4m_141d76ec0

// @f4 0x141d76ef0
// hkSignal2<hknpWorld *,hknpSolverData *>::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpSolverData *)>::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpSolve   hksignalslots.hxx:55
namespace f4m_141d76f00 {
// src: RTTI (??_7hkSlot@@6B@ at DAT_142c86ac8, and the MemberSlot vtable at DAT_142e3dd90: MemberSlot of hknpBSWorld).
extern const void* const DAT_142c86ac8;
extern const void* const DAT_142e3dd90;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class hknpBSWorld
{
};

// MemberSlot<hknpBSWorld, method, signal>: the slot with the subscriber's method.
struct MemberSlot_141d76f00 : HavokSlot
{
	typedef void (hknpBSWorld::*Method)();
	Method m_method;              // 18

	MemberSlot_141d76f00* hkSignal2_MemberSlot_ctor_2(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
MemberSlot_141d76f00* MemberSlot_141d76f00::hkSignal2_MemberSlot_ctor_2(HavokSignalHead* a_signal, void* a_object, Method a_method)
{
	m_vtable = &DAT_142c86ac8;
	m_next = a_signal->m_slots & ~static_cast<uintptr_t>(3);
	m_object = a_object;
	a_signal->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(a_signal->m_slots) & 3);
	m_method = a_method;
	m_vtable = &DAT_142e3dd90;
	return this;
}
}   // namespace f4m_141d76f00

// @f4 0x141d76f30
// hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpConstraintCinfo   hksignalslots.hxx:55
namespace f4m_141d76f40 {
// src: RTTI (??_7hkSlot@@6B@ at DAT_142c86ac8, and the MemberSlot vtable at DAT_142e3ddf0: MemberSlot of hknpBSWorld).
extern const void* const DAT_142c86ac8;
extern const void* const DAT_142e3ddf0;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class hknpBSWorld
{
};

// MemberSlot<hknpBSWorld, method, signal>: the slot with the subscriber's method.
struct MemberSlot_141d76f40 : HavokSlot
{
	typedef void (hknpBSWorld::*Method)();
	Method m_method;              // 18

	MemberSlot_141d76f40* hkSignal3_MemberSlot_ctor(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
MemberSlot_141d76f40* MemberSlot_141d76f40::hkSignal3_MemberSlot_ctor(HavokSignalHead* a_signal, void* a_object, Method a_method)
{
	m_vtable = &DAT_142c86ac8;
	m_next = a_signal->m_slots & ~static_cast<uintptr_t>(3);
	m_object = a_object;
	a_signal->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(a_signal->m_slots) & 3);
	m_method = a_method;
	m_vtable = &DAT_142e3ddf0;
	return this;
}
}   // namespace f4m_141d76f40

// @f4 0x141d76f70
// hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraint   hksignalslots.hxx:55
namespace f4m_141d76f80 {
// src: RTTI (??_7hkSlot@@6B@ at DAT_142c86ac8, and the MemberSlot vtable at DAT_142e3de10: MemberSlot of hknpBSWorld).
extern const void* const DAT_142c86ac8;
extern const void* const DAT_142e3de10;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class hknpBSWorld
{
};

// MemberSlot<hknpBSWorld, method, signal>: the slot with the subscriber's method.
struct MemberSlot_141d76f80 : HavokSlot
{
	typedef void (hknpBSWorld::*Method)();
	Method m_method;              // 18

	MemberSlot_141d76f80* hkSignal2_MemberSlot_ctor_3(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
MemberSlot_141d76f80* MemberSlot_141d76f80::hkSignal2_MemberSlot_ctor_3(HavokSignalHead* a_signal, void* a_object, Method a_method)
{
	m_vtable = &DAT_142c86ac8;
	m_next = a_signal->m_slots & ~static_cast<uintptr_t>(3);
	m_object = a_object;
	a_signal->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(a_signal->m_slots) & 3);
	m_method = a_method;
	m_vtable = &DAT_142e3de10;
	return this;
}
}   // namespace f4m_141d76f80

// @f4 0x141d76fb0
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpBodyId)>::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpBodyId)>   hksignalslots.hxx:55
namespace f4m_141d76fc0 {
// src: RTTI (??_7hkSlot@@6B@ at DAT_142c86ac8, and the MemberSlot vtable at DAT_142e3ddb0: MemberSlot of hknpBSWorld).
extern const void* const DAT_142c86ac8;
extern const void* const DAT_142e3ddb0;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class hknpBSWorld
{
};

// MemberSlot<hknpBSWorld, method, signal>: the slot with the subscriber's method.
struct MemberSlot_141d76fc0 : HavokSlot
{
	typedef void (hknpBSWorld::*Method)();
	Method m_method;              // 18

	MemberSlot_141d76fc0* hkSignal2_MemberSlot_ctor_4(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
MemberSlot_141d76fc0* MemberSlot_141d76fc0::hkSignal2_MemberSlot_ctor_4(HavokSignalHead* a_signal, void* a_object, Method a_method)
{
	m_vtable = &DAT_142c86ac8;
	m_next = a_signal->m_slots & ~static_cast<uintptr_t>(3);
	m_object = a_object;
	a_signal->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(a_signal->m_slots) & 3);
	m_method = a_method;
	m_vtable = &DAT_142e3ddb0;
	return this;
}
}   // namespace f4m_141d76fc0

// @f4 0x141d76ff0
// BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0>::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0>   bstlocklessqueue.h:193
namespace f4m_141d77000 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x8000];
    uint32_t count8000;
    char unknown8004[0x7c];
    uint32_t count8080;
    char unknown8084[0x7c];
    uint32_t count8100;
    char unknown8104[0x7c];
    uint32_t count8180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count8000 = 0;
    count8100 = 0;
    count8080 = 0;
    count8180 = 0;
    return this;
}
}   // namespace f4m_141d77000

// @f4 0x141d77190
// hkMultiMap<unsigned int,unsigned int,hkMultiMapOperations<unsigned int>,hkContainerHeapAllocator>::hkMultiMap<unsigned int,unsigned int,hkMultiMapOperations<unsigned int>,hkContainerHeapAllocator>   hkmultimap.cxx:33
namespace f4m_141d771a0 {
extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Cls_141d771a0 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" Cls_141d771a0* hkMultiMap_ctor(Cls_141d771a0* self)
{
    void** vtbl = *reinterpret_cast<void***>(&hkContainerHeapAllocator_s_alloc);
    void* rax = reinterpret_cast<void*(__fastcall*)(void*, int)>(vtbl[1])(&hkContainerHeapAllocator_s_alloc, 0x80);
    self->unk0c = 0xF;
    self->data = rax;
    self->unk08 = 0;
    if (rax != nullptr) {
        int64_t rdx = 0;
        do {
            void* p = self->data;
            ++rdx;
            *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(p) + rdx * 8 - 8) = -1;
        } while (rdx * 8 < 0x80);
        self->unk08 &= 0x80000000U;
    }
    return self;
}
}   // namespace f4m_141d771a0

// @f4 0x141d77300
// DeferredPhysicsWorld::ThreadLocalCommands::ThreadLocalCommands
namespace f4m_141d77310 {
extern char DAT_143852000[4];

void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct TLCArray_141d77310 {
    TLCArray_141d77310() { BSTAlignedHeapArrayAllocatorBase_ctor(&alloc); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t unk14;
};

struct DeferredPhysicsWorld {
    struct ThreadLocalCommands {
        ThreadLocalCommands();

        TLCArray_141d77310 a0;
        TLCArray_141d77310 a1;
        TLCArray_141d77310 a2;
        TLCArray_141d77310 a3;
        TLCArray_141d77310 a4;
        uint32_t unk78;
        uint32_t unk7c;
        uint32_t unk80;
        uint32_t unk84;
        uint32_t unk88;
        uint32_t unk8c;
        char* unk90;
        uint64_t unk98;
        uint64_t unka0;
    };
};

// src: PC_PDB_2019 0x141d77310
DeferredPhysicsWorld::ThreadLocalCommands::ThreadLocalCommands()
    : unk84(0), unk88(0), unk8c(0), unk90(DAT_143852000), unka0(0)
{
}
}   // namespace f4m_141d77310

// @f4 0x141d773a0
// bhkCharProxyManager::bhkCharProxyManager
namespace f4m_141d773b0 {
extern "C" void BSTArrayBase_ctor(BSTArrayBase* self);
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
extern "C" void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);

extern uint8_t DAT_143851ff8[];

class bhkIWorldStepListener {
public:
    bhkIWorldStepListener() : unk08(0) {}
    virtual ~bhkIWorldStepListener();
    uint64_t unk08;
};

struct BSTAlignedHeapArrayAllocatorBase {
    BSTAlignedHeapArrayAllocatorBase() {
        BSTAlignedHeapArrayAllocatorBase_ctor(this);
    }
    void* data;
    uint32_t capacity;
};

struct ProxyControllersArray {
    ProxyControllersArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ProxyControllerHashMap {
    ProxyControllerHashMap()
        : capacity(0)
        , freeCount(0)
        , freeIdx(0)
        , sentinel(DAT_143851ff8)
        , entries(nullptr) {}
    uint8_t pad00[12];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIdx;
    void* sentinel;
    uint64_t pad20;
    void* entries;
};

struct DeferredCommandsArray {
    DeferredCommandsArray() {
        BSTArrayBase_ctor(&base);
    }
    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
};

class bhkCharProxyManager : public bhkIWorldStepListener {
public:
    bhkCharProxyManager();
    virtual ~bhkCharProxyManager();

    ProxyControllersArray ProxyControllersA;
    ProxyControllerHashMap mProxyControllerIndex;
    DeferredCommandsArray DeferredCommandsA;
};

// src: PC_PDB_2019 0x141d773b0
bhkCharProxyManager::bhkCharProxyManager() {}
}   // namespace f4m_141d773b0

// @f4 0x141d77410
// bhkCharRigidBodyManager::bhkCharRigidBodyManager
namespace f4m_141d77420 {
extern "C" void BSTArrayBase_ctor(BSTArrayBase* self);
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
extern "C" void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);

extern uint8_t DAT_143851ffc[];

class bhkIWorldStepListener {
public:
    bhkIWorldStepListener() : unk08(0) {}
    virtual ~bhkIWorldStepListener();
    uint64_t unk08;
};

struct BSTAlignedHeapArrayAllocatorBase {
    BSTAlignedHeapArrayAllocatorBase() {
        BSTAlignedHeapArrayAllocatorBase_ctor(this);
    }
    void* data;
    uint32_t capacity;
};

struct ProxyControllersArray {
    ProxyControllersArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ProxyControllerHashMap {
    ProxyControllerHashMap()
        : capacity(0)
        , freeCount(0)
        , freeIdx(0)
        , sentinel(DAT_143851ffc)
        , entries(nullptr) {}
    uint8_t pad00[12];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIdx;
    void* sentinel;
    uint64_t pad20;
    void* entries;
};

struct DeferredCommandsArray {
    DeferredCommandsArray() {
        BSTArrayBase_ctor(&base);
    }
    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
};

class bhkCharRigidBodyManager : public bhkIWorldStepListener {
public:
    bhkCharRigidBodyManager();
    virtual ~bhkCharRigidBodyManager();

    ProxyControllersArray ProxyControllersA;
    ProxyControllerHashMap mProxyControllerIndex;
    DeferredCommandsArray DeferredCommandsA;
};

// src: PC_PDB_2019 0x141d77420
bhkCharRigidBodyManager::bhkCharRigidBodyManager() {}
}   // namespace f4m_141d77420

// @f4 0x141d77480
// `anonymous namespace'::bhkTaskSchedule::bhkTaskSchedule   bhkworld.cpp:295
namespace f4m_141d77490 {
// src: PC_PDB_2019 (BSTAtomicValue)
template <typename T>
struct BSTAtomicValue {
    T operator=(T aValue) { Value = aValue; return Value; }
    T Value;
};

struct hkTask;

// src: PDB 1.10.155
struct hkTaskGraph {
    struct TaskInfo {
        hkRefPtr<hkTask> m_task;
        int m_multiplicity;
    };

    struct TaskId {
        unsigned short m_value;
    };

    struct Dependency {
        TaskId m_parentId;
        TaskId m_childId;
    };

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};

namespace {
// src: PC_PDB_2019 (bhkTaskSchedule; names from the 1.10.155 symbols)
struct bhkTaskSchedule {
    struct TaskDesc {
        hkTask* pTask;
        BSTAtomicValue<int volatile> RemainingRuns;
        BSTAtomicValue<long volatile> RemainingParents;
        unsigned int TotalRuns;
        unsigned short ChildLink;
    };

    struct TaskArrayPtr {
        TaskDesc* p;
        TaskArrayPtr(TaskDesc* aP) : p(aP) {}
        TaskDesc& operator[](unsigned int idx) { return p[idx]; }
        operator TaskDesc*() const { return p; }
    };

    struct ChildLink {
        unsigned short Task;
        unsigned short Next;
    };

    MemoryManager::AutoScrapBuffer MemoryRoot;
    TaskArrayPtr pTaskA;
    ChildLink* pLinksA;
    const unsigned int TotalTasks;
    BSTAtomicValue<unsigned int volatile> RemainingTasks;
    unsigned int TotalRuns;
    unsigned int ThreadCount;
    unsigned int InitialRunnable;

    bhkTaskSchedule(hkTaskGraph& arGraph);
};

// src: PC_PDB_2019 0x141d77490
bhkTaskSchedule::bhkTaskSchedule(hkTaskGraph& arGraph)
    : MemoryRoot(sizeof(TaskDesc) * arGraph.m_tasks.getSize() + sizeof(ChildLink) * arGraph.m_dependencies.getSize(), 8),
      pTaskA(static_cast<TaskDesc*>(MemoryRoot.pPtr)),
      pLinksA(reinterpret_cast<ChildLink*>(pTaskA + arGraph.m_tasks.getSize())),
      TotalTasks(arGraph.m_tasks.getSize())
{
    RemainingTasks = arGraph.m_tasks.getSize();
    TotalRuns = 0;
    ThreadCount = 0;
    InitialRunnable = 0;
    for (unsigned int i = 0; i < TotalTasks; ++i)
    {
        const int iruns = arGraph.m_tasks[i].m_multiplicity;
        pTaskA[i].pTask = arGraph.m_tasks[i].m_task;
        pTaskA[i].RemainingRuns = iruns;
        pTaskA[i].RemainingParents = 0;
        pTaskA[i].TotalRuns = iruns;
        pTaskA[i].ChildLink = 0xffff;
        TotalRuns += iruns;
    }
    InitialRunnable = TotalRuns;
    const unsigned int iDependencies = arGraph.m_dependencies.getSize();
    unsigned short usLink = 0;
    for (unsigned int i = 0; i < iDependencies; ++i)
    {
        const hkTaskGraph::Dependency& rdep = arGraph.m_dependencies[i];
        const unsigned short usThis = usLink++;
        ChildLink& rlink = pLinksA[usThis];
        TaskDesc& rparent = pTaskA[rdep.m_parentId.m_value];
        rlink.Task = rdep.m_childId.m_value;
        rlink.Next = rparent.ChildLink;
        rparent.ChildLink = usThis;
        if (_InterlockedIncrement(&pTaskA[rdep.m_childId.m_value].RemainingParents.Value) == 1)
            InitialRunnable -= pTaskA[rdep.m_childId.m_value].TotalRuns;
    }
}
}
}   // namespace f4m_141d77490

// @f4 0x141d77620
// hclBSWorld::hclBSWorld   bhkworld.h:134
namespace f4m_141d77630 {
struct hkBool
{
    char b;
};

class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

class hclWorld
{
public:
    struct Options
    {
        hkBool m_onTheFlyNotifications;
    };

    hclWorld(const Options& options) throw();
    virtual ~hclWorld();

    char pad08[0x98];
};

class hclBSWorld : public hclWorld
{
public:
    hclBSWorld(const Options& options) throw();
    virtual ~hclBSWorld();

    BSReadWriteLock WorldLock;      // 0xa0
};

// src: PC_PDB_2019 0x141d77630
hclBSWorld::hclBSWorld(const Options& options) throw()
    : hclWorld(options)
{
}
}   // namespace f4m_141d77630

// @f4 0x141d77770
// hknpBSWorld::hknpBSWorld   bhkworld.h:161
namespace f4m_141d77780 {
extern uint32_t DAT_1437187b8;

// src: PC_PDB_2019 0x1414ba770
struct hknpWorldCinfo;

// src: PC_PDB_2019 0x1414ba770
class hknpWorld {
public:
    hknpWorld(const hknpWorldCinfo& arInfo);  // src: PC_PDB_2019 0x1414ba770
    virtual void unk00();
    char unk008[0x6D0 - 0x8];
};

// BSReadWriteLock has the same two members as BSSpinLock: a thread id and a volatile count.
BSSpinLock* BSReadWriteLock_ctor(BSSpinLock*);
void hkMultiMap_ctor(void*);

struct WorldLock_141d77780 {
    WorldLock_141d77780() { *BSReadWriteLock_ctor(&lock); }
    BSSpinLock lock;
};

struct BodySet_141d77780 {
    BodySet_141d77780() {
        *reinterpret_cast<uint64_t*>(&capacity) = 0;
        good = 0;
        entries = 0;
        sentinel = &DAT_1437187b8;
    }
    uint32_t unk00[3];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    const void* sentinel;
    uint64_t allocator;
    void* entries;
};

// src: RTTI hknpBSWorld
class hknpBSWorld : public hknpWorld {
public:
    hknpBSWorld(const hknpWorldCinfo& arInfo);

    void* m_userData;
    WorldLock_141d77780 WorldLock;
    BodySet_141d77780 ActivateBodyPostCollideSet;
    BSSpinLock ActivateBodyPostCollideLock;
    char ConstrainedBodyFromBody[0x10];
};

// src: PC_PDB_2019 0x141d77780
hknpBSWorld::hknpBSWorld(const hknpWorldCinfo& arInfo) : hknpWorld(arInfo) {
    ActivateBodyPostCollideLock.owningThread = 0;
    ActivateBodyPostCollideLock.lockCount = 0;
    *(&ActivateBodyPostCollideLock);
    hkMultiMap_ctor(ConstrainedBodyFromBody);
    m_userData = 0;
}
}   // namespace f4m_141d77780

// @f4 0x141d778f0
// BSTArray<bhkCharProxyController *,BSTArrayHeapAllocator>::~BSTArray<bhkCharProxyController *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141d77900 {
struct BhkCharProxyController;  // bhkCharProxyController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>
struct BhkCharProxyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkCharProxyControllerPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141d77900

// @f4 0x141d77930
// BSTArray<bhkCharRigidBodyController *,BSTArrayHeapAllocator>::~BSTArray<bhkCharRigidBodyController *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141d77940 {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkCharRigidBodyControllerPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141d77940

// @f4 0x141d77970
// BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>::~BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141d77980 {
struct BhkIWorldStepListener;  // bhkIWorldStepListener
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkIWorldStepListenerPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141d77980

// @f4 0x141d779b0
// BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::   bstarray.inl:155
namespace f4m_141d779c0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);

void BSTArray_dtor_4(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(apArg1);
}
}   // namespace f4m_141d779c0

// @f4 0x141d779e0
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>,BSTAlignedHeapArrayAllocato   bstarray.inl:155
namespace f4m_141d779f0 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_5(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d779f0

// @f4 0x141d77a20
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>,BSTAlignedHeapArray   bstarray.inl:155
namespace f4m_141d77a30 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_6(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77a30

// @f4 0x141d77a60
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArr   bstarray.inl:155
namespace f4m_141d77a70 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_7(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77a70

// @f4 0x141d77aa0
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>,BSTAlignedHeapArray   bstarray.inl:155
namespace f4m_141d77ab0 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_8(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77ab0

// @f4 0x141d77ae0
// BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd,BSTAlignedHeapArrayAllocator<16>:   bstarray.inl:155
namespace f4m_141d77af0 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_9(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77af0

// @f4 0x141d77b20
// BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd,BSTAlignedHeapArrayAllocator<16>::Allocator   bstarray.inl:155
namespace f4m_141d77b30 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_10(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77b30

// @f4 0x141d77b60
// BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd,BSTAlignedHeapArrayAllocator<   bstarray.inl:155
namespace f4m_141d77b70 {
void BSTArray_Clear_2(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);

void BSTArray_dtor_11(void* apArg1)
{
    BSTArray_Clear_2(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(apArg1);
}
}   // namespace f4m_141d77b70

// @f4 0x141d77b90
// BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator   bstarray.inl:155
namespace f4m_141d77ba0 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_12(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77ba0

// @f4 0x141d77bd0
// BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::A   bstarray.inl:155
namespace f4m_141d77be0 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_13(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77be0

// @f4 0x141d77c10
// BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:155
namespace f4m_141d77c20 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_14(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77c20

// @f4 0x141d77c50
// BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>:   bstarray.inl:155
namespace f4m_141d77c60 {
struct ArrayElement60 { uint8_t bytes[0x60]; };
struct ArrayHeader { ArrayElement60* data; uint32_t capacity; uint32_t pad0; uint32_t size; uint32_t pad1; };
void BSTArrayBase_dtor(void* lock);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* lock);
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(ArrayElement60* element);
// src: reasoned name
void BSTArray_dtor_15(ArrayHeader* array) {
    if (array->data != 0) {
        if (array->size != 0) {
            size_t count = array->size;
            ArrayElement60* element = array->data;
            do { bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(element); ++element; --count; } while (count != 0);
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(&array->size);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77c60

// @f4 0x141d77cc0
// BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAlloca   bstarray.inl:155
namespace f4m_141d77cd0 {
void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(uint64_t);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTAlignedHeapArrayAllocatorBase_dtor(uint64_t);

void BSTArray_dtor_16(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor((uint64_t)(value1));
        value1 = value1 + 0x48;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTAlignedHeapArrayAllocatorBase_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTAlignedHeapArrayAllocatorBase_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_141d77cd0

// @f4 0x141d77d30
// BSTArray<DeferredPhysicsWorld::ThreadLocalCommands,BSTArrayHeapAllocator>::~BSTArray<DeferredPhysicsWorld::ThreadLocalCommands,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141d77d40 {
extern void DeferredPhysicsWorld_ThreadLocalCommands_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_17(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                DeferredPhysicsWorld_ThreadLocalCommands_dtor(data);
                data += 0xa8;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_141d77d40

// @f4 0x141d77da0
// BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:155
namespace f4m_141d77db0 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_18(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141d77db0

// @f4 0x141d77de0
// BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::~BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141d77df0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_dtor_19(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_DestructItems(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace f4m_141d77df0

// @f4 0x141d77e20
// BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>,BSTArrayHeapAllocator>::~BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141d77e30 {
void BSTArray_Clear_3(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_20(void* apArg1)
{
    BSTArray_Clear_3(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_141d77e30

// @f4 0x141d77fd0
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocator<   bstscattertable.h:1024
namespace f4m_141d77fe0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141d77fe0

// @f4 0x141d78090
// BSTScatterTableBase<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeapAl   bstscattertable.h:1024
namespace f4m_141d780a0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141d780a0

// @f4 0x141d78150
// BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld   bstscattertable.h:1024
namespace f4m_141d78160 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_4(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_3(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_4(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_141d78160

// @f4 0x141d78360
// DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>::~Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>
namespace f4m_141d78370 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An object holding an hkRefPtr<T> at +0x20.  src: reasoned
struct HavokReferenceOwner_141d78370 {
    void ClearReference();

    uint8_t unk000[0x20];
    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
void HavokReferenceOwner_141d78370::ClearReference()
{
    if (object)
        object->removeReference();
    object = 0;
}
}   // namespace f4m_141d78370

// @f4 0x141d78450
// bhkBlockStreamAllocator<2048>::~bhkBlockStreamAllocator<2048>   bhkmemory.h:197
namespace f4m_141d78460 {
// The stream allocator: a vtable, two heap blocks and a pad.  src: reasoned name
struct StreamAllocator {
    void** vtbl;     // +0x00
    char pad08[8];
    void* block10;   // +0x10
    void* block18;   // +0x18
};

// The allocator vtable and the base-object vtable.  src: RTTI
extern "C" void* DAT_142e3d958[];
extern "C" void* DAT_142c4a7c0[];

// The per-thread allocator slot used to free the blocks.  src: reasoned name
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t index);

// Returns one block to the allocator.  src: reasoned name
extern "C" void hkMemoryRouter_alignedFree(void* context, void* block);

// Releases the two blocks and drops to the base vtable.  src: reasoned name
void bhkBlockStreamAllocator_dtor(StreamAllocator* self)
{
    void* first = self->block10;
    self->vtbl = DAT_142e3d958;

    void* thread = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_alignedFree(*reinterpret_cast<void**>(static_cast<char*>(thread) + 0x58), first);

    void* second = self->block18;
    thread = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_alignedFree(*reinterpret_cast<void**>(static_cast<char*>(thread) + 0x58), second);

    self->vtbl = DAT_142c4a7c0;
}
}   // namespace f4m_141d78460

// @f4 0x141d784c0
// hkArray<hknpCharacterProxy::ObjectInteraction,hkContainerHeapAllocator>::~hkArray<hknpCharacterProxy::ObjectInteraction,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141d784d0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141d784d0

// @f4 0x141d78520
// hkArray<hclFullClothJob,hkContainerHeapAllocator>::~hkArray<hclFullClothJob,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141d78530 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141d78530

// @f4 0x141d785d0
// hkRefPtr<hclBSClothParameterizedWindAction>::~hkRefPtr<hclBSClothParameterizedWindAction>   hkrefptr.inl:61
namespace f4m_141d785e0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141d785e0

// @f4 0x141d78630
// hkRefPtr<hclBSWorld>::~hkRefPtr<hclBSWorld>   hkrefptr.inl:61
namespace f4m_141d78640 {
extern "C" long _InterlockedCompareExchange(long volatile* destination, long exchange, long comparand);

// src: reasoned name. Intrusively reference-counted node: a 16-bit count packed next to a
// 16-bit flag word, destroyed through its fourth virtual function when the count reaches zero.
class RefCountedObject {
public:
    virtual void Fn0();
    virtual void Fn1();
    virtual void Fn2();
    virtual void DeleteThis();

    union {
        volatile long m_refCountWord;
        struct {
            uint16_t m_refCount;
            uint16_t m_flags;
        } m_parts;
    };
};

// src: reasoned name. Owner of one reference; clearing it drops the object it held.
class RefCountedHandle {
public:
    void hkRefPtr_dtor_2();

    RefCountedObject* m_ptr;
};

void RefCountedHandle::hkRefPtr_dtor_2()
{
    RefCountedObject* old = m_ptr;
    if (old != 0 && old->m_parts.m_flags != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = old->m_refCountWord;
            newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(&old->m_refCountWord, newValue, oldValue) != oldValue);
        if ((uint16_t)newValue == 0)
            old->DeleteThis();
    }
    m_ptr = 0;
}
}   // namespace f4m_141d78640

// @f4 0x141d78690
// hkRefPtr<hknpScaledConvexShape>::~hkRefPtr<hknpScaledConvexShape>   hkrefptr.inl:61
namespace f4m_141d786a0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor_3(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141d786a0

// @f4 0x141d78700
// bhkCharProxyManager::DeferredHkObjectInteractionsCmd::~DeferredHkObjectInteractionsCmd
namespace f4m_141d78710 {
class Allocator_141d78710 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141d78710 hkContainerHeapAllocator_s_alloc;

struct RecordBuffer_141d78710 {
    uint32_t field00;
    uint32_t unk04;
    void* data;
    uint32_t field10;
    int32_t count;
};

void bhkCharProxyManager_DeferredHkObjectInteractionsCmd_dtor(RecordBuffer_141d78710* buffer)
{
    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 48;
        Allocator_141d78710* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141d78710

// @f4 0x141d787b0
// bhkCharProxyManager::ThreadLocalCharRBDeferredCmds::~ThreadLocalCharRBDeferredCmds
namespace f4m_141d787c0 {
struct Object;

struct Member48_Object
{
	char data[0x10];
};

struct Member58_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	char pad20[0x8];
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	char pad38[0x8];
	unsigned int u40;
	char pad44[0x4];
	Member48_Object k48;
	Member58_Object k58;
};

void BSTArray_Clear_2(void*, unsigned char);
void BSTArrayBase_dtor(void*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void*);

void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(Object* apThis)
{
	BSTArray_Clear_2(&apThis->k48, 1);
	BSTArrayBase_dtor(&apThis->k58);
	BSTAlignedHeapArrayAllocatorBase_dtor(&apThis->k48);
	if (apThis->u30)
	{
	BSTAlignedHeapArrayAllocatorBase_Deallocate(&apThis->u30);
	apThis->u40 = 0;
	}
	BSTArrayBase_dtor(&apThis->u40);
	BSTAlignedHeapArrayAllocatorBase_dtor(&apThis->u30);
	if (apThis->u18)
	{
	BSTAlignedHeapArrayAllocatorBase_Deallocate(&apThis->u18);
	apThis->u28 = 0;
	}
	BSTArrayBase_dtor(&apThis->u28);
	BSTAlignedHeapArrayAllocatorBase_dtor(&apThis->u18);
	if (apThis->u0)
	{
	BSTAlignedHeapArrayAllocatorBase_Deallocate(apThis);
	apThis->u10 = 0;
	}
	BSTArrayBase_dtor(&apThis->u10);
	BSTAlignedHeapArrayAllocatorBase_dtor(apThis);
}
}   // namespace f4m_141d787c0

// @f4 0x141d788f0
// DeferredPhysicsWorld::ThreadLocalCommands::~ThreadLocalCommands
namespace f4m_141d78900 {
// Stand-ins: allocator (Deallocate = BSTAlignedHeapArrayAllocatorBase_Deallocate, dtor = BSTAlignedHeapArrayAllocatorBase_dtor) and size base (dtor = BSTArrayBase_dtor).
class Allocator_FUN_141b11790
{
public:
    ~Allocator_FUN_141b11790() throw();
    void BSTAlignedHeapArrayAllocatorBase_Deallocate() throw();

    void* data;
    uint32_t capacity;
};

struct Base_FUN_141b10fc0 : public BSTArrayBase
{
    ~Base_FUN_141b10fc0() throw();
};

template <class T>
class Array_141d78900 : public Allocator_FUN_141b11790, public Base_FUN_141b10fc0
{
public:
    ~Array_141d78900() throw()
    {
        if (data)
        {
            BSTAlignedHeapArrayAllocatorBase_Deallocate();
            size = 0;
        }
    }
};

// The array at +0x60 is cleared (BSTArray_Clear) before its own destruction.
template <class T>
class ClearedArray_141d78900 : public Allocator_FUN_141b11790, public Base_FUN_141b10fc0
{
public:
    void BSTArray_Clear(bool flag) throw();

    ~ClearedArray_141d78900() throw() { BSTArray_Clear(true); }
};

class Member_FUN_141d78160
{
public:
    ~Member_FUN_141d78160() throw();

    char pad[0x40];
};

class Owner_141d78900
{
public:
    ~Owner_141d78900() throw();

    Array_141d78900<void*> a0;                 // 0x00
    Array_141d78900<void*> a1;                 // 0x18
    Array_141d78900<void*> a2;                 // 0x30
    Array_141d78900<void*> a3;                 // 0x48
    ClearedArray_141d78900<void*> a4;          // 0x60
    char pad78[8];
    Member_FUN_141d78160 m;                    // 0x80
};

Owner_141d78900::~Owner_141d78900() throw()
{
}
}   // namespace f4m_141d78900

// @f4 0x141d789f0
// DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand::~hknpBSScaleConvexShapeCommand
namespace f4m_141d78a00 {
// The vtable slots this function uses.  src: reasoned name
struct RefThing;

struct RefThingVtable
{
    void* m_pUnused[3];
    void (*m_pDeleteThis)(RefThing* aSelf);
};

// The reference-counted thing the owner holds.  src: reasoned name
struct RefThing
{
    RefThingVtable* m_pVtable;      // +0x00
    volatile long m_uiRefAndFlags;  // +0x08 (low 16 bits are the count)
};

// The owner of the reference.  src: reasoned name
struct RefHolder
{
    char pad0[0x20];
    RefThing* m_pField20;  // +0x20
};

// Lowers the low 16-bit count and returns the new whole word.
// src: reasoned name
static __forceinline long DecRef16(volatile long* aValue)
{
    long oldValue;
    long newValue;
    do {
        oldValue = *aValue;
        newValue = (oldValue - 1) ^ oldValue;
        newValue = (newValue & 0xFFFF) ^ oldValue;
    } while (_InterlockedCompareExchange(aValue, newValue, oldValue) != oldValue);
    return newValue;
}

// Drops the held reference, deleting the thing when its count reaches zero.
// src: reasoned name
void DeferredPhysicsWorld_hknpBSScaleConvexShapeCommand_dtor(RefHolder* self)
{
    RefThing* thing = self->m_pField20;
    if (thing && *(unsigned short*)((char*)thing + 0x0A) != 0)
    {
        long value = DecRef16(&thing->m_uiRefAndFlags);
        if ((value & 0xFFFF) == 0)
            thing->m_pVtable->m_pDeleteThis(thing);
    }
    self->m_pField20 = NULL;
}
}   // namespace f4m_141d78a00

// @f4 0x141d78a80
// hknpBSWorld::~hknpBSWorld   bhkworld.h:163
namespace f4m_141d78a90 {
class AllocatorHeap_141d78a90
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* data, int size);
};

extern AllocatorHeap_141d78a90 hkContainerHeapAllocator_s_alloc;

class hknpBSWorldBase_FUN_1414bbf50
{
public:
    virtual ~hknpBSWorldBase_FUN_1414bbf50() throw();
    char pad08[0x6e8 - 8];
};

struct Member_FUN_140639f50
{
    ~Member_FUN_140639f50() throw();
    char data[0x30];
};

enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct Array_141d78a90
{
    ~Array_141d78a90() throw()
    {
        if (!(flags & DONT_DEALLOCATE_FLAG))
        {
            AllocatorHeap_141d78a90& heap = hkContainerHeapAllocator_s_alloc;
            heap.Free(data, count * 8 + 8);
        }
    }
    void* data;         // 0x718
    int flags;          // 0x720
    int count;          // 0x724
};

class hknpBSWorld : public hknpBSWorldBase_FUN_1414bbf50
{
public:
    virtual ~hknpBSWorld() throw();

    Member_FUN_140639f50 member;    // 0x6e8
    Array_141d78a90 array;
};

hknpBSWorld::~hknpBSWorld() throw()
{
}
}   // namespace f4m_141d78a90

// @f4 0x141d78b50
// hkSignal2<hknpWorld *,hknpBodyManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpBodyManager *)>::operator new   hksignalslots.hxx:37
namespace f4m_141d78b60 {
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
void* hkSignal2_GlobalSlot_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141d78b60

// @f4 0x141d78b80
// hkSignal2<hknpWorld *,hknpConstraintManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpConstraintManager *)>::operator new   hksignalslots.hxx:37
namespace f4m_141d78b90 {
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
void* hkSignal2_GlobalSlot_op_new_2()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141d78b90

// @f4 0x141d78bb0
// hkSignal2<hknpWorld *,hknpMotionManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpMotionManager *)>::operator new   hksignalslots.hxx:37
namespace f4m_141d78bc0 {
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
void* hkSignal2_GlobalSlot_op_new_3()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141d78bc0

// @f4 0x141d78be0
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<bhkTrapListener,void (__cdecl bhkTrapListener::*)(hknpWorld *,hknpBodyId)>::operator new   hksignalslots.hxx:51
namespace f4m_141d78bf0 {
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
}   // namespace f4m_141d78bf0

// @f4 0x141d78c10
// hkSignal2<hknpWorld *,hknpSolverData *>::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpSolverData *)>::operator new   hksignalslots.hxx:51
namespace f4m_141d78c20 {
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
void* hkSignal2_MemberSlot_op_new_2()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141d78c20

// @f4 0x141d78c40
// hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpConstraintCinfo   hksignalslots.hxx:51
namespace f4m_141d78c50 {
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
void* hkSignal3_MemberSlot_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141d78c50

// @f4 0x141d78c70
// hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraint   hksignalslots.hxx:51
namespace f4m_141d78c80 {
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
void* hkSignal2_MemberSlot_op_new_3()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141d78c80

// @f4 0x141d78ca0
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpBodyId)>::operator new   hksignalslots.hxx:51
namespace f4m_141d78cb0 {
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
void* hkSignal2_MemberSlot_op_new_4()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141d78cb0

// @f4 0x141d78ce0
// hclSimpleWindAction::operator new   hclsimplewindaction.h:24
namespace f4m_141d78cf0 {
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
void* hclSimpleWindAction_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d78cf0

// @f4 0x141d78d10
// hclWorld::operator new   hclworld.h:28
namespace f4m_141d78d20 {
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
void* hclWorld_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d78d20

// @f4 0x141d78d40
// hkBlockStreamAllocator::operator new   hkblockstreamallocator.h:18
namespace f4m_141d78d50 {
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
void* hkBlockStreamAllocator_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d78d50

// @f4 0x141d78d80
// hkTaskQueue::operator new   hktaskqueue.h:120
namespace f4m_141d78d90 {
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
void* hkTaskQueue_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d78d90

// @f4 0x141d78db0
// hkbnpPhysicsInterface::operator new   hkbnpphysicsinterface.h:54
namespace f4m_141d78dc0 {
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
void* hkbnpPhysicsInterface_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d78dc0

// @f4 0x141d78de0
// hknpBSBroadPhaseConfig::operator new   hknpbsbroadphaseconfig.h:75
namespace f4m_141d78df0 {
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
void* hknpBSBroadPhaseConfig_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d78df0

// @f4 0x141d78e20
// hknpBSWorld::operator new   bhkworld.h:158
namespace f4m_141d78e30 {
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
void* hknpBSWorld_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d78e30

// @f4 0x141d78e70
// hknpPhysicsSystem::operator new   hknpphysicssystem.h:125
namespace f4m_141d78e80 {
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
void* hknpPhysicsSystem_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d78e80

// @f4 0x141d78ea0
// DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>::operator delete   bhkworld.cpp:2992
namespace f4m_141d78eb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DeferredPhysicsWorld_Command_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141d78eb0

// @f4 0x141d78ee0
// hkSignal2<hknpWorld *,hknpBodyManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpBodyManager *)>::operator delete   hksignalslots.hxx:37
namespace f4m_141d78ef0 {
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
void hkSignal2_GlobalSlot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141d78ef0

// @f4 0x141d78f20
// hkSignal2<hknpWorld *,hknpConstraintManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpConstraintManager *)>::operator delete   hksignalslots.hxx:37
namespace f4m_141d78f30 {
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
void hkSignal2_GlobalSlot_op_delete_2(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141d78f30

// @f4 0x141d78f60
// hkSignal2<hknpWorld *,hknpMotionManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpMotionManager *)>::operator delete   hksignalslots.hxx:37
namespace f4m_141d78f70 {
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
void hkSignal2_GlobalSlot_op_delete_3(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141d78f70

// @f4 0x141d78fa0
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<bhkTrapListener,void (__cdecl bhkTrapListener::*)(hknpWorld *,hknpBodyId)>::operator delete   hksignalslots.hxx:51
namespace f4m_141d78fb0 {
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
}   // namespace f4m_141d78fb0

// @f4 0x141d78fe0
// hkSignal2<hknpWorld *,hknpSolverData *>::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpSolverData *)>::operator delete   hksignalslots.hxx:51
namespace f4m_141d78ff0 {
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
}   // namespace f4m_141d78ff0

// @f4 0x141d79020
// hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpConstraintCinfo   hksignalslots.hxx:51
namespace f4m_141d79030 {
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
void hkSignal3_MemberSlot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141d79030

// @f4 0x141d79060
// hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraint   hksignalslots.hxx:51
namespace f4m_141d79070 {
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
void hkSignal2_MemberSlot_op_delete_3(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141d79070

// @f4 0x141d790a0
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpBodyId)>::operator delete   hksignalslots.hxx:51
namespace f4m_141d790b0 {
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
void hkSignal2_MemberSlot_op_delete_4(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141d790b0

// @f4 0x141d790f0
// hkSignal2<hknpWorld *,hknpBodyManager *>::Slot::operator delete   hksignalslots.hxx:19
namespace f4m_141d79100 {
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
void hkSignal2_Slot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141d79100

// @f4 0x141d79130
// hkSignal2<hknpWorld *,hknpConstraintManager *>::Slot::operator delete   hksignalslots.hxx:19
namespace f4m_141d79140 {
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
void hkSignal2_Slot_op_delete_2(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141d79140

// @f4 0x141d79170
// hkSignal2<hknpWorld *,hknpMotionManager *>::Slot::operator delete   hksignalslots.hxx:19
namespace f4m_141d79180 {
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
void hkSignal2_Slot_op_delete_3(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141d79180

// @f4 0x141d791b0
// hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::Slot::operator delete   hksignalslots.hxx:19
namespace f4m_141d791c0 {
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
void hkSignal3_Slot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141d791c0

// @f4 0x141d791f0
// bhkWorld::operator delete   bhkworld.h:334
namespace f4m_141d79200 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkWorld_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141d79200

// @f4 0x141d79230
// hclWorld::operator delete   hclworld.h:28
namespace f4m_141d79240 {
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
void hclWorld_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141d79240

// @f4 0x141d79280
// hknpBSShapeCodec::operator delete   hknpbsshapecodec.h:35
namespace f4m_141d79290 {
// Header Havok puts in front of every reference-counted allocation; the allocator remembers the
// block size there.
// src: PDB 1.10.155 hkReferencedObject
struct hkReferencedObject
{
    unsigned char padding[0xa];
    unsigned short m_memSizeAndFlags;
};

// src: PDB 1.10.155 hkMemoryAllocator
struct hkMemoryAllocator
{
    virtual void* blockAlloc(int numBytes);
    virtual void* fastBlockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// The per-thread router; only its heap allocator is used here.
// src: PDB 1.10.155 hkMemoryRouter
struct hkMemoryRouter
{
    unsigned char stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

extern "C"
{
    extern unsigned hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

// src: PDB 1.10.155 hknpBSShapeCodec::operator delete
void __fastcall hknpBSShapeCodec_op_delete(hkReferencedObject* p, unsigned __int64 nbytes)
{
    unsigned int size = (unsigned int)nbytes;
    if (p->m_memSizeAndFlags != (unsigned short)0xffff)
        size = p->m_memSizeAndFlags;

    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    router->m_heap->blockFree(p, (int)size);
}
}   // namespace f4m_141d79290

// @f4 0x141d792d0
// hknpBSWorld::operator delete   bhkworld.h:158
namespace f4m_141d792e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// hknpBSWorld_op_delete: frees a block through the current thread's allocator, using the block's
// recorded size unless it is unknown (0xFFFF), in which case the caller's size is used.

struct ThreadAllocator
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Free(void* a_block, unsigned int a_size);
};

struct ThreadMemoryContext
{
    unsigned char pad00[0x58];
    ThreadAllocator* allocator;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct SizedBlock
{
    void hknpBSWorld_op_delete(unsigned long long a_size);

    unsigned char pad00[0xa];
    unsigned short recordedSize;
};

void SizedBlock::hknpBSWorld_op_delete(unsigned long long a_size)
{
    if (recordedSize != 0xffff) {
        a_size = recordedSize;
    }
    ThreadMemoryContext* context = static_cast<ThreadMemoryContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    context->allocator->Free(this, static_cast<unsigned int>(a_size));
}
}   // namespace f4m_141d792e0

// @f4 0x141d79320
// hknpBackfaceCollisionModifier::operator delete   hknpbackfacecollisionmodifier.h:39
namespace f4m_141d79330 {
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
void hknpBackfaceCollisionModifier_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_141d79330

// @f4 0x141d79360
// BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>::operator=   bsautolock.h:118
namespace f4m_141d79370 {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

struct Cls_141d79370 {
    void* ptr;
};

extern "C" Cls_141d79370* BSAutoLock_op_assign(Cls_141d79370* self, void* value)
{
    if (value != self->ptr) {
        BSReadWriteLock_LockForRead(value);
        if (self->ptr != nullptr) {
            BSReadWriteLock_UnlockRead(self->ptr);
        }
        self->ptr = value;
    }
    return self;
}
}   // namespace f4m_141d79370

// @f4 0x141d79410
// hknpBodyQuality::operator==   hknpbodyquality.inl:11
namespace f4m_141d79420 {
int hkString_memCmp(const void* a, const void* b, unsigned long long size);

// src: reasoned; true when the 16-byte values compare equal through hkString_memCmp. Name unknown.
bool hknpBodyQuality_op_equals(const void* a, const void* b)
{
    return hkString_memCmp(a, b, 0x10) == 0;
}
}   // namespace f4m_141d79420

// @f4 0x141d796f0
// BSTSetBase<BSTSetTraits<hknpBSWorld *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_7f50d2d3ba789759cae9318b2c922824> >::operator()   bstset.h:155
namespace f4m_141d79700 {
// A Havok reference-counted object.  src: modding community (hkReferencedObject)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject();

    void removeReference() {
        if (memSizeAndFlags != 0) {
            long old;
            long updated;
            do {
                old = referenceCount;
                updated = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&referenceCount, updated, old) != old);
            if (static_cast<uint16_t>(updated) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        volatile long referenceCount;
        struct {
            uint16_t count;
            uint16_t memSizeAndFlags;
        };
    };
};

// A read/write lock.  src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    void UnlockWrite();

    uint64_t unk00;
};

class LockedObject : public hkReferencedObject {
public:
    uint8_t unk10[0x6c8];
    BSReadWriteLock lock;
};

// Unlocks the object and drops a reference; always continues.
uint32_t BSTSetBase_SetForEachConstShimFunctor_op_call(void* unused, LockedObject** object) {
    LockedObject* locked = *object;
    locked->lock.UnlockWrite();
    locked->removeReference();
    return 1;
}
}   // namespace f4m_141d79700

// @f4 0x141d79740
// BSTSetBase<BSTSetTraits<hknpBSWorld *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_dfcf8f7c4caefce714415872774ce214> >::operator()   bstset.h:155
namespace f4m_141d79750 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void BSReadWriteLock_LockForWrite(unsigned __int64);

unsigned int BSTSetBase_SetForEachConstShimFunctor_op_call_2(void*, Arg1* apArg1)
{
	BSReadWriteLock_LockForWrite(apArg1->u0 + 0x6d8);
	return 1;
}
}   // namespace f4m_141d79750

// @f4 0x141d79760
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_141d79770 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTArray_dtor_21(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTArray_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTArray_dtor_21(apArg1, apArg2);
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
}   // namespace f4m_141d79770

// @f4 0x141d797c0
// BSTScatterTableEntry<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141d797d0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object141d797d0 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object141d797d0* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object141d797d0* Object141d797d0::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141d797d0

// @f4 0x141d79810
// BSTScatterTableEntry<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141d79820 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141d79820

// @f4 0x141d79860
// BSTScatterTableEntry<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_141d79870 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141d79870

// @f4 0x141d798b0
// DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>::`scalar deleting destructor'
namespace f4m_141d798c0 {
union PackedReferenceCounts
{
    long value;
    struct
    {
        unsigned int references : 16;
        unsigned int flags : 16;
    } parts;
};

struct PackedReferenceObject
{
    void** vtable;
    PackedReferenceCounts counts;
};

extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);
extern void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// src: reasoned name; releases a packed reference and optionally frees its aligned owner.
void* DestroyPackedReferenceOwner(void* owner, unsigned int flags)
{
    PackedReferenceObject** slot = reinterpret_cast<PackedReferenceObject**>(
        static_cast<char*>(owner) + 0x20);
    PackedReferenceObject* object = *slot;
    if (object && object->counts.parts.flags) {

        PackedReferenceCounts expected;
        PackedReferenceCounts desired;
        do {
            expected.value = object->counts.value;
            desired = expected;
            --desired.parts.references;
        } while (_InterlockedCompareExchange(&object->counts.value,
                    desired.value, expected.value) != expected.value);
        if (!desired.parts.references) {
            typedef void (*Release)(PackedReferenceObject*);
            ((Release)object->vtable[3])(object);
        }
    }
    *slot = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, owner, true);
    }
    return owner;
}
}   // namespace f4m_141d798c0

// @f4 0x141d79950
// hkSignal2<hknpWorld *,hknpBodyManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpBodyManager *)>::`scalar deleting destructor'
namespace f4m_141d79960 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpBodyManagerGlobalSlotVoidCdeclHknpWorldHknpBodyManager; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpBodyManagerGlobalSlotVoidCdeclHknpWorldHknpBodyManager(void* object, uint32_t flags) {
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
}   // namespace f4m_141d79960

// @f4 0x141d79990
// hkSignal2<hknpWorld *,hknpConstraintManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpConstraintManager *)>::`scalar deleting destructor'
namespace f4m_141d799a0 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpConstraintManagerGlobalSlotVoidCdeclHknpWorldHknpConstraintManager; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpConstraintManagerGlobalSlotVoidCdeclHknpWorldHknpConstraintManager(void* object, uint32_t flags) {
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
}   // namespace f4m_141d799a0

// @f4 0x141d799d0
// hkSignal2<hknpWorld *,hknpMotionManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpMotionManager *)>::`scalar deleting destructor'
namespace f4m_141d799e0 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpMotionManagerGlobalSlotVoidCdeclHknpWorldHknpMotionManager; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpMotionManagerGlobalSlotVoidCdeclHknpWorldHknpMotionManager(void* object, uint32_t flags) {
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
}   // namespace f4m_141d799e0

// @f4 0x141d79a10
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<bhkTrapListener,void (__cdecl bhkTrapListener::*)(hknpWorld *,hknpBodyId)>::`scalar deleting destructor'
namespace f4m_141d79a20 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfbhkTrapListener; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfbhkTrapListener(void* object, uint32_t flags) {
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
}   // namespace f4m_141d79a20

// @f4 0x141d79a50
// hkSignal2<hknpWorld *,hknpSolverData *>::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpSolverData *)>::`scalar deleting destructor'
namespace f4m_141d79a60 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpBSWorld; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpBSWorld(void* object, uint32_t flags) {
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
}   // namespace f4m_141d79a60

// @f4 0x141d79a90
// hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpConstraintCinfo
namespace f4m_141d79aa0 {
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
void* hkSignal3_MemberSlot_scalar_deleting_destructor(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141d79aa0

// @f4 0x141d79ad0
// hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraint
namespace f4m_141d79ae0 {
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
}   // namespace f4m_141d79ae0

// @f4 0x141d79b10
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpBodyId)>::`scalar deleting destructor'
namespace f4m_141d79b20 {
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
void* hkSignal2_MemberSlot_scalar_deleting_destructor_2(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141d79b20

// @f4 0x141d79b50
// bhkBlockStreamAllocator<2048>::`scalar deleting destructor'
namespace f4m_141d79b60 {
struct Object;
struct Result0;
struct Result2;
struct Result4;
class Type4_58;

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
};

struct Result0
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Result2
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Result4
{
	char pad00[0x58];
	Type4_58* p58;
};

class Type4_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* DAT_142e3d958[];
extern void* DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void hkMemoryRouter_alignedFree(unsigned __int64, unsigned __int64);

Object* bhkBlockStreamAllocator_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	unsigned __int64 v0 = apThis->u10;
	apThis->pVtable = DAT_142e3d958;
	Result0* r0 = (Result0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	hkMemoryRouter_alignedFree(r0->u58, v0);
	unsigned __int64 v1 = apThis->u18;
	Result2* r2 = (Result2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	hkMemoryRouter_alignedFree(r2->u58, v1);
	apThis->pVtable = DAT_142c4a7c0;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v2 = apThis->ua;
	unsigned int v3;
	v3 = 0x38;
	if ((unsigned short)v2 != 0xffff)
	{
	v3 = (unsigned short)v2;
	}
	Result4* r4 = (Result4*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r4->p58->V2(apThis, v3);
	}
	return apThis;
}
}   // namespace f4m_141d79b60

// @f4 0x141d79c00
// hkRefPtr<hclBSClothParameterizedWindAction>::`scalar deleting destructor'
namespace f4m_141d79c10 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141d79c10 {
    hkRefPtr_141d79c10& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_141d79c10& hkRefPtr_141d79c10::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_141d79c10

// @f4 0x141d79c70
// bhkCharProxyManager::DeferredHkObjectInteractionsCmd::`scalar deleting destructor'
namespace f4m_141d79c80 {
// Reference: saved FNV hkpcharacterproxy.cpp owned-array teardown; target stride48, global allocator, and independent outer MemoryManager release.
struct Entry {unsigned __int64 field0,field8,field10,field18,field20,field28;};
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void Free(void*,unsigned);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Array {Entry* data;int count;unsigned capacity;void Clear(Allocator* allocator){unsigned cap=capacity;count=0;if((cap&0x80000000)==0)allocator->Free(data,(cap&0x3fffffff)*sizeof(Entry));data=0;capacity=0x80000000;}};
struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;
struct Object {void* field0;Array entries;Object* bhkCharProxyManager_DeferredHkObjectInteractionsCmd_scalar_deleting_destructor(unsigned);};
Object* Object::bhkCharProxyManager_DeferredHkObjectInteractionsCmd_scalar_deleting_destructor(unsigned flags){entries.Clear(&hkContainerHeapAllocator_s_alloc);if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_141d79c80

// @f4 0x141d79d00
// hkSignal2<hknpWorld *,hknpBodyManager *>::Slot::`scalar deleting destructor'
namespace f4m_141d79d10 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpBodyManagerSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpBodyManagerSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141d79d10

// @f4 0x141d79d40
// hkSignal2<hknpWorld *,hknpConstraintManager *>::Slot::`scalar deleting destructor'
namespace f4m_141d79d50 {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);
extern uint32_t hkMemoryRouter_s_memoryRouter;

class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int32_t bytes);
    virtual void BlockFree(void* block, int32_t bytes);
};

struct StackAllocator
{
    void* dispatch;
    void* implementation;
    int32_t slabSize;
    void* cursor;
    void* limit;
    void* firstNonLifoEnd;
    void* cachedEmptySlab;
    MemoryAllocator* slabAllocator;
    MemoryAllocator* largeAllocator;
    MemoryAllocator* internalAllocator;
};

struct MemoryRouter
{
    StackAllocator stack;
    MemoryAllocator* temporary;
    MemoryAllocator* heap;
};

class hkSlot
{
public:
    virtual ~hkSlot() throw() {}

    hkSlot* next;
    void* callbackOwner;
    hkSlot* hkSignal2_Slot_scalar_deleting_destructor(uint32_t deleteFlags);
};

hkSlot* hkSlot::hkSignal2_Slot_scalar_deleting_destructor(uint32_t deleteFlags)
{
    this->hkSlot::~hkSlot();
    if (deleteFlags & 1)
    {
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->BlockFree(this, sizeof(hkSlot));
    }
    return this;
}
}   // namespace f4m_141d79d50

// @f4 0x141d79d80
// hkSignal2<hknpWorld *,hknpMotionManager *>::Slot::`scalar deleting destructor'
namespace f4m_141d79d90 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpMotionManagerSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpMotionManagerSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141d79d90

// @f4 0x141d79dc0
// hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::Slot::`scalar deleting destructor'
namespace f4m_141d79dd0 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal3HknpWorldHknpConstraintCinfoConstHkHandleUnsignedInt2147483647HknpConstraintIdDiscriminantSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal3HknpWorldHknpConstraintCinfoConstHkHandleUnsignedInt2147483647HknpConstraintIdDiscriminantSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141d79dd0

// @f4 0x141d79e00
// bhkCharProxyManager::ThreadLocalCharRBDeferredCmds::`scalar deleting destructor'
namespace f4m_141d79e10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(void*, int);

void* bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(apArg1, apArg2);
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
}   // namespace f4m_141d79e10

// @f4 0x141d79e60
// bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::`scalar deleting destructor'
namespace f4m_141d79e70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(void*, int);

void* bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(apArg1, apArg2);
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
}   // namespace f4m_141d79e70

// @f4 0x141d79ec0
// DeferredPhysicsWorld::ThreadLocalCommands::`scalar deleting destructor'
namespace f4m_141d79ed0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void DeferredPhysicsWorld_ThreadLocalCommands_dtor(void*, int);

void* DeferredPhysicsWorld_ThreadLocalCommands_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    DeferredPhysicsWorld_ThreadLocalCommands_dtor(apArg1, apArg2);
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
}   // namespace f4m_141d79ed0

// @f4 0x141d79f20
// bhkCharProxyManager::`scalar deleting destructor'
namespace f4m_141d79f30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharProxyManager_dtor(void*, int);

void* bhkCharProxyManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkCharProxyManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_141d79f30

// @f4 0x141d79f80
// bhkCharRigidBodyManager::`scalar deleting destructor'
namespace f4m_141d79f90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharRigidBodyManager_dtor(void*, int);

void* bhkCharRigidBodyManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkCharRigidBodyManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_141d79f90

// @f4 0x141d79fe0
// bhkMultithreadedSystem::`scalar deleting destructor'
namespace f4m_141d79ff0 {
// Data and callees, by address.
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void bhkMultithreadedSystem_dtor(void* self);
void MemoryManager_UpdateInitState(void* pool, void* initState);
void MemoryManager_Deallocate(void* pool, void* block, int zero);

// Runs the object's teardown; when bit 0 of flags is set, releases the block through the shared pool.
// Returns the object pointer.
void* bhkMultithreadedSystem_scalar_deleting_destructor(void* self, uint32_t flags) {
    bhkMultithreadedSystem_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141d79ff0

// @f4 0x141d7a040
// bhkWorld::`scalar deleting destructor'
namespace f4m_141d7a050 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void bhkWorld_dtor(void*, int);

void* bhkWorld_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkWorld_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141d7a050

// @f4 0x141d7a0a0
// hclBSWorld::`scalar deleting destructor'
namespace f4m_141d7a0b0 {
void hclWorld_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBSWorld; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBSWorld(void* object, uint32_t flags) {
    hclWorld_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 168 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141d7a0b0

// @f4 0x141d7a100
// hknpBSShapeCodec::`scalar deleting destructor'
namespace f4m_141d7a110 {
// src: PC_PDB_2019 0x141d7a110
// hknpBSShapeCodec is the shape tag codec the Havok world installs: a reference counted
// hknpShapeTagCodec that is also a static singleton. Its deleting destructor releases the
// singleton and, when the delete flag is set, returns the storage to Havok's thread-local
// memory router, using the allocation size recorded in the object header (0xFFFF means the
// object was allocated as a plain block of its own size).

extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index
extern void* DAT_1465434b8;          // hknpBSShapeCodec* pinstanceS
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);                 // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);      // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() { }
};

class hknpShapeTagCodec : public hkBaseObject
{
public:
    virtual ~hknpShapeTagCodec() { }

    unsigned short m_refCount;    // +0x08
    unsigned short m_memSize;     // +0x0a
    unsigned int m_unk0c;         // +0x0c
    unsigned char m_type;         // +0x10
};

template <class T>
class BSTSingletonSDM
{
};

class hknpBSShapeCodec : public hknpShapeTagCodec, public BSTSingletonSDM<hknpBSShapeCodec>
{
public:
    virtual ~hknpBSShapeCodec()
    {
        DAT_1465434b8 = 0;
    }

    unsigned int m_unk18;   // +0x18, the class occupies 0x20 bytes

    static void operator delete(void* p, unsigned __int64 nbytes)
    {
        unsigned int numBytes = (unsigned int)nbytes;
        unsigned short recorded = ((hknpBSShapeCodec*)p)->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(p, numBytes);
    }
};

// The codec's storage; destroying it releases the singleton.
hknpBSShapeCodec g_shapeCodec;
}   // namespace f4m_141d7a110

// @f4 0x141d7a170
// hknpBSWorld::`scalar deleting destructor'
namespace f4m_141d7a180 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[2];
    unsigned short ma; // +0xa
    uint8_t padc[0x6dc];
    unsigned char m6e8; // +0x6e8
    uint8_t pad6e9[0x2f];
    void* m718; // +0x718
    int m720; // +0x720
    int m724; // +0x724
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf1() throw();
    virtual void vf0();
    virtual void* vf2(void*, int);
};

extern int32_t hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142e3d540[];
extern bool hkContainerHeapAllocator_s_alloc[];
void* BSTScatterTableBase_dtor_4(void*);
void* hknpWorld_dtor(void*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hknpBSWorld_scalar_deleting_destructor(Object* apArg1, unsigned int apArg2)
{
    apArg1->m0 = DAT_142e3d540;
    if (0 == ((&apArg1->m720)[0] & 0x80000000))
    {
        auto t1 = (Object2*)hkContainerHeapAllocator_s_alloc;
        auto t2 = apArg1->m718;
        (t1)->vf2(t2, apArg1->m724 * 8 + 8);
    }
    BSTScatterTableBase_dtor_4(&apArg1->m6e8);
    hknpWorld_dtor(apArg1);
    int value7 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value4 = 0x730;
        if (apArg1->ma != 0xffff)
        {
            value4 = apArg1->ma;
        }
        Object3* __restrict result4 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result4->m58->vf2(apArg1, value4);
        value7 = value4;
    }
    return apArg1;
}
}   // namespace f4m_141d7a180

// @f4 0x141d7a220
// hknpBackfaceCollisionModifier::`scalar deleting destructor'
namespace f4m_141d7a230 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142cbe828[];
extern uint64_t DAT_1459d6e00;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBackfaceCollisionModifier_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  DAT_1459d6e00 = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142cbe828);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_141d7a230

// @f4 0x141d7a270
// BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_141d7a280 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_141d7a280

// @f4 0x141d7a350
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:602
namespace f4m_141d7a360 {
extern "C" void* DAT_142c6b140;
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

struct Cls_141d7a360 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
};

extern "C" void BSTArray_Add_2(Cls_141d7a360* self, const __m128* item)
{
    struct {
        void* vtable;
        Cls_141d7a360* allocator;
    } functor;
    functor.vtable = &DAT_142c6b140;
    functor.allocator = self;
    uint32_t index = BSTArrayBase_AddUninitialized(&self->base, *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), self->capacity, 0x20);
    __m128* dest = reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(self->data) + (static_cast<uint64_t>(index) << 5));
    if (dest != nullptr) {
        __m128 a = item[0];
        dest[0] = a;
        __m128 b = item[1];
        dest[1] = b;
    }
}
}   // namespace f4m_141d7a360

// @f4 0x141d7a3b0
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:602
namespace f4m_141d7a3c0 {
class hknpBSWorld;

struct __declspec(align(16)) hknpSetBodyPositionCommand {
    uint32_t m0;
    uint32_t m1;
    uint32_t m2;
    uint32_t m3;
    __m128 m4;
};

namespace DeferredPhysicsWorld {
template <class T>
struct Command {
    T NPCommand;
    hknpBSWorld* pPhysicsWorld;
};
}

template <int N>
struct BSTAlignedHeapArrayAllocator {
    class Allocator {
    public:
        void* data;
        uint32_t capacity;
    };

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(Allocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();
        Allocator* allocator;
    };
};

typedef DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand> Cmd;
typedef BSTAlignedHeapArrayAllocator<16>::Allocator Alloc;
typedef BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor Functor;

// BSTArray layout: the allocator is the primary base at offset 0; BSTArrayBase is the
// secondary base at offset 16 (the vptr and data pointer occupy the first 16 bytes).
struct MyArray : Alloc, BSTArrayBase {
    uint32_t Add(Cmd&& amValue);
};

// src: PC_PDB_2019 0x141d7a3c0
uint32_t MyArray::Add(Cmd&& amValue)
{
    Functor functor(static_cast<Alloc*>(this));
    uint32_t index = this->BSTArrayBase::AddUninitialized(functor, capacity, sizeof(Cmd));
    Cmd* item = (Cmd*)data + index;
    if (item) {
        memcpy(&item->NPCommand.m0, &amValue.NPCommand.m0, 16);
        item->NPCommand.m4 = amValue.NPCommand.m4;
        item->pPhysicsWorld = amValue.pPhysicsWorld;
    }
    return index;
}
}   // namespace f4m_141d7a3c0

// @f4 0x141d7a430
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:602
namespace f4m_141d7a440 {
class hkCommand {
public:
    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    hkEnum<enum PrimaryType,unsigned char> m_primaryType;
    unsigned short m_secondaryType;
};
struct hknpBodyId { unsigned int m_serialAndIndex; };
class hknpApiCommand : public hkCommand { public: hknpBodyId m_bodyId; };


namespace hknpActivationBehavior { enum Enum { ACTIVATE=0 }; }
struct hknpSetBodyTransformCommand : hknpApiCommand {
    hknpActivationBehavior::Enum m_activationBehavior;
    hkTransformf m_transform;
};
class hknpBSWorld;
class DeferredPhysicsWorld { public: template<class T> struct Command { T NPCommand; hknpBSWorld* pPhysicsWorld; }; };
template<int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
    class AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
    public:
        AllocatorFunctor(Allocator* value):allocator(value){}
        bool Allocate(unsigned int count,unsigned int itemSize);
        bool Reallocate(unsigned int minCount,unsigned int frontCount,unsigned int shiftCount,unsigned int backCount,unsigned int itemSize);
        void Deallocate();
        Allocator* allocator;
    };
};
template<int Alignment> class BSTAlignedHeapArrayAllocator<Alignment>::Allocator {
public: void* data; unsigned int capacity;
};
template<class T,class Allocator> class BSTArray : public Allocator, public BSTArrayBase { public: unsigned int Add(T&& amValue); };
// src: PC_PDB_2019 0x141d7a440
template<> unsigned int BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>&& amValue) {
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(this);
    const unsigned int index=AddUninitialized(allocator,capacity,sizeof(DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>));
    new (static_cast<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>*>(data)+index)
        DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>(static_cast<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>&&>(amValue));
    return index;
}


}   // namespace f4m_141d7a440

// @f4 0x141d7a4d0
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:602
namespace f4m_141d7a4e0 {
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator
    {
    public:
        void* data;             // 0x00
        uint32_t capacity;      // 0x08
    };

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(Allocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        Allocator* allocator;
    };
};

struct hkVector4f
{
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};

class hknpBSWorld;

struct hknpSetBodyVelocityCommand
{
    hknpSetBodyVelocityCommand(const hknpSetBodyVelocityCommand& o) throw()
        : m_a(o.m_a), m_b(o.m_b), m_c(o.m_c), m_linearVelocity(o.m_linearVelocity), m_angularVelocity(o.m_angularVelocity) {}
    uint32_t m_a;                   // 0x00
    uint32_t m_b;                   // 0x04
    uint32_t m_c;                   // 0x08
    hkVector4f m_linearVelocity;    // 0x10
    hkVector4f m_angularVelocity;   // 0x20
};

namespace DeferredPhysicsWorld
{
    template <class T>
    struct Command
    {
        Command(const Command& o) throw() : NPCommand(o.NPCommand), pPhysicsWorld(o.pPhysicsWorld) {}
        T NPCommand;                // 0x00
        hknpBSWorld* pPhysicsWorld; // 0x30
    };
}

template <class T, class A>
class BSTArray : public A
{
public:
    uint32_t Add(T&& amValue);
    BSTArrayBase base;      // 0x10
};

// src: PC_PDB_2019 0x141d7a4e0
template <class T, class A>
uint32_t BSTArray<T, A>::Add(T&& amValue)
{
    typename BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(this);
    uint32_t index = base.AddUninitialized(functor, this->capacity, sizeof(T));
    T* p = &static_cast<T*>(this->data)[index];
    new (p) T(amValue);
    return index;
}

template class BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>;
}   // namespace f4m_141d7a4e0

// @f4 0x141d7a560
// BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0>::Add   bstlocklessqueue.h:218
namespace f4m_141d7a570 {
struct LockFreeQueue_141d7a570 {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_141d7a570::BSTLocklessQueue_PtrMultiProdCons_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xfff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xfff] = item;
    long tail = writeTail;
    if (items[tail & 0xfff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xfff]);
    }
}
}   // namespace f4m_141d7a570

// @f4 0x141d7a640
// BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d7a650 {
struct BhkIWorldStepListener;  // bhkIWorldStepListener

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkIWorldStepListenerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkIWorldStepListener*));
}
}   // namespace f4m_141d7a650

// @f4 0x141d7a680
// BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d7a690 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize40(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x40);
}
}   // namespace f4m_141d7a690

// @f4 0x141d7a6c0
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d7a6d0 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize20(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x20);
}
}   // namespace f4m_141d7a6d0

// @f4 0x141d7a700
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d7a710 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize30(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x30);
}
}   // namespace f4m_141d7a710

// @f4 0x141d7a740
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d7a750 {
// Heap block of a BSTArray aligned to N bytes.  src: RTTI
template <uint32_t N>
class BSTAlignedHeapArrayAllocator
{
public:
	struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor  // src: RTTI
	{
		AllocatorFunctor(BSTAlignedHeapArrayAllocator* a_allocator) : allocator(a_allocator) {}
		bool Allocate(uint32_t count, uint32_t itemSize);
		bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
		void Deallocate();

		BSTAlignedHeapArrayAllocator* allocator;
	};

	void*    data;      // 00
	uint32_t capacity;  // 08
};

// src: reasoned - BSTArray of 0x60-byte elements (16-byte aligned heap): append one uninitialized element.
struct AlignedElementArray
{
	uint32_t BSTArray_AddUninitialized();

	BSTAlignedHeapArrayAllocator<16> allocator;  // 00
	BSTArrayBase                     base;       // 10
};

uint32_t AlignedElementArray::BSTArray_AddUninitialized()
{
	uint32_t capacity = allocator.capacity;
	BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(&allocator);
	return base.AddUninitialized(functor, capacity, 0x60);
}
}   // namespace f4m_141d7a750

// @f4 0x141d7a780
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d7a790 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize40_141d7a790(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x40);
}
}   // namespace f4m_141d7a790

// @f4 0x141d7a800
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_141d7a810 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141d7a810

// @f4 0x141d7a960
// BSTArray<bhkCharProxyController *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d7a970 {
struct BhkCharProxyController;  // bhkCharProxyController

// BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>
struct BhkCharProxyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkCharProxyControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d7a970

// @f4 0x141d7a990
// BSTArray<bhkCharRigidBodyController *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d7a9a0 {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkCharRigidBodyControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d7a9a0

// @f4 0x141d7a9c0
// BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d7a9d0 {
struct BhkIWorldStepListener;  // bhkIWorldStepListener

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkIWorldStepListenerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d7a9d0

// @f4 0x141d7a9f0
// BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7aa00 {
typedef uint64_t code_t(...);


void BSTAlignedHeapArrayAllocatorBase_Deallocate(uint64_t);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};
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

void BSTArray_Clear(int64_t *a1,char a2)
{

  int64_t *pl2;
  int64_t *pl3;
  uint64_t u4;


  
  if (*a1 != 0) {
    if (*(uint32_t *)(a1 + 2) != 0) {
      pl3 = (int64_t *)(*a1 + 0x20);
      u4 = (uint64_t)*(uint32_t *)(a1 + 2);
      do {
        pl2 = (int64_t *)*pl3;
        if ((pl2 != (int64_t *)0x0)) {
          HkRemoveReference((void *)pl2);
        }
        *pl3 = 0;
        pl3 = pl3 + 8;
        u4 = u4 - 1;
      } while (u4 != 0);
    }
    if (a2 != '\0') {
      BSTAlignedHeapArrayAllocatorBase_Deallocate((uint64_t)(a1));
    }
    *(uint32_t *)(a1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_141d7aa00

// @f4 0x141d7aaa0
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyMassCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7aab0 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_4(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7aab0

// @f4 0x141d7aad0
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7aae0 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_5(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7aae0

// @f4 0x141d7ab00
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ab10 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_6(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ab10

// @f4 0x141d7ab30
// BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ab40 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_7(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ab40

// @f4 0x141d7ab60
// BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ab70 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_8(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ab70

// @f4 0x141d7ab90
// BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7aba0 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_9(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7aba0

// @f4 0x141d7abc0
// BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7abd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x14];
    unsigned char m14; // +0x14
};

struct Object3
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* BSTAlignedHeapArrayAllocatorBase_Deallocate(Object*);

void BSTArray_Clear_2(Object* apArg1, unsigned char apArg2)
{
    Object3* value9 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m14;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                int value5 = ((Object3*)((uint8_t*)cur - 0xc))->mc;
                ((Object3*)((uint8_t*)cur - 0xc))->m8 = 0;
                if (value5 >= 0)
                {
                    ((Object4*)hkContainerHeapAllocator_s_alloc)->vf4(((Object3*)((uint8_t*)cur - 0xc))->m0, ((value5 & 0x3fffffff) + (value5 & 0x3fffffff) * 2) * 0x10);
                }
                ((Object3*)((uint8_t*)cur - 0xc))->m0 = 0;
                ((Object3*)((uint8_t*)cur - 0xc))->mc = 0x80000000;
                cur = (Object3*)((uint8_t*)cur + 0x18);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (apArg2 != 0)
        {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value9 = value7;
    }
}
}   // namespace f4m_141d7abd0

// @f4 0x141d7ac70
// BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ac80 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_10(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ac80

// @f4 0x141d7aca0
// BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7acb0 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_11(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7acb0

// @f4 0x141d7acd0
// BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ace0 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_12(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ace0

// @f4 0x141d7ad00
// BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ad10 {
extern "C" void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(void*);
extern "C" void BSTAlignedHeapArrayAllocatorBase_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_13(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_141d7ad10

// @f4 0x141d7ad70
// BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ad80 {
extern "C" void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(void*);
extern "C" void BSTAlignedHeapArrayAllocatorBase_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_14(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_141d7ad80

// @f4 0x141d7ade0
// BSTArray<DeferredPhysicsWorld::ThreadLocalCommands,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d7adf0 {
// DeferredPhysicsWorld::ThreadLocalCommands (168 bytes)
struct DeferredPhysicsWorld_ThreadLocalCommands {
    // DeferredPhysicsWorld::ThreadLocalCommands::~ThreadLocalCommands  // src: modding community (Buffout 4 PDB)
    void DeferredPhysicsWorld_ThreadLocalCommands_dtor();

    uint8_t bytes[168];
};

// BSTArray<DeferredPhysicsWorld::ThreadLocalCommands, BSTArrayHeapAllocator>
struct DeferredPhysicsWorld_ThreadLocalCommandsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void DeferredPhysicsWorld_ThreadLocalCommandsArray::Clear(bool freeMemory)
{
    if (data) {
        DeferredPhysicsWorld_ThreadLocalCommands* items = static_cast<DeferredPhysicsWorld_ThreadLocalCommands*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].DeferredPhysicsWorld_ThreadLocalCommands_dtor();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d7adf0

// @f4 0x141d7ae50
// BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ae60 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_15(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141d7ae60

// @f4 0x141d7ae80
// BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d7ae90 {
struct Entry;

struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t size;

    void BSTArray_Clear_16(bool releaseStorage);
};

void BSTArray_DestructItems(EntryArray* array, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(Entry** entries);

void EntryArray::BSTArray_Clear_16(bool releaseStorage)
{
    if (entries)
    {
        BSTArray_DestructItems(this, 0, size);
        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(&entries);
        size = 0;
    }
}
}   // namespace f4m_141d7ae90

// @f4 0x141d7aec0
// BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d7aed0 {
// An object whose low 16 bits at +08 hold the reference count.
class RefCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();

    void DecRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue - 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct RefCountedArray_141d7aed0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_3(RefCountedArray_141d7aed0* array, bool freeMemory)
{
    RefCountedObject** item = static_cast<RefCountedObject**>(array->allocator.data);
    if (item) {
        uint32_t size = array->base.size;
        for (uint32_t i = 0; i < size; ++i) {
            RefCountedObject* object = *item;
            if (object && (uint16_t)(object->refCount >> 16) != 0) {
                object->DecRef();
            }
            *item = 0;
            ++item;
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_141d7aed0

// @f4 0x141d7af90
// BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0>::Clear   bstlocklessqueue.h:202
namespace f4m_141d7afa0 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 0x8000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141d7afa0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141d7afa0 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t       table[0x1000];  // 0
    Bucket_141d7afa0 buckets[4];    // 8000
};

void Object_141d7afa0::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141d7afa0

// @f4 0x141d7afe0
// BSTArray<DeferredPhysicsWorld::ThreadLocalCommands,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141d7aff0 {
extern char DAT_143852000[];
void BSTAlignedHeapArrayAllocatorBase_ctor(void* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

struct SubArrayAllocator141d7aff0
{
    void* data;
    uint32_t capacity;
};

struct SubArray141d7aff0
{
    SubArray141d7aff0()
    {
        BSTAlignedHeapArrayAllocatorBase_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    SubArrayAllocator141d7aff0 allocator;
    BSTArrayBase base;
};

struct Entry141d7aff0
{
    Entry141d7aff0() : count(0), flags(0), reserved(0), owner(DAT_143852000), extra(0) {}
    SubArray141d7aff0 array0;
    SubArray141d7aff0 array1;
    SubArray141d7aff0 array2;
    SubArray141d7aff0 array3;
    SubArray141d7aff0 array4;
    char pad78[0xc];
    uint32_t count;
    uint32_t flags;
    uint32_t reserved;
    void* owner;
    char pad98[8];
    void* extra;
};

struct EntryArray141d7aff0
{
    Entry141d7aff0* data;
};

// Constructs count entries in place, starting at index.
void BSTArray_ConstructDefaultItems(EntryArray141d7aff0* array, uint32_t index, uint32_t count)
{
    Entry141d7aff0* entry = &array->data[index];
    for (uint32_t i = 0; i < count; ++i) {
        new (entry) Entry141d7aff0;
        ++entry;
    }
}
}   // namespace f4m_141d7aff0

// @f4 0x141d7b0c0
// BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141d7b0d0 {
struct ArraySlot24_141d7b0d0 { char bytes[0x18]; };
void BSTArrayHeapAllocator_ctor(void* p); void BSTArrayBase_ctor(void* p);
struct ArraySlotArray_141d7b0d0 { ArraySlot24_141d7b0d0* data; void ConstructRange(uint32_t index, uint32_t count); };
void ArraySlotArray_141d7b0d0::ConstructRange(uint32_t index, uint32_t count) { ArraySlot24_141d7b0d0* p = data + index; for (uint32_t i = 0; i < count; i++) { ArraySlot24_141d7b0d0* e = &p[i]; if (e) { BSTArrayHeapAllocator_ctor(e); BSTArrayBase_ctor(e->bytes + 0x10); } } }
}   // namespace f4m_141d7b0d0

// @f4 0x141d7b1e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141d7b1f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d7b1f0

// @f4 0x141d7b220
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141d7b230 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d7b230

// @f4 0x141d7b260
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_141d7b270 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d7b270

// @f4 0x141d7b360
// BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems   bstarray.inl:1452
namespace f4m_141d7b370 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T>; its destructor releases and clears the pointer.  src: reasoned (Havok hkRefPtr)
struct hkRefPtr_141d7b370 {
    // Drops the reference.
    ~hkRefPtr_141d7b370()
    {
        if (object)
            object->removeReference();
        object = 0;
    }
    hkReferencedObject* object;
};

// An array element holding a reference-counted Havok object.  src: reasoned (size and offset from the loop)
struct HavokReferenceElement_141d7b370 {
    uint8_t unk00[0x20];
    hkRefPtr_141d7b370 object;
    uint8_t unk28[0x18];
};

// An hkArray of those elements: only its data pointer is used here.  src: reasoned
struct HavokReferenceElementArray_141d7b370 {
    HavokReferenceElement_141d7b370* data;
};

// src: reasoned name (destroys count elements from start)
void DestructHavokElements_141d7b370(HavokReferenceElementArray_141d7b370* array, unsigned int start, unsigned int count)
{
    HavokReferenceElement_141d7b370* elements = array->data + start;
    for (unsigned int i = 0; i < count; i++)
        elements[i].~HavokReferenceElement_141d7b370();
}
}   // namespace f4m_141d7b370

// @f4 0x141d7b440
// BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems   bstarray.inl:1452
namespace f4m_141d7b450 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Item48 { char data[0x30]; };

struct Entry18
{
    uint64_t id;
    Item48* data;
    int size;
    uint32_t capacityAndFlags;

    void ClearAndDeallocate()
    {
        size = 0;
        if ((capacityAndFlags & 0x80000000) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(data, (capacityAndFlags & 0x3fffffff) * sizeof(Item48));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct Holder_141d7b450
{
    Entry18* entries;
    void BSTArray_DestructItems_2(uint32_t start, uint32_t count);
};

void Holder_141d7b450::BSTArray_DestructItems_2(uint32_t start, uint32_t count)
{
    Entry18* e = entries + start;
    for (uint32_t i = 0; i < count; ++i)
        e[i].ClearAndDeallocate();
}
}   // namespace f4m_141d7b450

// @f4 0x141d7b500
// BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems   bstarray.inl:1452
namespace f4m_141d7b510 {
struct Element96_141d7b510 { char bytes[0x60]; };
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(Element96_141d7b510* e);
struct Element96Array_141d7b510 { Element96_141d7b510* data; void DestroyRange(uint32_t index, uint32_t count); };
void Element96Array_141d7b510::DestroyRange(uint32_t index, uint32_t count) { Element96_141d7b510* p = data + index; for (uint32_t i = 0; i < count; i++) bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(&p[i]); }
}   // namespace f4m_141d7b510

// @f4 0x141d7b540
// BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems   bstarray.inl:1452
namespace f4m_141d7b550 {
// The same machine code as BSTArray<BSPathingNode,BSTArrayHeapAllocator>::DestructItems(uint,uint) (0x1407a4250); the declarations below are named after that copy's types.

// BSPathingNode (72 bytes)
struct BSPathingNode {
    // BSPathingNode::~BSPathingNode  // src: modding community (Buffout 4 PDB)
    void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor();

    uint8_t bytes[72];
};

// BSTArray<BSPathingNode, BSTArrayHeapAllocator>
struct BSPathingNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_DestructItems_3(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingNodeArray::BSTArray_DestructItems_3(uint32_t start, uint32_t count)
{
    BSPathingNode* item = &static_cast<BSPathingNode*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor();
        ++item;
    }
}
}   // namespace f4m_141d7b550

// @f4 0x141d7b580
// BSTArray<DeferredPhysicsWorld::ThreadLocalCommands,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141d7b590 {
void DeferredPhysicsWorld_ThreadLocalCommands_dtor(void* element);

struct ElementArrayOwner_141d7b590
{
    uint8_t* elements;
};

void BSTArray_DestructItems_4(ElementArrayOwner_141d7b590* owner, uint32_t index, uint32_t count)
{
    uint8_t* element = owner->elements + (uint64_t)index * 0xa8;
    for (uint32_t i = 0; i < count; ++i)
    {
        DeferredPhysicsWorld_ThreadLocalCommands_dtor(element);
        element += 0xa8;
    }
}
}   // namespace f4m_141d7b590

// @f4 0x141d7b5d0
// BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141d7b5e0 {
struct bhkNPCollisionObject;

// src: PDB 1.10.155
template <class T>
struct NiPointer { T* ptr; };

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

struct bhkNPCollisionObject {
    virtual void unknownVirtual();
    virtual void decRef();
    volatile long refCount;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 0x141d7b5e0
void BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> ItemArray;
    ItemArray* item = reinterpret_cast<ItemArray*>((char*)this->data + (size_t)aiStartIndex * 24);
    if (aiCount != 0)
    {
        unsigned __int64 remaining = aiCount;
        do
        {
            NiPointer<bhkNPCollisionObject>* items = (NiPointer<bhkNPCollisionObject>*)item->data;
            if (items != nullptr)
            {
                unsigned int count = item->size;
                if (count != 0)
                {
                    unsigned __int64 n = count;
                    do
                    {
                        bhkNPCollisionObject* object = items->ptr;
                        if (object != nullptr)
                        {
                            uint32_t newRefCount = _InterlockedDecrement(&object->refCount);
                            if (newRefCount == 0)
                                object->decRef();
                        }
                        ++items;
                    } while (--n != 0);
                }
                item->Deallocate();
                item->size = 0;
            }
            BSTArrayBase_dtor(static_cast<BSTArrayBase*>(item));
            BSTArrayHeapAllocator_dtor(static_cast<BSTArrayHeapAllocator*>(item));
            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_141d7b5e0

// @f4 0x141d7b680
// BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141d7b690 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray_141d7b690 {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences_141d7b690(hkRefPtrArray_141d7b690* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace f4m_141d7b690

// @f4 0x141d7b750
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWor   bstscattertable.h:236
namespace f4m_141d7b760 {
struct hknpBSWorld; // src: PDB 1.10.155

// Scatter-table entry: the stored world pointer plus the link to the next
// entry in its bucket. src: PDB 1.10.155
// (BSTScatterTableEntry<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy>)
struct BSTScatterTableEntry
{
    hknpBSWorld* Item;              // offset 0
    BSTScatterTableEntry* pNext;    // offset 8
};

// Scatter-table kernel: free-list state of the table.
// src: PDB 1.10.155
// (BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *,...>,8>)
struct BSTScatterTableKernel
{
    char reserved;                  // offset 0
    unsigned int uiSize;            // offset 4
    unsigned int uiFree;            // offset 8
    unsigned int uiLastFree;        // offset 0xC
    BSTScatterTableEntry* pTerminator; // offset 0x10

    BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTableEntry* apTable);
};

// Returns an unused entry from the table's free list, or null when none is
// free. src: PDB 1.10.155 (BSTScatterTableKernel<...>::GetNewEntry)
BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry(BSTScatterTableEntry* apTable)
{
    unsigned int freeCount = uiFree;
    BSTScatterTableEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;
        do
        {
            uiLastFree = mask & (uiLastFree - 1);
            BSTScatterTableEntry* entry = &apTable[uiLastFree];
            if (entry->pNext == nullptr)
                result = entry;
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_141d7b760

// @f4 0x141d7b7a0
// BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_141d7b7b0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096At8000And8100_141d7b7b0(const int* fields) {
    const int to = fields[8256];
    const int from = fields[8192];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace f4m_141d7b7b0

// @f4 0x141d7b7d0
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWor   bstscattertable.h:171
namespace f4m_141d7b7e0 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_141d7b7e0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_141d7b7e0(const Entry_141d7b7e0* a_it, const Entry_141d7b7e0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_141d7b7e0* BSTScatterTableKernel_GetOccupied(Entry_141d7b7e0* a_begin, Entry_141d7b7e0* a_end)
{
    while (IsEmpty_141d7b7e0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_141d7b7e0

// @f4 0x141d7b7f0
// bhkWorld::GetRTTI   bhkworld.h:331
namespace f4m_141d7b800 {
class NiRTTI;
class bhkWorld;
extern const NiRTTI bhkWorld_ms_RTTI;

// src: RTTI identifies the receiver of bhkWorld_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkWorld_GetRTTI(const bhkWorld*)
{
    return &bhkWorld_ms_RTTI;
}
}   // namespace f4m_141d7b800

// @f4 0x141d7b800
// bhkWorld::GetRecFunction   bhkworld.h:436
namespace f4m_141d7b810 {
extern void* bhkWorld_pRecFunctionA[];

void* bhkWorld_GetRecFunction(int32_t index)
{
    return bhkWorld_pRecFunctionA[index];
}
}   // namespace f4m_141d7b810

// @f4 0x141d7b810
// bhkWorld::GethkOrigin   bhkworld.h:358
namespace f4m_141d7b820 {
// lea rax, [rcx + 0x50]. // src: reasoned name

void* bhkWorld_GethkOrigin(void* self)
{
    return (char*)self + 0x50;
}
}   // namespace f4m_141d7b820

// @f4 0x141d7b820
// BSTScatterTableDefaultHashPolicy<hknpBSWorld *>::Hash   bstscattertable.h:1634
namespace f4m_141d7b830 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141d7b830

// @f4 0x141d7b870
// BSTSingletonSDM<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141d7b880 {
extern unsigned char DAT_146543c70[];
extern void* DAT_1465434b0;
void* bhkBipedOrientationController_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_1465434b0 == 0)
    {
        DAT_1465434b0 = bhkBipedOrientationController_ctor(DAT_146543c70);
    }
}
}   // namespace f4m_141d7b880

// @f4 0x141d7b8a0
// BSTSingletonSDM<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141d7b8b0 {
extern unsigned char DAT_1465434c0[];
extern void* DAT_1458e0ad8;
void* bhkCollisionFilter_ctor(void*);

void BSTSingletonSDM_InitSDM_2()
{
    if (DAT_1458e0ad8 == 0)
    {
        DAT_1458e0ad8 = bhkCollisionFilter_ctor(DAT_1465434c0);
    }
}
}   // namespace f4m_141d7b8b0

// @f4 0x141d7b8d0
// BSTSingletonSDM<bhkMultithreadedSystem,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141d7b8e0 {
// Looks up and caches the shared entry from the registry the first time it is needed.

struct Registry
{
	void* bhkMultithreadedSystem_ctor();
};

extern Registry DAT_146543c80;
extern void* DAT_1459db6b0;  // cached entry

void BSTSingletonSDM_InitSDM_3()
{
	if (!DAT_1459db6b0)
		DAT_1459db6b0 = DAT_146543c80.bhkMultithreadedSystem_ctor();
}
}   // namespace f4m_141d7b8e0

// @f4 0x141d7b970
// BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController> > >::InitSDM   bstsingleton.h:101
namespace f4m_141d7b980 {
extern unsigned char DAT_146543c70[];
extern void* DAT_1465434b0;
void* bhkBipedOrientationController_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_1465434b0 == 0)
    {
        DAT_1465434b0 = bhkBipedOrientationController_ctor(DAT_146543c70);
    }
}
}   // namespace f4m_141d7b980

// @f4 0x141d7b9a0
// BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter> > >::InitSDM   bstsingleton.h:101
namespace f4m_141d7b9b0 {
extern unsigned char DAT_1465434c0[];
extern void* DAT_1458e0ad8;
void* bhkCollisionFilter_ctor(void*);

void BSTSingletonSDMBase_InitSDM_2()
{
    if (DAT_1458e0ad8 == 0)
    {
        DAT_1458e0ad8 = bhkCollisionFilter_ctor(DAT_1465434c0);
    }
}
}   // namespace f4m_141d7b9b0

// @f4 0x141d7b9d0
// BSTSingletonSDMBase<BSTSDMTraits<bhkMultithreadedSystem,BSTSingletonSDMOpStaticBuffer<bhkMultithreadedSystem> > >::InitSDM   bstsingleton.h:101
namespace f4m_141d7b9e0 {
extern void* DAT_1459db6b0;
extern uint8_t DAT_146543c80[];
void* bhkMultithreadedSystem_ctor(void* source);

// src: reasoned name (creates the cached global object on first use)
void BSTSingletonSDMBase_InitSDM_3()
{
    if (!DAT_1459db6b0)
        DAT_1459db6b0 = bhkMultithreadedSystem_ctor(DAT_146543c80);
}
}   // namespace f4m_141d7b9e0

// @f4 0x141d7ba90
// BSTSingletonSDM<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141d7baa0 {
// Object held by the global pointer DAT_1465434b0; its first virtual slot releases it.
class ReleasableObject
{
public:
    virtual void Release(bool freeMemory);
};

extern ReleasableObject* DAT_1465434b0;

void BSTSingletonSDM_KillSDM(void)
{
    ReleasableObject* object = DAT_1465434b0;
    if (object != NULL) {
        object->Release(false);
        DAT_1465434b0 = NULL;
    }
}
}   // namespace f4m_141d7baa0

// @f4 0x141d7bac0
// BSTSingletonSDM<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141d7bad0 {
// bhkCollisionFilter: the singleton object (destroyed through its virtual destructor).
class BhkCollisionFilter {
public:
    virtual ~BhkCollisionFilter();
};

extern BhkCollisionFilter* g_1458e0ad8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer>
struct BhkCollisionFilterSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BhkCollisionFilterSDM::KillSDM()
{
    if (g_1458e0ad8) {
        g_1458e0ad8->~BhkCollisionFilter();
        g_1458e0ad8 = nullptr;
    }
}
}   // namespace f4m_141d7bad0

// @f4 0x141d7baf0
// BSTSingletonSDM<bhkMultithreadedSystem,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141d7bb00 {
extern void* DAT_1459db6b0;
void bhkMultithreadedSystem_dtor(void*);

void BSTSingletonSDM_KillSDM_2()
{
    if (DAT_1459db6b0 != 0)
    {
        bhkMultithreadedSystem_dtor(DAT_1459db6b0);
        DAT_1459db6b0 = 0;
    }
}
}   // namespace f4m_141d7bb00

// @f4 0x141d7bb20
// BSTSingletonSDM<hknpBSShapeCodec,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141d7bb30 {
// hknpBSShapeCodec: the singleton object (destroyed through its virtual destructor).
class HknpBSShapeCodec {
public:
    virtual ~HknpBSShapeCodec();
};

extern HknpBSShapeCodec* g_1465434b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<hknpBSShapeCodec,BSTSingletonSDMOpStaticBuffer>
struct HknpBSShapeCodecSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBSShapeCodecSDM::KillSDM()
{
    if (g_1465434b8) {
        g_1465434b8->~HknpBSShapeCodec();
        g_1465434b8 = nullptr;
    }
}
}   // namespace f4m_141d7bb30

// @f4 0x141d7bb50
// BSTSingletonSDM<hknpBackfaceCollisionModifier,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141d7bb60 {
// hknpBackfaceCollisionModifier: the singleton object (destroyed through its virtual destructor).
class HknpBackfaceCollisionModifier {
public:
    virtual ~HknpBackfaceCollisionModifier();
};

extern HknpBackfaceCollisionModifier* g_1459d6e00;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<hknpBackfaceCollisionModifier,BSTSingletonSDMOpStaticBuffer>
struct HknpBackfaceCollisionModifierSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBackfaceCollisionModifierSDM::KillSDM()
{
    if (g_1459d6e00) {
        g_1459d6e00->~HknpBackfaceCollisionModifier();
        g_1459d6e00 = nullptr;
    }
}
}   // namespace f4m_141d7bb60

// @f4 0x141d7bb80
// BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController> > >::KillSDM   bstsingleton.h:128
namespace f4m_141d7bb90 {
// bhkBipedOrientationController: the singleton object (destroyed through its virtual destructor).
class BhkBipedOrientationController {
public:
    virtual ~BhkBipedOrientationController();
};

extern BhkBipedOrientationController* g_1465434b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>
struct BhkBipedOrientationControllerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BhkBipedOrientationControllerSDMBase::KillSDM()
{
    if (g_1465434b0) {
        g_1465434b0->~BhkBipedOrientationController();
        g_1465434b0 = nullptr;
    }
}
}   // namespace f4m_141d7bb90

// @f4 0x141d7bbb0
// BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter> > >::KillSDM   bstsingleton.h:128
namespace f4m_141d7bbc0 {
// bhkCollisionFilter: the singleton object (destroyed through its virtual destructor).
class BhkCollisionFilter {
public:
    virtual ~BhkCollisionFilter();
};

extern BhkCollisionFilter* g_1458e0ad8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter>>>
struct BhkCollisionFilterSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BhkCollisionFilterSDMBase::KillSDM()
{
    if (g_1458e0ad8) {
        g_1458e0ad8->~BhkCollisionFilter();
        g_1458e0ad8 = nullptr;
    }
}
}   // namespace f4m_141d7bbc0

// @f4 0x141d7bbe0
// BSTSingletonSDMBase<BSTSDMTraits<bhkMultithreadedSystem,BSTSingletonSDMOpStaticBuffer<bhkMultithreadedSystem> > >::KillSDM   bstsingleton.h:128
namespace f4m_141d7bbf0 {
extern void* DAT_1459db6b0;
void bhkMultithreadedSystem_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_1459db6b0 != 0)
    {
        bhkMultithreadedSystem_dtor(DAT_1459db6b0);
        DAT_1459db6b0 = 0;
    }
}
}   // namespace f4m_141d7bbf0

// @f4 0x141d7bc10
// BSTSingletonSDMBase<BSTSDMTraits<hknpBSShapeCodec,BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec> > >::KillSDM   bstsingleton.h:128
namespace f4m_141d7bc20 {
// hknpBSShapeCodec: the singleton object (destroyed through its virtual destructor).
class HknpBSShapeCodec {
public:
    virtual ~HknpBSShapeCodec();
};

extern HknpBSShapeCodec* g_1465434b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<hknpBSShapeCodec,BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec>>>
struct HknpBSShapeCodecSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBSShapeCodecSDMBase::KillSDM()
{
    if (g_1465434b8) {
        g_1465434b8->~HknpBSShapeCodec();
        g_1465434b8 = nullptr;
    }
}
}   // namespace f4m_141d7bc20

// @f4 0x141d7bc40
// BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier,BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier> > >::KillSDM   bstsingleton.h:128
namespace f4m_141d7bc50 {
// hknpBackfaceCollisionModifier: the singleton object (destroyed through its virtual destructor).
class HknpBackfaceCollisionModifier {
public:
    virtual ~HknpBackfaceCollisionModifier();
};

extern HknpBackfaceCollisionModifier* g_1459d6e00;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier,BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>>>
struct HknpBackfaceCollisionModifierSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBackfaceCollisionModifierSDMBase::KillSDM()
{
    if (g_1459d6e00) {
        g_1459d6e00->~HknpBackfaceCollisionModifier();
        g_1459d6e00 = nullptr;
    }
}
}   // namespace f4m_141d7bc50

// @f4 0x141d7bc70
// BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141d7bc80 {
struct BhkIWorldStepListener;  // bhkIWorldStepListener

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BhkIWorldStepListenerPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BhkIWorldStepListener*));
}
}   // namespace f4m_141d7bc80

// @f4 0x141d7bca0
// BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0>::Next   bstlocklessqueue.h:289
namespace f4m_141d7bcb0 {
struct LockFreeQueue_141d7bcb0 {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_Next();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue_141d7bcb0::BSTLocklessQueue_PtrMultiProdCons_Next() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0xfff];
            items[head & 0xfff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0xfff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0xfff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_141d7bcb0

// @f4 0x141d7bd60
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharProxyController *>,BSTScatterTableHeapAllocato   bstscattertable.h:148
namespace f4m_141d7bd70 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_141d7bd70

// @f4 0x141d7bd70
// BSTScatterTableKernel<BSTScatterTableTraits<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController *>,BSTScatterTableHeap   bstscattertable.h:148
namespace f4m_141d7bd80 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_141d7bd80

// @f4 0x141d7bd80
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWor   bstscattertable.h:148
namespace f4m_141d7bd90 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_141d7bd90

// @f4 0x141d7bd90
// `anonymous namespace'::bhkTaskSchedule::OnTaskFinish   bhkworld.cpp:254
namespace f4m_141d7bda0 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);

extern void* DAT_146542cb0;     // bhkTaskSchedule::TasksAvailSema

namespace {

class bhkTaskSchedule
{
public:
    struct TaskDesc
    {
        char pad00[0x14];
        uint16_t firstLink;     // 0x14
    };

    struct Node
    {
        char pad00[0xc];
        long pendingCount;              // 0x0c
        uint32_t readyCount;            // 0x10
        char pad14[0x18 - 0x14];
    };

    struct Link
    {
        uint16_t node;
        uint16_t next;
    };

    void OnTaskFinish(const TaskDesc& arTask);

    char pad00[8];
    Node* nodes;                // 0x08
    Link* links;                // 0x10
    char pad18[0x24 - 0x18];
    uint32_t workerCount;       // 0x24
};

// src: PC_PDB_2019 0x141d7bda0
void bhkTaskSchedule::OnTaskFinish(const TaskDesc& arTask)
{
    uint32_t released = 0;
    for (uint16_t link = arTask.firstLink; link != 0xffff; link = links[link].next)
    {
        Node& node = nodes[links[link].node];
        if (_InterlockedDecrement((long*)&node.pendingCount) == 0)
            released += node.readyCount;
    }
    if (workerCount != 0 && released != 0)
        ReleaseSemaphore(DAT_146542cb0, released, 0);
}

}
}   // namespace f4m_141d7bda0

// @f4 0x141d7be10
// `anonymous namespace'::bhkTaskSchedule::Process   bhkworld.cpp:368
namespace f4m_141d7be20 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long releaseCount, long* previousCount);

extern __declspec(thread) uint32_t etMemContextS;
extern void* DAT_146542cb0;

struct JobTask
{
    virtual ~JobTask();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Run();
};

struct JobNode
{
    JobTask* task;
    volatile long remaining;
    volatile long dependencies;
    uint32_t unk10;
    uint16_t firstLink;
};

struct SavedContext
{
    uint32_t value;
};

struct JobGraph
{
    uint64_t unk00;
    JobNode* nodes;
    void* links;
    uint32_t count;
    volatile long pending;
    uint32_t unk20;
    uint32_t workers;

    void bhkTaskSchedule_OnTaskFinish(JobNode* node);
    void bhkTaskSchedule_Process();
};

// Runs ready nodes until every node has finished or nothing is pending.
void JobGraph::bhkTaskSchedule_Process()
{
    uint32_t done = 0;
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x33;
    while (done < count)
    {
        if (pending == 0)
            break;
        WaitForSingleObject(DAT_146542cb0, 0xFFFFFFFF);
        for (uint32_t i = done; i < count && pending != 0; ++i)
        {
            JobNode* node = &nodes[i];
            if (node->remaining > 0)
            {
                if (node->dependencies == 0)
                {
                    long left = _InterlockedDecrement(&node->remaining);
                    if (left >= 0)
                    {
                        _mm_mfence();
                        node->task->Run();
                        if (left == 0)
                        {
                            if (_InterlockedDecrement(&pending) != 0)
                            {
                                bhkTaskSchedule_OnTaskFinish(node);
                                if (i == done)
                                    ++done;
                            }
                            else
                            {
                                done = count;
                                if (workers)
                                    ReleaseSemaphore(DAT_146542cb0, workers - 1, 0);
                            }
                        }
                        i = count;
                    }
                    else if (i == done)
                        ++done;
                }
            }
            else if (i == done)
                ++done;
        }
    }
    etMemContextS = saved.value;
}
}   // namespace f4m_141d7be20

// @f4 0x141d7c200
// BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld   bstscattertable.h:916
namespace f4m_141d7c210 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_141d7c210
{
    unsigned __int64 key;
    Entry_FUN_141d7c210* next;
};

struct Table_FUN_141d7c210
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141d7c210* entries;
};

void BSTScatterTableKernel_SetAt_2(Table_FUN_141d7c210* table, Entry_FUN_141d7c210* entries, unsigned int hash, Entry_FUN_141d7c210* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_141d7c210* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141d7c210* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141d7c210* entries = (Entry_FUN_141d7c210*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141d7c210), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141d7c210* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141d7c210

// @f4 0x141d7c310
// BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141d7c320 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_141d7c320

// @f4 0x141d7c370
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWor   bstscattertable.h:370
namespace f4m_141d7c380 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141d7c380

// @f4 0x141d7c510
// BSTScatterTableBase<BSTScatterTableTraits<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBSWorld *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBSWorld   bstscattertable.h:1120
namespace f4m_141d7c520 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_2(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_141d7c520
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_141d7c520* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_141d7c520
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_141d7c520* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_141d7c520* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent(ScatterEntry_141d7c520* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_2();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_2(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_141d7c520::BSTScatterTableBase_SetAtIfNotPresentImpl_2(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent(m_entries, hash, a_key, a_value, &inserted)) == 0)
		BSTScatterTableBase_Rehash_2();
	return result == 1;
}
}   // namespace f4m_141d7c520

// @f4 0x141d7c610
// BSTArray<DeferredPhysicsWorld::ThreadLocalCommands,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141d7c620 {
class Owner_141d78900 {
public:
    ~Owner_141d78900();
    uint8_t body[0xa8];
};

struct OwnerArray_FUN_141d7c620 {
    BSTArrayHeapAllocator allocator;    // +0x00 data, +0x08 capacity
    BSTArrayBase count;                 // +0x10
};

bool BSTArrayHeapAllocator_Allocate(OwnerArray_FUN_141d7c620* array, uint32_t newSize, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(OwnerArray_FUN_141d7c620* array, uint32_t newSize, uint32_t oldSize, uint32_t front, uint32_t shift, uint32_t itemSize);
void BSTArray_ConstructDefaultItems(OwnerArray_FUN_141d7c620* array, uint32_t first, uint32_t count);
void BSTArray_DestructItems_4(OwnerArray_FUN_141d7c620* array, uint32_t first, uint32_t count);

bool BSTArray_SetSize(OwnerArray_FUN_141d7c620* array, uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0) {
        Owner_141d78900* e = static_cast<Owner_141d78900*>(array->allocator.data);
        if (e) {
            uint32_t count = array->count.size;
            if (count) {
                size_t n = count;
                do {
                    e->~Owner_141d78900();
                    ++e;
                    --n;
                } while (n);
            }
            array->count.size = 0;
        }
    } else {
        uint32_t size = array->count.size;
        if (newSize == size) {
            ok = true;
        } else {
            uint32_t capacity = array->allocator.capacity;
            if (newSize > capacity) {
                if (capacity == 0)
                    ok = BSTArrayHeapAllocator_Allocate(array, newSize, 0xa8);
                else
                    ok = BSTArrayHeapAllocator_Reallocate(array, newSize, size, 0, 0, 0xa8);
                if (ok)
                    BSTArray_ConstructDefaultItems(array, array->count.size, newSize - array->count.size);
            } else if (newSize < size) {
                BSTArray_DestructItems_4(array, newSize, size - newSize);
            } else {
                BSTArray_ConstructDefaultItems(array, array->count.size, newSize - array->count.size);
            }
        }
    }
    if (ok)
        array->count.size = newSize;
    return ok;
}
}   // namespace f4m_141d7c620

// @f4 0x141d7c700
// BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141d7c710 {
struct Array {
    void* data; unsigned int capacity; char pad[4]; unsigned int size;
    bool BSTArrayHeapAllocator_Allocate(unsigned int count, unsigned int itemSize);
    bool BSTArrayHeapAllocator_Reallocate(unsigned int count, unsigned int oldSize, unsigned int a, unsigned int b, unsigned int itemSize);
    void BSTArray_ConstructDefaultItems_2(unsigned int start, unsigned int count);
    void BSTArray_DestructItems(unsigned int start, unsigned int count);
    bool BSTArray_SetSize_2(unsigned int newSize);
};
bool Array::BSTArray_SetSize_2(unsigned int newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (data) {
            BSTArray_DestructItems(newSize, size);
            size = newSize;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) ok = BSTArrayHeapAllocator_Allocate(newSize, 0x18);
        else ok = BSTArrayHeapAllocator_Reallocate(newSize, size, 0, 0, 0x18);
        if (!ok) goto done;
        BSTArray_ConstructDefaultItems_2(size, newSize - size);
    } else if (newSize < size) {
        BSTArray_DestructItems(newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems_2(size, newSize - size);
    }
    size = newSize;
done:
    return ok;
}
}   // namespace f4m_141d7c710

// @f4 0x141d7c7c0
// BSTArray<hkRefPtr<hclBSClothParameterizedWindAction>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141d7c7d0 {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSScrapArrayAllocator_Allocate(void* alloc, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* base);
void op_delete_array(void* ptr);
}

extern "C" void BSTArray_DestructItems_5(void* arr, uint32_t startIndex, uint32_t count);

class HeapAlloc_141d7c7d0 : public BSTArrayHeapAllocator {
public:
    void* GetData() { return data; }
    uint32_t GetCapacity() const { return capacity; }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return BSTArrayHeapAllocator_Allocate(this, count, itemSize);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return BSTArrayHeapAllocator_Reallocate(this, minCount, frontCount, shiftCount, backCount, itemSize);
    }
};


struct hkRefObj_141d7c7d0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void removeReferenceLockUnchecked();
    union {
        struct {
            uint16_t memSizeAndFlags;
            uint16_t refCount;
        };
        long memSizeAndRefCount;
    };
    void removeReference() {
        if (refCount != 0) {
            long cur, next;
            do {
                cur = memSizeAndRefCount;
                next = (cur & ~0xffff) | ((cur - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                removeReferenceLockUnchecked();
            }
        }
    }
};

struct Elem_141d7c7d0 {
    hkRefObj_141d7c7d0* ptr;
    Elem_141d7c7d0() : ptr(0) {}
    ~Elem_141d7c7d0() {
        if (ptr) {
            ptr->removeReference();
        }
        ptr = 0;
    }
};

class BSTArraySetSize_141d7c7d0 : public HeapAlloc_141d7c7d0, public BSTArrayBase {
public:

    void ConstructDefaultItemsInline(uint32_t startIndex, uint32_t count) {
        Elem_141d7c7d0* p = static_cast<Elem_141d7c7d0*>(GetData()) + startIndex;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_141d7c7d0();
            ++p;
        }
    }
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x141d7c7d0
bool BSTArraySetSize_141d7c7d0::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (GetData()) {
            Elem_141d7c7d0* p = static_cast<Elem_141d7c7d0*>(GetData());
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem_141d7c7d0();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(newSize, sizeof(Elem_141d7c7d0));
        } else {
            ok = Reallocate(newSize, size, 0, 0, sizeof(Elem_141d7c7d0));
        }
        if (ok) {
            ConstructDefaultItemsInline(size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_5(this, newSize, size - newSize);
    } else {
        ConstructDefaultItemsInline(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_141d7c7d0

// @f4 0x141d7c950
// `anonymous namespace'::bhkTaskSchedule::SetupThreads   bhkworld.cpp:355
namespace f4m_141d7c960 {
struct SemaphoreData
{
    uint8_t unknown000[0x24];
    uint32_t count;
    uint32_t releaseCount;
};

extern HANDLE DAT_146542cb0;

void bhkTaskSchedule_SetupThreads(SemaphoreData* object, uint32_t value)
{
    object->count = value;
    if (value == 0)
        return;
    while (WaitForSingleObject(DAT_146542cb0, 0) != 0x102)
        ;
    ReleaseSemaphore(DAT_146542cb0, object->releaseCount, NULL);
}
}   // namespace f4m_141d7c960

// @f4 0x141d7c9b0
// BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block,4096,0>::TryAdd   bstlocklessqueue.h:254
namespace f4m_141d7c9c0 {
// src: PC_PDB_2019 0x141d7c9c0
namespace hkBlockStreamBase { struct Block { char data[0x1000]; }; }

namespace BSTLocklessQueue {

template <class T, unsigned int N, unsigned int F> class PtrMultiProdCons
{
public:
    T* m_apData[N];                    // +0x0000
    char pad8000[0x80];
    volatile long m_uiHead;            // +0x8000 + 0x80
    char pad04[0x7c];
    volatile long m_uiCommit;          // +0x8100
    char pad84[0x7c];
    volatile long m_uiTail;            // +0x8180
    char pad184[0x7c];
    bool TryAdd(T* apElement);
};

template <>
bool PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::TryAdd(hkBlockStreamBase::Block* apElement)
{
    unsigned int uiTail = m_uiTail;
    unsigned int uiNext = uiTail + 1;
    while (((m_uiHead ^ uiNext) & 0xfff) != 0)
    {
        if ((unsigned int)_InterlockedCompareExchange(&m_uiTail, uiNext, uiTail) == uiTail)
        {
            m_apData[uiTail & 0xfff] = apElement;
            unsigned int uiCommit = m_uiCommit;
            while (m_apData[uiCommit & 0xfff])
            {
                if (m_uiCommit == m_uiTail)
                    break;
                if ((unsigned int)_InterlockedCompareExchange(&m_uiCommit, uiCommit + 1, uiCommit) != uiCommit)
                    break;
                uiCommit = m_uiCommit;
            }
            return true;
        }
        uiTail = m_uiTail;
        uiNext = uiTail + 1;
    }
    return false;
}

}
}   // namespace f4m_141d7c9c0

// @f4 0x141d7ca60
// bhkMultithreadedSystem::WaitJobsComplete   bhkmultithreadedsystem.h:56
namespace f4m_141d7ca70 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct Thread_141d7ca70 {
    char unk00[0x38];
    void* handle;  // 38
};

// src: Windows import (WaitForSingleObjectEx); waits forever on the handle, not alertable. Name unknown.
unsigned long bhkMultithreadedSystem_WaitJobsComplete(const Thread_141d7ca70* thread)
{
    return WaitForSingleObjectEx(thread->handle, 0xffffffff, 0);
}
}   // namespace f4m_141d7ca70

// @f4 0x141d7ca80
// hkArrayBase<hknpCharacterProxy::ObjectInteraction>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141d7ca90 {
struct Element { unsigned int values[12]; };
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141d7ca90

// @f4 0x141d7cad0
// hkArrayBase<hclFullClothJob>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141d7cae0 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_2(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141d7cae0

// @f4 0x141d7cb30
// hkSignal1<hknpBodyQualityId>::_fire   hksignalslots.hxx:124
namespace f4m_141d7cb40 {
struct Arg_141d7cb40 { uint8_t v; };

struct SignalSlot_141d7cb40 {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot_141d7cb40() {}
    virtual void pad1() = 0;
    virtual void Call(Arg_141d7cb40 arg) = 0;
};

struct Signal_141d7cb40 {
    uintptr_t slots;

    void Fire(Arg_141d7cb40 arg);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x141d7cb40
void Signal_141d7cb40::Fire(Arg_141d7cb40 arg) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot_141d7cb40* cur = reinterpret_cast<SignalSlot_141d7cb40*>(slots & ~3ull);
    while (cur) {
        SignalSlot_141d7cb40* next = reinterpret_cast<SignalSlot_141d7cb40*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace f4m_141d7cb40

// @f4 0x141d7cbf0
// hkArrayBase<hclFullClothJob>::_reserve   hkarray.inl:76
namespace f4m_141d7cc00 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141d7cc00

// @f4 0x141d7cd90
// bhkBlockStreamAllocator<2048>::blockAllocBatch   bhkmemory.h:206
namespace f4m_141d7cda0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantAutoLock {
  BSNonReentrantSpinLock *pLock;
  BSNonReentrantAutoLock(BSNonReentrantSpinLock &lock) : pLock(&lock) {
    SpinWait spin;
    while (_InterlockedCompareExchange(reinterpret_cast<long *>(&lock.uiLock),
                                       1, 0))
      spin.wait();
    _mm_mfence();
  }
  ~BSNonReentrantAutoLock() {
    if (pLock) {
      _mm_mfence();
      _InterlockedExchange(reinterpret_cast<long *>(&pLock->uiLock), 0);
    }
  }
};

class hkBlockStreamAllocator;
struct hkBlockStreamBase {
  struct Stream;
  struct Block {
    unsigned m_numElementsAndBytesUsed;
    int m_blockIndexInStream;
    Block *m_next;
    hkBlockStreamAllocator *m_allocator;
    Stream *m_blockStream;
    unsigned char m_data[4064];
  };
};

namespace BSTLocklessQueue {
template <class T, unsigned N, unsigned M> class PtrMultiProdCons {
public:
  T *Next();
};
} // namespace BSTLocklessQueue
typedef BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>
    BlockQueue;

class hkBlockStreamAllocator : public hkReferencedObject {
public:
  virtual void blockAllocBatch(hkBlockStreamBase::Block **out, int count) = 0;
  virtual void blockFreeBatch(hkBlockStreamBase::Block **blocks, int count) = 0;
};

template <int N> class bhkBlockStreamAllocator : public hkBlockStreamAllocator {
public:
  virtual void blockAllocBatch(hkBlockStreamBase::Block **apBlocksOutA,
                               int ainBlocks);

  bool isRootBlock(const hkBlockStreamBase::Block *block) const {
    return block >= pRootBlocks && block < pRootBlocks + N;
  }
  BlockQueue *pBlockQueue;
  hkBlockStreamBase::Block *pRootBlocks;
  hkBlockStreamBase::Block *pFreeRootBlocks;
  BSNonReentrantSpinLock FreeRootBlocksProtect;
  // The atomic counter uses the 32-bit long accepted by
  // InterlockedCompareExchange.
  volatile long iAllocatedBytes;
  volatile long iMaxAllocatedBytes;
  // The atomic counter uses the 32-bit long accepted by
  // InterlockedCompareExchange.
  volatile long iNonRootsOnQueue;
};

// src: PC_PDB_2019 0x141d7cda0
template <>
void bhkBlockStreamAllocator<2048>::blockAllocBatch(
    hkBlockStreamBase::Block **apBlocksOutA, int ainBlocks) {
  if (ainBlocks <= 0)
    return;
  int allocated = 0, nonRoots = 0;
  while (ainBlocks > 0) {
    hkBlockStreamBase::Block *block = pBlockQueue->Next();
    apBlocksOutA[allocated] = block;
    if (!block)
      break;
    --ainBlocks;
    nonRoots += !isRootBlock(block);
    block->m_next = 0;
    ++allocated;
  }
  if (ainBlocks > 0) {
    if (pFreeRootBlocks) {
      BSNonReentrantAutoLock lock(FreeRootBlocksProtect);
      while (pFreeRootBlocks && ainBlocks > 0) {
        apBlocksOutA[allocated] = pFreeRootBlocks;
        pFreeRootBlocks = pFreeRootBlocks->m_next;
        apBlocksOutA[allocated++]->m_next = 0;
        --ainBlocks;
      }
    }
    while (ainBlocks-- > 0) {
      apBlocksOutA[allocated++] = static_cast<hkBlockStreamBase::Block *>(
          hkMemoryRouter::alignedAlloc(hkMemoryRouter::getInstance().heap(),
                                       sizeof(hkBlockStreamBase::Block), 128));
    }
  }
  if (nonRoots) {
    int prior = iNonRootsOnQueue;
    for (;;) {
      int expected = prior;
      prior = _InterlockedCompareExchange(&iNonRootsOnQueue,
                                          expected - nonRoots, expected);
      if (prior == expected)
        break;
    }
  }
  int size = allocated * sizeof(hkBlockStreamBase::Block);
  int prior = iAllocatedBytes;
  for (;;) {
    int expected = prior;
    prior = _InterlockedCompareExchange(&iAllocatedBytes, expected + size,
                                        expected);
    if (prior == expected)
      break;
  }
  int total = prior + size;
  int peak = iMaxAllocatedBytes;
  while (total > peak) {
    int observed =
        _InterlockedCompareExchange(&iMaxAllocatedBytes, total, peak);
    if (observed == peak)
      break;
    peak = observed;
  }
}
}   // namespace f4m_141d7cda0

// @f4 0x141d7cf90
// bhkBlockStreamAllocator<2048>::blockFreeBatch   bhkmemory.h:264
namespace f4m_141d7cfa0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019, Havok block stream allocator base and 4 KiB block layout.
class hkBlockStreamAllocator : public hkReferencedObject {};

struct hkBlockStreamBase
{
    struct Stream;

    struct Block
    {
        unsigned int m_numElementsAndBytesUsed;   // 0x0000
        int m_blockIndexInStream;                 // 0x0004
        Block* m_next;                            // 0x0008
        hkBlockStreamAllocator* m_allocator;      // 0x0010
        Stream* m_blockStream;                    // 0x0018
        unsigned char m_data[4064];               // 0x0020
    };
};

// src: PC_PDB_2019 0x141d7c9c0
namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Policy>
    class PtrMultiProdCons
    {
    public:
        bool TryAdd(T* apItem);
    };
}

// src: PC_PDB_2019, spin-wait back-off counter used by engine spinlocks.
struct BSSafeSleep
{
    unsigned int uiCount;

    BSSafeSleep() : uiCount(0) {}

    void DoSleep()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

// src: PC_PDB_2019, non-reentrant spinlock (size 0x4).
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleep;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            sleep.DoSleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

private:
    volatile long uiLock;   // 0x00
};

// src: PC_PDB_2019 0x141d7cfa0 (BSHavok/bhkWorld.cpp)
template <int RootCount>
class bhkBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
    virtual void blockFreeBatch(hkBlockStreamBase::Block** apBlocksA, int ainBlocks);

private:
    typedef hkBlockStreamBase::Block Block;

    bool IsRootBlock(const Block* apBlock) const
    {
        return apBlock >= pRootBlocks && apBlock < pRootBlocks + RootCount;
    }

    BSTLocklessQueue::PtrMultiProdCons<Block, 4096, 0>* pBlockQueue;   // 0x10
    Block* pRootBlocks;                                                // 0x18
    Block* pFreeRootBlocks;                                            // 0x20
    BSNonReentrantSpinLock FreeRootBlocksProtect;                      // 0x28
    volatile long iAllocatedBytes;                                     // 0x2c
    volatile long iMaxAllocatedBytes;                                  // 0x30
    volatile long iNonRootsOnQueue;                                    // 0x34
};

// src: PC_PDB_2019 0x141d7cfa0
template <>
void bhkBlockStreamAllocator<2048>::blockFreeBatch(hkBlockStreamBase::Block** apBlocksA, int ainBlocks)
{
    int iFreedBlocks = 0;
    int iQueuedNonRoots = 0;
    Block* pFreeRoots = 0;

    for (; ainBlocks; ++iFreedBlocks, --ainBlocks) {
        if (!pBlockQueue->TryAdd(apBlocksA[iFreedBlocks])) {
            break;
        }
        iQueuedNonRoots += !IsRootBlock(apBlocksA[iFreedBlocks]);
    }

    for (; ainBlocks; ++iFreedBlocks) {
        --ainBlocks;
        // Q14: bind array slot by reference so m_next store aliases the slot on the root path,
        // while copying to a local pointer keeps the block across TlsGetValue on the heap-free path.
        Block*& rpBlock = apBlocksA[iFreedBlocks];
        if (IsRootBlock(rpBlock)) {
            rpBlock->m_next = pFreeRoots;
            pFreeRoots = rpBlock;
        } else {
            Block* pBlock = rpBlock;
            hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), pBlock);
        }
    }

    if (pFreeRoots) {
        BSAutoLock<BSNonReentrantSpinLock> lock(FreeRootBlocksProtect);
        do {
            Block* pNext = pFreeRoots->m_next;
            pFreeRoots->m_next = pFreeRootBlocks;
            pFreeRootBlocks = pFreeRoots;
            pFreeRoots = pNext;
        } while (pFreeRoots);
    }

    if (iQueuedNonRoots) {
        int iCurrent = iNonRootsOnQueue;
        int iPrevious;
        do {
            iPrevious = iCurrent;
            iCurrent = _InterlockedCompareExchange(&iNonRootsOnQueue, iCurrent + iQueuedNonRoots, iPrevious);
        } while (iCurrent != iPrevious);
    }

    int iBytes = iAllocatedBytes;
    int iPrevious;
    const int iFreedBytes = iFreedBlocks * static_cast<int>(sizeof(Block));
    do {
        iPrevious = iBytes;
        iBytes = _InterlockedCompareExchange(&iAllocatedBytes, iBytes - iFreedBytes, iPrevious);
    } while (iBytes != iPrevious);
}
}   // namespace f4m_141d7cfa0

// @f4 0x141d7d150
// hkSignal2<hknpWorld *,hknpBodyManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpBodyManager *)>::call   hksignalslots.hxx:40
namespace f4m_141d7d160 {
struct Callback_141d7d160 {
    void* unk00;   // 00
    void* unk08;   // 08
    void* unk10;   // 10
    void* (*function)(void* a, void* b);  // 18
};

// src: reasoned; calls the stored function with the two arguments. Name unknown.
void* hkSignal2_GlobalSlot_call(const Callback_141d7d160* callback, void* a, void* b)
{
    return callback->function(a, b);
}
}   // namespace f4m_141d7d160

// @f4 0x141d7d160
// hkSignal2<hknpWorld *,hknpConstraintManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpConstraintManager *)>::call   hksignalslots.hxx:40
namespace f4m_141d7d170 {
struct Callback_141d7d170 {
    void* unk00;   // 00
    void* unk08;   // 08
    void* unk10;   // 10
    void* (*function)(void* a, void* b);  // 18
};

// src: reasoned; calls the stored function with the two arguments (a second callback type). Name unknown.
void* hkSignal2_GlobalSlot_call_2(const Callback_141d7d170* callback, void* a, void* b)
{
    return callback->function(a, b);
}
}   // namespace f4m_141d7d170

// @f4 0x141d7d170
// hkSignal2<hknpWorld *,hknpMotionManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpMotionManager *)>::call   hksignalslots.hxx:40
namespace f4m_141d7d180 {
// Reasoned: a stored callback (function pointer at 0x18).
struct FUN_141d7d180_Callback
{
    uint8_t unk00[0x18];
    void* (*function)(void* a, void* b); // 0x18

    void* hkSignal2_GlobalSlot_call_3(void* a, void* b) const;
};

void* FUN_141d7d180_Callback::hkSignal2_GlobalSlot_call_3(void* a, void* b) const
{
    return function(a, b);
}
}   // namespace f4m_141d7d180

// @f4 0x141d7d180
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<bhkTrapListener,void (__cdecl bhkTrapListener::*)(hknpWorld *,hknpBodyId)>::call   hksignalslots.hxx:58
namespace f4m_141d7d190 {
// hkSignal2_MemberSlot_call: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void hkSignal2_MemberSlot_call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI

// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t unknown000;
};

class __single_inheritance bhkTrapListener;  // src: RTTI

template void hkSignal2<hknpWorld*, hknpBodyId>::MemberSlot<bhkTrapListener, void (bhkTrapListener::*)(hknpWorld*, hknpBodyId)>::hkSignal2_MemberSlot_call(hknpWorld* p0, hknpBodyId p1);
}   // namespace f4m_141d7d190

// @f4 0x141d7d1a0
// hkSignal2<hknpWorld *,hknpSolverData *>::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpSolverData *)>::call   hksignalslots.hxx:58
namespace f4m_141d7d1b0 {
struct Object_141d7d1b0
{
    void hkSignal2_MemberSlot_call_2();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141d7d1b0::hkSignal2_MemberSlot_call_2()
{
    callback(context);
}
}   // namespace f4m_141d7d1b0

// @f4 0x141d7d1b0
// hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpConstraintCinfo   hksignalslots.hxx:58
namespace f4m_141d7d1c0 {
class hknpWorld;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;

// Typed integer handle (hkHandle<hkUint32, 0x7fffffff, Discriminant>).
template <class T, T InvalidValue, class Discriminant>
struct hkHandle
{
    T m_value;
};

typedef hkHandle<uint32_t, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

// The Bethesda physics world that listens to constraint signals.
class hknpBSWorld
{
public:
    uint8_t data[8];
};

// A signal slot that calls a member function on an object (hkSignal3::MemberSlot).
struct ConstraintMemberSlot
{
    typedef void (hknpBSWorld::*Method)(hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId);

    void* vtable;
    void* next;           // 0x08
    hknpBSWorld* object;  // 0x10
    Method method;        // 0x18

    void hkSignal3_MemberSlot_call(hknpWorld* world, const hknpConstraintCinfo* cinfo, hknpConstraintId id);
};

// Forwards the signal to the bound member function.
void ConstraintMemberSlot::hkSignal3_MemberSlot_call(hknpWorld* world, const hknpConstraintCinfo* cinfo, hknpConstraintId id)
{
    (object->*method)(world, cinfo, id);
}
}   // namespace f4m_141d7d1c0

// @f4 0x141d7d1d0
// hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraint   hksignalslots.hxx:58
namespace f4m_141d7d1e0 {
// hkSignal2_MemberSlot_call_3: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void hkSignal2_MemberSlot_call_3(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkHandle.h
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;  // src: RTTI
typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

class __single_inheritance hknpBSWorld;  // src: RTTI

template void hkSignal2<hknpWorld*, hknpConstraintId>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld*, hknpConstraintId)>::hkSignal2_MemberSlot_call_3(hknpWorld* p0, hknpConstraintId p1);
}   // namespace f4m_141d7d1e0

// @f4 0x141d7d1f0
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpBodyId)>::call   hksignalslots.hxx:58
namespace f4m_141d7d200 {
// hkSignal2_MemberSlot_call_4: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void hkSignal2_MemberSlot_call_4(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI

// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t unknown000;
};

class __single_inheritance hknpBSWorld;  // src: RTTI

template void hkSignal2<hknpWorld*, hknpBodyId>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld*, hknpBodyId)>::hkSignal2_MemberSlot_call_4(hknpWorld* p0, hknpBodyId p1);
}   // namespace f4m_141d7d200

// @f4 0x141d7d260
// hkTaskGraph::clear   hktaskgraph.inl:48
namespace f4m_141d7d270 {
class hkTask;

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkTask : public hkReferencedObject
{
};

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
};

// src: Havok (hkArrayUtil)
namespace hkArrayUtil
{
    template <class T>
    __forceinline void destruct(T* t, int numElements)   // HK_FORCE_INLINE in Havok
    {
        for (int i = numElements - 1; i >= 0; --i)
            t[i].~T();
    }
}

// src: Havok (hkArray<T, Allocator>, reduced to what clear() needs)
template <class T, class Allocator>
class hkArray
{
public:
    __forceinline void clear()   // HK_FORCE_INLINE in Havok
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 (hkTaskGraph)
class hkTaskGraph
{
public:
    // src: Havok (hkTaskGraph::TaskInfo)
    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;   // 00
        void* m_userData;          // 08
    };

    // src: Havok (hkTaskGraph::Dependency)
    struct Dependency
    {
        unsigned short m_parentId;
        unsigned short m_childId;
    };

    void clear();

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;                // 00
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;       // 10
};

// src: PC_PDB_2019 0x141d7d270
void hkTaskGraph::clear()
{
    m_tasks.clear();
    m_dependencies.clear();
}
}   // namespace f4m_141d7d270

// @f4 0x141d7d300
// hkArray<hknpCharacterProxy::ObjectInteraction,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141d7d310 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141d7d310

// @f4 0x141d7d360
// hkArray<hclFullClothJob,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141d7d370 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141d7d370

// @f4 0x141d7d5f0
// bhkBlockStreamAllocator<2048>::freeAllRemainingAllocations   bhkmemory.h:331
namespace f4m_141d7d600 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  volatile long value;
  void Lock() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct BSNonReentrantAutoLock {
  BSNonReentrantSpinLock *pLock;
  BSNonReentrantAutoLock(BSNonReentrantSpinLock &lock) : pLock(&lock) { pLock->Lock(); }
  ~BSNonReentrantAutoLock() {
    if (pLock)
      pLock->Unlock();
  }
};

struct hkBlockStreamBase {
  struct Block {
    void *m_header;
    Block *m_next;
    char m_data[4096 - 16];
  };
};

namespace BSTLocklessQueue {
template <class T, unsigned N, unsigned M> class PtrMultiProdCons;
}
typedef BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0> BlockQueue;

extern hkBlockStreamBase::Block *BSTLocklessQueue_PtrMultiProdCons_Next(BlockQueue *self) throw();
extern bool BSTLocklessQueue_PtrMultiProdCons_TryAdd(BlockQueue *self, hkBlockStreamBase::Block *apElement) throw();
extern void hkMemoryRouter_alignedFree(hkMemoryAllocator &b, void *p) throw();

class hkBlockStreamAllocator : public hkReferencedObject {
public:
  virtual hkBlockStreamBase::Block *blockAlloc() = 0;
  virtual void blockFree(hkBlockStreamBase::Block **blocks, int nblocks) = 0;
  virtual int getBytesUsed() = 0;
  virtual int getMaxBytesUsed() = 0;
  virtual void freeAllRemainingAllocations() = 0;
};

template <int N> class bhkBlockStreamAllocator : public hkBlockStreamAllocator {
public:
  virtual void freeAllRemainingAllocations();

  BlockQueue *pBlockQueue;
  hkBlockStreamBase::Block *pRootBlocks;
  hkBlockStreamBase::Block *pFreeRootBlocks;
  BSNonReentrantSpinLock FreeRootBlocksProtect;
  volatile int iAllocatedBytes;
  volatile int iMaxAllocatedBytes;
  volatile long iNonRootsOnQueue;
};

// src: PC_PDB_2019 0x141d7d600
template <> void bhkBlockStreamAllocator<2048>::freeAllRemainingAllocations() {
  hkBlockStreamBase::Block *proots = 0;
  int iRoots = 0;
  if (iNonRootsOnQueue > 0) {
    int iFreed = 0;
    for (hkBlockStreamBase::Block *pBlock = BSTLocklessQueue_PtrMultiProdCons_Next(pBlockQueue); pBlock;
         pBlock = BSTLocklessQueue_PtrMultiProdCons_Next(pBlockQueue)) {
      if (pBlock >= pRootBlocks && pBlock < pRootBlocks + 2048) {
        pBlock->m_next = proots;
        ++iRoots;
        proots = pBlock;
      } else {
        hkMemoryRouter_alignedFree(hkMemoryRouter::getInstance().heap(), pBlock);
        ++iFreed;
      }
    }
    long iOld = iNonRootsOnQueue;
    for (;;) {
      long iCmp = iOld;
      iOld = _InterlockedCompareExchange(&iNonRootsOnQueue, iCmp - iFreed, iCmp);
      if (iOld == iCmp)
        break;
    }
  }
  if (iRoots) {
    hkBlockStreamBase::Block **ppLink = &proots;
    hkBlockStreamBase::Block *pBlock = proots;
    do {
      hkBlockStreamBase::Block *pNext = pBlock->m_next;
      if (BSTLocklessQueue_PtrMultiProdCons_TryAdd(pBlockQueue, pBlock))
        *ppLink = pNext;
      else
        ppLink = &pBlock->m_next;
      pBlock = pNext;
    } while (--iRoots);
    if (proots) {
      BSNonReentrantAutoLock lock(FreeRootBlocksProtect);
      while (proots) {
        hkBlockStreamBase::Block *pNext = proots->m_next;
        proots->m_next = pFreeRootBlocks;
        pFreeRootBlocks = proots;
        proots = pNext;
      }
    }
  } else if (pFreeRootBlocks) {
    BSNonReentrantAutoLock lock(FreeRootBlocksProtect);
    hkBlockStreamBase::Block *pBlock = pFreeRootBlocks;
    bool bAdded = true;
    while (pBlock && bAdded) {
      hkBlockStreamBase::Block *pNext = pBlock->m_next;
      bAdded = BSTLocklessQueue_PtrMultiProdCons_TryAdd(pBlockQueue, pBlock);
      if (bAdded == true)
        pBlock = pNext;
    }
    pFreeRootBlocks = pBlock;
  }
}
}   // namespace f4m_141d7d600

// @f4 0x141d7d7e0
// bhkBlockStreamAllocator<2048>::getBytesUsed   bhkmemory.h:315
namespace f4m_141d7d7f0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
};
int bhkBlockStreamAllocator_getBytesUsed(const UnknownRecord* record)
{
    return record->unk2c;
}
}   // namespace f4m_141d7d7f0

// @f4 0x141d7d7f0
// bhkBlockStreamAllocator<2048>::getCapacity   bhkmemory.h:327
namespace f4m_141d7d800 {
struct hkBlockStreamBase
{
    struct Block;
};

namespace BSTLocklessQueue
{
    template <class T, unsigned int Capacity, unsigned int SpinCount>
    class PtrMultiProdCons
    {
    public:
        unsigned int GetSize() const
        {
            const int write = m_write & (Capacity - 1);
            const int read = m_read & (Capacity - 1);
            if (write >= read) {
                return write - read;
            }
            return write - read + Capacity;
        }

    private:
        T* m_entries[Capacity];
        __declspec(align(128)) volatile unsigned int m_read;
        __declspec(align(128)) volatile unsigned int m_readComplete;
        __declspec(align(128)) volatile unsigned int m_write;
        __declspec(align(128)) volatile unsigned int m_writeReserve;
    };
}

template <int NumBlocks>
class bhkBlockStreamAllocator : public hkReferencedObject
{
public:
    virtual int getCapacity() const;

private:
    typedef hkBlockStreamBase::Block Block;
    BSTLocklessQueue::PtrMultiProdCons<Block, 2 * NumBlocks, 0>* m_freeBlocks;
    Block* m_blockPool;
    Block* m_extraBlocks;
    volatile unsigned int m_extraBlocksLock;
    volatile unsigned int m_bytesUsed;
};

// src: PC_PDB_2019 0x141d7d800
template <>
int bhkBlockStreamAllocator<2048>::getCapacity() const
{
    return static_cast<int>(m_bytesUsed + m_freeBlocks->GetSize() * static_cast<hk_size_t>(4096));
}
}   // namespace f4m_141d7d800

// @f4 0x141d7d840
// hkArrayBase<hclFullClothJob>::getCapacity   hkarray.inl:47
namespace f4m_141d7d850 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_141d7d850

// @f4 0x141d7d850
// hclClothData::getClothState   hclclothdata.inl:87
namespace f4m_141d7d860 {
// Reasoned: pointer i of the array at 0x58.
struct FUN_141d7d860_Object
{
    void* hclClothData_getClothState(int32_t index) const;

    uint8_t unk00[0x58];
    void**  items; // 0x58
};

void* FUN_141d7d860_Object::hclClothData_getClothState(int32_t index) const
{
    return items[index];
}
}   // namespace f4m_141d7d860

// @f4 0x141d7d860
// hclClothInstance::getCurrentState   hclclothinstance.inl:10
namespace f4m_141d7d870 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int hclClothInstance_getCurrentState(const UnknownRecord* record)
{
    return record->unk18;
}
}   // namespace f4m_141d7d870

// @f4 0x141d7d870
// bhkBlockStreamAllocator<2048>::getMaxBytesUsed   bhkmemory.h:318
namespace f4m_141d7d880 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int bhkBlockStreamAllocator_getMaxBytesUsed(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_141d7d880

// @f4 0x141d7d880
// bhkBlockStreamAllocator<2048>::getMemoryStatistics   bhkmemory.h:406
namespace f4m_141d7d890 {
namespace hkMemoryAllocator
{
struct MemoryStatistics
{
    long long m_allocated;
    long long m_inUse;
    long long m_peakInUse;
    long long m_available;
    long long m_totalAvailable;
    long long m_largestBlock;
};
}

class hkBlockStreamAllocator
{
public:
    virtual ~hkBlockStreamAllocator();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual int getBlockCount() const;
};

template <int BLOCK_SIZE>
class bhkBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
    void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const;

private:
    uint8_t pad10[0x24];
    volatile int iAllocatedBytes;
    volatile int iMaxAllocatedBytes;
    volatile int iNonRootsOnQueue;
};

template <int BLOCK_SIZE>
void bhkBlockStreamAllocator<BLOCK_SIZE>::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const
{
    statsOut.m_allocated = getBlockCount();
    statsOut.m_inUse = iAllocatedBytes;
    statsOut.m_peakInUse = iMaxAllocatedBytes;
    statsOut.m_available = getBlockCount() - iAllocatedBytes;
    statsOut.m_totalAvailable = getBlockCount();
    statsOut.m_largestBlock = 0x1000;
}

// src: PC_PDB_2019 0x141d7d890
void bhkBlockStreamAllocator_getMemoryStatistics(bhkBlockStreamAllocator<2048>* obj, hkMemoryAllocator::MemoryStatistics& statsOut)
{
    obj->getMemoryStatistics(statsOut);
}
}   // namespace f4m_141d7d890

// @f4 0x141d7d8f0
// hkMultiMap<unsigned int,unsigned int,hkMultiMapOperations<unsigned int>,hkContainerHeapAllocator>::getNext   hkmultimap.h:248
namespace f4m_141d7d900 {
class Dummy;

template <class KEY>
struct hkMultiMapOperations;

template <class KEY, class VAL, class OPS, class ALLOCATOR>
class hkMultiMap
{
public:
    Dummy* getNext(Dummy* iterator, KEY key) const;

private:
    struct MapElement
    {
        KEY key;
        VAL value;
    };

    MapElement* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x141d7d900
template <>
Dummy* hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator>::getNext(
    Dummy* iterator, unsigned int key) const
{
    int index = static_cast<int>(reinterpret_cast<intptr_t>(iterator)) + 1;
    for (;;) {
        for (; index <= m_hashMod; ++index) {
            const unsigned int entryKey = m_elem[index].key;
            if (entryKey == static_cast<unsigned int>(-1)) {
                return reinterpret_cast<Dummy*>(static_cast<intptr_t>(m_hashMod + 1));
            }
            if (entryKey == key) {
                return reinterpret_cast<Dummy*>(static_cast<intptr_t>(index));
            }
        }
        index = 0;
    }
}
}   // namespace f4m_141d7d900

// @f4 0x141d7da10
// hkMultiMap<unsigned int,unsigned int,hkMultiMapOperations<unsigned int>,hkContainerHeapAllocator>::insert   hkmultimap.cxx:184
namespace f4m_141d7da20 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMultiMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(int newcap);

public:
    // Adds key/val (duplicate keys are kept).
    // src: PC_PDB_2019 0x141d7da20
    void insert(KEY key, VAL val)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
        }

        m_numElems += 1;
        m_elem[i].key = key;
        m_elem[i].val = val;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator;

template void hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator>::insert(unsigned int key, unsigned int val);
}   // namespace f4m_141d7da20

// @f4 0x141d7dae0
// hkSignal2<hknpWorld *,hknpBodyManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpBodyManager *)>::matchMethod   hksignalslots.hxx:41
namespace f4m_141d7daf0 {
int hkSignal2_GlobalSlot_matchMethod(void* a, void* b, int c)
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
}   // namespace f4m_141d7daf0

// @f4 0x141d7db00
// hkSignal2<hknpWorld *,hknpConstraintManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpConstraintManager *)>::matchMethod   hksignalslots.hxx:41
namespace f4m_141d7db10 {
int hkSignal2_GlobalSlot_matchMethod_2(void* a, void* b, int c)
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
}   // namespace f4m_141d7db10

// @f4 0x141d7db20
// hkSignal2<hknpWorld *,hknpMotionManager *>::GlobalSlot<void (__cdecl*)(hknpWorld *,hknpMotionManager *)>::matchMethod   hksignalslots.hxx:41
namespace f4m_141d7db30 {
int hkSignal2_GlobalSlot_matchMethod_3(void* a, void* b, int c)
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
}   // namespace f4m_141d7db30

// @f4 0x141d7db40
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<bhkTrapListener,void (__cdecl bhkTrapListener::*)(hknpWorld *,hknpBodyId)>::matchMethod   hksignalslots.hxx:61
namespace f4m_141d7db50 {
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
}   // namespace f4m_141d7db50

// @f4 0x141d7db60
// hkSignal2<hknpWorld *,hknpSolverData *>::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpSolverData *)>::matchMethod   hksignalslots.hxx:61
namespace f4m_141d7db70 {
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
}   // namespace f4m_141d7db70

// @f4 0x141d7db80
// hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpConstraintCinfo   hksignalslots.hxx:61
namespace f4m_141d7db90 {
int hkSignal3_MemberSlot_matchMethod(void* a, void* b, int c)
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
}   // namespace f4m_141d7db90

// @f4 0x141d7dba0
// hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraint   hksignalslots.hxx:61
namespace f4m_141d7dbb0 {
int hkSignal2_MemberSlot_matchMethod_3(void* a, void* b, int c)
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
}   // namespace f4m_141d7dbb0

// @f4 0x141d7dbc0
// hkSignal2<hknpWorld *,hknpBodyId>::MemberSlot<hknpBSWorld,void (__cdecl hknpBSWorld::*)(hknpWorld *,hknpBodyId)>::matchMethod   hksignalslots.hxx:61
namespace f4m_141d7dbd0 {
int hkSignal2_MemberSlot_matchMethod_4(void* a, void* b, int c)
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
}   // namespace f4m_141d7dbd0

// @f4 0x141d7dbe0
// bhkTrapListener::onBodyAddedSignal   bhkworld.h:872
namespace f4m_141d7dbf0 {
// An interface with a function in its fifth virtual slot.
struct Interface_141d7dbf0
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();  // 20
};

// A handle passed by value whose destructor does nothing in this build; the callee owns its copy.
struct Handle_141d7dbf0
{
	void* m_object;  // 00

	~Handle_141d7dbf0() {}
};

// Calls the object's fifth virtual function; the handle argument is unused.
void bhkTrapListener_onBodyAddedSignal(Interface_141d7dbf0* a_object, Handle_141d7dbf0 a_handle)
{
	a_object->Unk20();
}
}   // namespace f4m_141d7dbf0

// @f4 0x141d7dbf0
// bhkTrapListener::onBodyRemovedSignal   bhkworld.h:871
namespace f4m_141d7dc00 {
// An interface with a function in its fifth virtual slot.
struct Interface_141d7dbf0
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();  // 20
};

// A handle passed by value whose destructor does nothing in this build; the callee owns its copy.
struct Handle_141d7dbf0
{
	void* m_object;  // 00

	~Handle_141d7dbf0() {}
};

// Calls the object's fourth virtual function; the handle argument is unused.
void bhkTrapListener_onBodyRemovedSignal(Interface_141d7dbf0* a_object, Handle_141d7dbf0 a_handle)
{
	a_object->Unk18();
}
}   // namespace f4m_141d7dc00

// @f4 0x141d7dc00
// hkMultiMap<unsigned int,unsigned int,hkMultiMapOperations<unsigned int>,hkContainerHeapAllocator>::remove   hkmultimap.cxx:416
namespace f4m_141d7dc10 {
// Success/failure result type.  // src: PDB 1.10.155
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: PDB 1.10.155
struct hkResult
{
    hkResultEnum m_enum;
};

// One (key, value) slot of the multi map.  // src: PDB 1.10.155
struct hkMultiMapPair
{
    unsigned int key;
    unsigned int val;
};

// Hash table header of hkMultiMap<unsigned int, unsigned int, ...>.  // src: PDB 1.10.155
struct hkMultiMapUint
{
    hkMultiMapPair* m_elem;
    int m_numElems;
    int m_hashMod;
};

class Dummy;
typedef Dummy* Iterator;

// Removes the pair stored at the given iterator.  // src: PDB 1.10.155
extern "C" void hkMultiMap_remove(hkMultiMapUint* self, Iterator it);

// Returns the iterator of the pair, or the end iterator when absent.  // src: PDB 1.10.155
static Iterator findKeyWithValue(const hkMultiMapUint* self, unsigned int key, unsigned int val)
{
    for (unsigned int i = (key >> 4) * 2654435761U & self->m_hashMod;
         self->m_elem[i].key != (unsigned int)-1;
         i = (i + 1) & self->m_hashMod)
    {
        const hkMultiMapPair& pair = self->m_elem[i];
        if (pair.key == key && pair.val == val)
        {
            return (Iterator)(unsigned __int64)i;
        }
    }
    return (Iterator)(__int64)(self->m_hashMod + 1);
}

// Removes the pair with this key and value, reporting the outcome.  // src: PDB 1.10.155
// hkMultiMap<unsigned int, unsigned int>::remove(key, val)       // src: PDB 1.10.155
hkResult* hkMultiMap_remove_2(hkMultiMapUint* self, hkResult* result, unsigned int key, unsigned int val)
{
    Iterator it = findKeyWithValue(self, key, val);

    if ((int)(__int64)it <= self->m_hashMod)
    {
        hkMultiMap_remove(self, it);
        result->m_enum = HK_SUCCESS;
    }
    else
    {
        result->m_enum = HK_FAILURE;
    }
    return result;
}
}   // namespace f4m_141d7dc10

// @f4 0x141d7dca0
// hkMultiMap<unsigned int,unsigned int,hkMultiMapOperations<unsigned int>,hkContainerHeapAllocator>::remove   hkmultimap.cxx:337
namespace f4m_141d7dcb0 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMultiMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x141d7dcb0
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
            if ((i >= lo) && (hash > empty))
            {
                continue;
            }
            else if ((i < empty) && (hash > empty || hash <= i))
            {
                continue;
            }
            else if (hash > empty && hash < lo)
            {
                continue;
            }
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator;

template void hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator>::remove(Dummy* it);
}   // namespace f4m_141d7dcb0

// @f4 0x141d7dd90
// hkArray<hclFullClothJob,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141d7dda0 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141d7dda0

// @f4 0x141d7ddf0
// hkMultiMap<unsigned int,unsigned int,hkMultiMapOperations<unsigned int>,hkContainerHeapAllocator>::resizeTable   hkmultimap.cxx:442
namespace f4m_141d7de00 {
// src: PC_PDB_2019 0x141d7de00 hkMultiMap<u32,u32,...>::resizeTable
struct hkResult { int res; };
struct hkAllocObj;
struct hkAllocVT { void* v0; void* (*bufAlloc)(hkAllocObj*, int); void (*bufFree)(hkAllocObj*, void*, int); };
struct hkAllocObj { hkAllocVT* vt; };
extern hkAllocObj hkContainerHeapAllocator_s_alloc;
struct hkPair { uint32_t key; uint32_t value; };
struct hkMultiMapU32 { hkPair* m_elem; int m_numElems; int m_hashMod; };
void hkMultiMap_insert(hkMultiMapU32* self, uint32_t key, uint32_t value);
hkResult* hkMultiMap_resizeTable(hkMultiMapU32* self, hkResult* ret, int newcap)
{
  int numElems = self->m_numElems & 0x80000000;
  int oldcap = self->m_hashMod + 1;
  hkPair* oldElem = self->m_elem;
  hkPair* e = (hkPair*)hkContainerHeapAllocator_s_alloc.vt->bufAlloc(&hkContainerHeapAllocator_s_alloc, newcap * 8);
  if (!e) { ret->res = 1; return ret; }
  self->m_elem = e;
  for (int64_t i = 0; i < newcap; i++) self->m_elem[i].key = 0xffffffff;
  self->m_numElems = 0;
  self->m_hashMod = newcap - 1;
  for (int64_t i = 0; i < oldcap; i++) {
    if (oldElem[i].key != 0xffffffff) hkMultiMap_insert(self, oldElem[i].key, oldElem[i].value);
  }
  if (!numElems) hkContainerHeapAllocator_s_alloc.vt->bufFree(&hkContainerHeapAllocator_s_alloc, oldElem, oldcap * 8);
  ret->res = 0;
  return ret;
}
}   // namespace f4m_141d7de00

// @f4 0x141d7df10
// hkRefPtr<hclBSClothParameterizedWindAction>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141d7df20 {
class hkClass;

// src: Havok 2014.1.0 SDK
namespace hkAtomic {
template <typename T>
inline bool compareAndSwap(T* address, const T& oldValue, const T& newValue) {
    return _InterlockedCompareExchange(reinterpret_cast<long*>(address), static_cast<long>(newValue),
                                       static_cast<long>(oldValue)) == static_cast<long>(oldValue);
}
}

// src: Havok 2014.1.0 SDK
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK
class hkReferencedObject : public hkBaseObject {
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const {
        return (m_memSizeAndRefCount >> 16) & 0xFFFF;
    }

    void removeReference() const {
        if (getMemorySizeAndFlags() != 0) {
            unsigned int* addr = const_cast<unsigned int*>(&m_memSizeAndRefCount);
            unsigned int oldVal, newVal;
            do {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (!hkAtomic::compareAndSwap<unsigned int>(addr, oldVal, newVal));

            if ((newVal & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    unsigned int m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK
template <class TYPE>
class hkRefPtr {
public:
    void setAndDontIncrementRefCount(TYPE* e);

    TYPE* m_pntr;
};

// Releases the object currently held, unless it is the one being set, and takes over the new pointer without
// adding a reference.
// src: Havok 2014.1.0 SDK
template <class TYPE>
void hkRefPtr<TYPE>::setAndDontIncrementRefCount(TYPE* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}

template void hkRefPtr<hkReferencedObject>::setAndDontIncrementRefCount(hkReferencedObject* e);
}   // namespace f4m_141d7df20

// @f4 0x141d7df80
// hkRefPtr<hclBSWorld>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141d7df90 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141d7df90

// @f4 0x141d7dff0
// hkRefPtr<hkTaskQueue>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141d7e000 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_2(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141d7e000

// @f4 0x141d7e060
// hkRefPtr<hkbnpPhysicsInterface>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141d7e070 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_3(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141d7e070

// @f4 0x141d7e0d0
// hkRefPtr<hknpBSWorld>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141d7e0e0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_4(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141d7e0e0

// @f4 0x141d7e140
// hkRefPtr<hknpBroadPhaseConfig>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141d7e150 {
struct FUN_141d7e150_Object {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Destroy();
    volatile long bits;
};

struct FUN_141d7e150_Pointer {
    FUN_141d7e150_Object* object;
};

// Assigns a new object to the pointer: atomically drops the low 16-bit count of the previous one, destroying it at zero.
void hkRefPtr_setAndDontIncrementRefCount_5(FUN_141d7e150_Pointer* pointer, FUN_141d7e150_Object* object)
{
    FUN_141d7e150_Object* previous = pointer->object;
    if (previous && previous != object && *((uint16_t*)&previous->bits + 1)) {
        long oldBits;
        long newBits;
        do {
            oldBits = previous->bits;
            newBits = (oldBits & 0xffff0000) | ((oldBits - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&previous->bits, newBits, oldBits) != oldBits);
        if ((uint16_t)newBits == 0) {
            previous->Destroy();
        }
    }
    pointer->object = object;
}
}   // namespace f4m_141d7e150

// @f4 0x141d7e270
// hknpBodyQualityLibrary::updateEntry   hknpbodyqualitylibrary.inl:19
namespace f4m_141d7e280 {
struct hknpBodyQualityId {
    unsigned char m_value;
};

class hknpBodyQuality {
public:
    int m_priority;
    hkUint32 m_supportedFlags;
    hkUint32 m_requestedFlags;
    float m_motionWeldTolerance;
};

class hkString {
public:
    static int memCmp(const void* left, const void* right, int numBytes);
};

template <class Arg>
class hkSignal1 {
    struct Slot {
        virtual ~Slot();
        virtual void* getObject() const = 0;
        virtual void call(Arg arg) = 0;
        hkUlong m_next;

        bool isDisconnected() const
        {
            return (reinterpret_cast<const unsigned char&>(m_next) & 3) != 0;
        }
    };

    hkUlong m_slots;

public:
    __forceinline void _fire(Arg arg)
    {
        const unsigned mask = 3;
        m_slots &= ~hkUlong(2);
        m_slots |= 1;
        hkUlong* link = &m_slots;
        for (Slot* slot = reinterpret_cast<Slot*>(m_slots & ~hkUlong(mask)); slot;) {
            Slot* next = reinterpret_cast<Slot*>(slot->m_next & ~hkUlong(mask));
            if (slot->isDisconnected()) {
                delete slot;
                *link = (static_cast<unsigned>(*link) & mask) | reinterpret_cast<hkUlong>(next);
            } else {
                slot->call(arg);
                if (slot->isDisconnected()) {
                    delete slot;
                    *link = (static_cast<unsigned>(*link) & mask) | reinterpret_cast<hkUlong>(next);
                } else {
                    link = &slot->m_next;
                }
            }
            slot = next;
        }
        m_slots &= ~hkUlong(mask);
    }
};

class hknpBodyQualityLibrary : public hkReferencedObject {
public:
    void updateEntry(hknpBodyQualityId id, const hknpBodyQuality& quality);

private:
    hkSignal1<hknpBodyQualityId> m_entryModifiedSignal;
    unsigned char m_entryAlignment[8];
    hknpBodyQuality m_entries[32];
};

// src: PC_PDB_2019 0x141d7e280
void hknpBodyQualityLibrary::updateEntry(hknpBodyQualityId id, const hknpBodyQuality& quality)
{
    if (hkString::memCmp(&m_entries[id.m_value], &quality, sizeof quality) != 0) {
        const unsigned char index = id.m_value;
        m_entries[index] = quality;
        const hknpBodyQualityId modifiedId = {index};
        m_entryModifiedSignal._fire(modifiedId);
    }
}
}   // namespace f4m_141d7e280

// @f4 0x142af73e0
// `dynamic initializer for '`anonymous namespace'::bhkTaskSchedule::TaskArrayLock''   bhkworld.cpp:457
namespace f4m_142af73f0 {
extern unsigned char DAT_146542c88[];
extern unsigned char destroy_TaskArrayLock[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_f(void (*)());

void init_TaskArrayLock()
{
    InitializeCriticalSection(&DAT_146542c88);
    atexit_f((void (*)())&destroy_TaskArrayLock);
}
}   // namespace f4m_142af73f0

// @f4 0x142af7410
// `dynamic initializer for '`anonymous namespace'::bhkTaskSchedule::TasksAvailSema''   bhkworld.cpp:462
namespace f4m_142af7420 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.


int atexit_f(void* destructor);

extern unsigned char destroy_TasksAvailSema[];
extern HANDLE DAT_146542cb0;

void init_TasksAvailSema()
{
    DAT_146542cb0 = CreateSemaphoreA(NULL, 0, 0x40000000, NULL);
    atexit_f(destroy_TasksAvailSema);
}
}   // namespace f4m_142af7420

// @f4 0x142af7440
// `dynamic initializer for 'bhkWorld::WindActionPoolA''   bhkworld.cpp:744
namespace f4m_142af7450 {
extern unsigned char bhkWorld_WindActionPoolA[];
extern unsigned char DAT_146542cc8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_WindActionPoolA();

void init_WindActionPoolA()
{
    BSTArrayHeapAllocator_ctor(bhkWorld_WindActionPoolA);
    BSTArrayBase_ctor(DAT_146542cc8);
    atexit_f(destroy_WindActionPoolA);
}
}   // namespace f4m_142af7450

// @f4 0x142af7470
// `dynamic initializer for 'bhkWorld::bFindContactPointsOnAddS''   bhkworld.cpp:748
namespace f4m_142af7480 {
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
extern Setting bhkWorld_bFindContactPointsOnAddS;   // INISetting "bFindContactPointsOnAdd:HAVOK"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bFindContactPointsOnAddS();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFindContactPointsOnAdd:HAVOK": registers it with the INISettingCollection.
// src: STRING "bFindContactPointsOnAdd:HAVOK" (the key of the setting at bhkWorld_bFindContactPointsOnAddS)
void InitINISetting_bFindContactPointsOnAdd_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bhkWorld_bFindContactPointsOnAddS);
    etMemContextS = uiSaved;
    atexit_f(destroy_bFindContactPointsOnAddS);
}
}   // namespace f4m_142af7480

// @f4 0x142af74d0
// `dynamic initializer for 'bhkWorld::ms_RTTI''   bhkworld.cpp:123
namespace f4m_142af74e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkWorld_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkWorld type by name.  src: STRING "bhkWorld"
void init_ms_RTTI()
{
    NiRTTI_ctor(&bhkWorld_ms_RTTI, "bhkWorld", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af74e0

// @f4 0x142af74f0
// BSClothJobs::`dynamic initializer for 'ClothJobA''   bhkworld.cpp:528
namespace f4m_142af7500 {
void BSClothJobs_destroy_ClothJobA();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void BSClothJobs_init_ClothJobA()
{
    atexit_f(BSClothJobs_destroy_ClothJobA);
}
}   // namespace f4m_142af7500

// @f4 0x142af7500
// DeferredPhysicsWorld::`dynamic initializer for 'CommandA''   bhkworld.cpp:3018
namespace f4m_142af7510 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
int atexit_f(void (*function)());
void DeferredPhysicsWorld_destroy_CommandA();

extern BSTArrayHeapAllocator DeferredPhysicsWorld_CommandA;
extern BSTArrayBase DAT_146542ce0;

// Constructs the global array at startup and registers its destructor.
void DeferredPhysicsWorld_init_CommandA()
{
    BSTArrayHeapAllocator_ctor(&DeferredPhysicsWorld_CommandA);
    BSTArrayBase_ctor(&DAT_146542ce0);
    atexit_f(DeferredPhysicsWorld_destroy_CommandA);
}
}   // namespace f4m_142af7510

// @f4 0x142af7530
// `anonymous namespace'::`dynamic initializer for 'TheadLocalColObjDeferredReleaseA''   bhkworld.cpp:216
namespace f4m_142af7540 {
extern unsigned char DAT_146542c70[];
extern unsigned char DAT_146542c80[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_TheadLocalColObjDeferredReleaseA();

void init_TheadLocalColObjDeferredReleaseA()
{
    BSTArrayHeapAllocator_ctor(DAT_146542c70);
    BSTArrayBase_ctor(DAT_146542c80);
    atexit_f(destroy_TheadLocalColObjDeferredReleaseA);
}
}   // namespace f4m_142af7540

// @f4 0x142af7560
// DeferredPhysicsWorld::`dynamic initializer for 'ThreadRegisterationLock''   bhkworld.cpp:3061
namespace f4m_142af7570 {
extern uint32_t DAT_146542cec;

void DeferredPhysicsWorld_init_ThreadRegisterationLock()
{
    DAT_146542cec = 0;
}
}   // namespace f4m_142af7570

// @f4 0x142af7570
// `anonymous namespace'::`dynamic initializer for 'bDebugMultithreaded''   bhkworld.cpp:141
namespace f4m_142af7580 {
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
extern Setting DAT_143851f58;   // INISetting "bDebugMultithreaded:HAVOK"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bDebugMultithreaded();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDebugMultithreaded:HAVOK": registers it with the INISettingCollection.
// src: STRING "bDebugMultithreaded:HAVOK" (the key of the setting at DAT_143851f58)
void InitINISetting_bDebugMultithreaded_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143851f58);
    etMemContextS = uiSaved;
    atexit_f(destroy_bDebugMultithreaded);
}
}   // namespace f4m_142af7580

// @f4 0x142af75d0
// `anonymous namespace'::`dynamic initializer for 'bEnableContactCaching''   bhkworld.cpp:148
namespace f4m_142af75e0 {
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
extern Setting DAT_143851f88;   // INISetting "bEnableContactCaching:HAVOK"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bEnableContactCaching();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableContactCaching:HAVOK": registers it with the INISettingCollection.
// src: STRING "bEnableContactCaching:HAVOK" (the key of the setting at DAT_143851f88)
void InitINISetting_bEnableContactCaching_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143851f88);
    etMemContextS = uiSaved;
    atexit_f(destroy_bEnableContactCaching);
}
}   // namespace f4m_142af75e0

// @f4 0x142af7630
// `dynamic initializer for 'bEnableThreadSafetyChecks''   bhkworld.cpp:108
namespace f4m_142af7640 {
extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_pCollection;                // game-settings collection pointer
extern unsigned char bEnableThreadSafetyChecks_f[];                 // bEnableThreadSafetyChecks setting
extern "C" __declspec(thread) int etMemContextS;      // dynamic-initialization guard

void SettingT_InitCollection();                    // initialize the game-settings collection
__int64 atexit_f(__int64);          // register an atexit callback
void destroy_bEnableThreadSafetyChecks();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

// Registers the thread-safety-checks setting with the game-settings collection. // src: PDB 1.10.155
__int64 init_bEnableThreadSafetyChecks()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_InitCollection();

    void* collection = (void*)SettingT_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, bEnableThreadSafetyChecks_f);

    etMemContextS = savedGuard;

    return atexit_f((__int64)destroy_bEnableThreadSafetyChecks);
}
}   // namespace f4m_142af7640

// @f4 0x142af7690
// `anonymous namespace'::`dynamic initializer for 'bUseWorldLockS''   bhkworld.cpp:144
namespace f4m_142af76a0 {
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
extern Setting DAT_143851f70;   // INISetting "bUseWorldLock:HAVOK"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseWorldLockS();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWorldLock:HAVOK": registers it with the INISettingCollection.
// src: STRING "bUseWorldLock:HAVOK" (the key of the setting at DAT_143851f70)
void InitINISetting_bUseWorldLock_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143851f70);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseWorldLockS);
}
}   // namespace f4m_142af76a0

// @f4 0x142af76f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142af7700 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142af7700

// @f4 0x142af7860
// `anonymous namespace'::`dynamic initializer for 'spBodyQualityLibrary''   bhkworld.cpp:177
namespace f4m_142af7870 {
void destroy_spBodyQualityLibrary();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spBodyQualityLibrary()
{
    atexit_f(destroy_spBodyQualityLibrary);
}
}   // namespace f4m_142af7870

// @f4 0x142af7870
// BSClothJobs::`dynamic initializer for 'uNumSimSettleSteps''   bhkworld.cpp:543
namespace f4m_142af7880 {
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
extern Setting BSClothJobs_uNumSimSettleSteps;   // INISetting "uNumSimSettleSteps:Cloth"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void BSClothJobs_destroy_uNumSimSettleSteps();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uNumSimSettleSteps:Cloth": registers it with the INISettingCollection.
// src: STRING "uNumSimSettleSteps:Cloth" (the key of the setting at BSClothJobs_uNumSimSettleSteps)
void InitINISetting_uNumSimSettleSteps_Cloth()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSClothJobs_uNumSimSettleSteps);
    etMemContextS = uiSaved;
    atexit_f(BSClothJobs_destroy_uNumSimSettleSteps);
}
}   // namespace f4m_142af7880

// @f4 0x142af78d0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142af78e0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146542cf4;
extern float DAT_146542cf8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146542cf4 = fBS2HkScaleSC_f;
	DAT_146542cf8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142af78e0

// @f4 0x142bff9d0
// `dynamic atexit destructor for '`anonymous namespace'::bhkTaskSchedule::TaskArrayLock''
namespace f4m_142bff9e0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_146542c88;

void destroy_TaskArrayLock_2()
{
    DeleteCriticalSection(&DAT_146542c88);
}
}   // namespace f4m_142bff9e0

// @f4 0x142bff9e0
// `dynamic atexit destructor for '`anonymous namespace'::bhkTaskSchedule::TasksAvailSema''
namespace f4m_142bff9f0 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void* DAT_146542cb0; // bhkTaskSchedule::TasksAvailSema

void destroy_TasksAvailSema_2()
{
    CloseHandle(DAT_146542cb0);
}
}   // namespace f4m_142bff9f0

// @f4 0x142bff9f0
// `dynamic atexit destructor for 'bhkWorld::WindActionPoolA''
namespace f4m_142bffa00 {
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

extern uint32_t DAT_146542cc8[];
extern uint64_t bhkWorld_WindActionPoolA[];

struct RefCounted
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    uint32_t m8;
};

static inline void release_ref(void* p)
{
    RefCounted* obj = (RefCounted*)p;
    if (((obj->m8 >> 16) & 0xffff) != 0)
    {
        long* addr = (long*)&obj->m8;
        long oldValue;
        long newValue;
        do
        {
            oldValue = *addr;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(addr, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
        {
            obj->vf3();
        }
    }
}

void destroy_WindActionPoolA(void)
{
    uint64_t* data = (uint64_t*)bhkWorld_WindActionPoolA[0];
    if (data != 0)
    {
        uint32_t count = (&DAT_146542cc8[0])[0];
        uint64_t* cur = data;
        uint64_t zero = 0;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                void* item = (void*)cur[0];
                if (item != 0)
                {
                    release_ref(item);
                }
                (&cur[0])[0] = zero;
                cur = (uint64_t*)((uint8_t*)cur + 8);
                remaining--;
            } while (remaining != 0);
        }
        BSTArrayHeapAllocator_Deallocate((void*)bhkWorld_WindActionPoolA);
        (&DAT_146542cc8[0])[0] = (uint32_t)zero;
    }
    BSTArrayBase_dtor((void*)DAT_146542cc8);
    BSTArrayHeapAllocator_dtor((void*)bhkWorld_WindActionPoolA);
}
}   // namespace f4m_142bffa00

// @f4 0x142bffab0
// `dynamic atexit destructor for 'bhkWorld::bFindContactPointsOnAddS''
namespace f4m_142bffac0 {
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
extern void* bhkWorld_bFindContactPointsOnAddS;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bFindContactPointsOnAdd:HAVOK" (the key of the setting at bhkWorld_bFindContactPointsOnAddS)
void DestroyINISetting_bFindContactPointsOnAdd_HAVOK()
{
	bhkWorld_bFindContactPointsOnAddS = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&bhkWorld_bFindContactPointsOnAddS));
	Setting_dtor(&bhkWorld_bFindContactPointsOnAddS);
}
}   // namespace f4m_142bffac0

// @f4 0x142bffaf0
// BSClothJobs::`dynamic atexit destructor for 'ClothJobA''
namespace f4m_142bffb00 {
class Heap_142bffb00 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Free(void* block, uint32_t size);  // slot 4
};
struct Element_142bffb00 {
    char data[0x40];
};
union Capacity_142bffb00 {
    int32_t raw;
    struct {
        uint32_t count : 30;
        uint32_t flags : 2;
    } bits;
};
extern char hkContainerHeapAllocator_s_alloc[];
extern void* BSClothJobs_ClothJobA;
extern uint32_t DAT_143851fa8;
extern Capacity_142bffb00 DAT_143851fac;

// Frees the block at 0x143851fa0 (when owned, through the heap at 0x14382a4d0) and resets the buffer.
void BSClothJobs_destroy_ClothJobA()
{
    Capacity_142bffb00 capacity = DAT_143851fac;
    DAT_143851fa8 = 0;
    if (capacity.raw >= 0) {
        reinterpret_cast<Heap_142bffb00*>(hkContainerHeapAllocator_s_alloc)->Free(BSClothJobs_ClothJobA, capacity.bits.count * sizeof(Element_142bffb00));
    }
    BSClothJobs_ClothJobA = 0;
    DAT_143851fac.raw = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_142bffb00

// @f4 0x142bffb50
// DeferredPhysicsWorld::`dynamic atexit destructor for 'CommandA''
namespace f4m_142bffb60 {
struct RegistryEntry;

struct EntryAllocation
{
    uint8_t* data;
    size_t capacity;
};

extern EntryAllocation DeferredPhysicsWorld_CommandA;
extern uint32_t DAT_146542ce0;

void DeferredPhysicsWorld_ThreadLocalCommands_dtor(RegistryEntry* entry);
void BSTArrayHeapAllocator_Deallocate(EntryAllocation* allocation);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(EntryAllocation* allocation);

void DeferredPhysicsWorld_destroy_CommandA()
{
    uint8_t* entry = DeferredPhysicsWorld_CommandA.data;
    if (entry)
    {
        uint32_t count = DAT_146542ce0;
        if (count)
        {
            size_t remaining = count;
            const size_t entrySize = 0xa8;
            do
            {
                DeferredPhysicsWorld_ThreadLocalCommands_dtor(reinterpret_cast<RegistryEntry*>(entry));
                entry += entrySize;
            }
            while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&DeferredPhysicsWorld_CommandA);
        DAT_146542ce0 = 0;
    }
    BSTArrayBase_dtor(&DAT_146542ce0);
    return BSTArrayHeapAllocator_dtor(&DeferredPhysicsWorld_CommandA);
}
}   // namespace f4m_142bffb60

// @f4 0x142bffbc0
// `anonymous namespace'::`dynamic atexit destructor for 'TheadLocalColObjDeferredReleaseA''
namespace f4m_142bffbd0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_146542c80;
extern void* DAT_146542c70;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void destroy_TheadLocalColObjDeferredReleaseA()
{
    Object* value13 = (Object*)DAT_146542c70;
    if (DAT_146542c70 != 0)
    {
        Object* value12 = (Object*)DAT_146542c70;
        if (DAT_146542c80 != 0)
        {
            void* value = DAT_146542c70;
            int value2 = DAT_146542c80;
            unsigned __int64 cur = (unsigned int)value2;
            Object* cur2 = (Object*)value;
            Object2* value11;
            do
            {
                value11 = (Object2*)cur2->m0;
                if (cur2->m0 != 0)
                {
                    Object2* value10 = (Object2*)cur2->m0;
                    if (cur2->m10 != 0)
                    {
                        void* value5 = cur2->m0;
                        int value6 = cur2->m10;
                        Object2* cur3 = (Object2*)value5;
                        unsigned __int64 cur4 = (unsigned int)value6;
                        do
                        {
                            if (cur3->m0 != 0)
                            {
                                Object3* value9 = cur3->m0;
                                long count0 = _InterlockedDecrement((long*)&cur3->m0->m8);
                                if (count0 == 0)
                                {
                                    value9->vf1();
                                }
                            }
                            cur3 = (Object2*)((uint8_t*)cur3 + 0x8);
                            cur4 = cur4 - 1;
                        } while ((cur4) != 0);
                        value10 = cur3;
                    }
                    BSTArrayHeapAllocator_Deallocate(cur2);
                    cur2->m10 = 0;
                    value11 = value10;
                }
                BSTArrayBase_dtor((uint8_t*)cur2 + 0x10);
                BSTArrayHeapAllocator_dtor(cur2);
                cur = cur - 1;
                cur2 = (Object*)((uint8_t*)cur2 + 0x18);
            } while ((cur) != 0);
            value12 = cur2;
        }
        BSTArrayHeapAllocator_Deallocate(&DAT_146542c70);
        DAT_146542c80 = 0;
        value13 = value12;
    }
    BSTArrayBase_dtor(&DAT_146542c80);
    BSTArrayHeapAllocator_dtor(&DAT_146542c70);
}
}   // namespace f4m_142bffbd0

// @f4 0x142bffca0
// `anonymous namespace'::`dynamic atexit destructor for 'bDebugMultithreaded''
namespace f4m_142bffcb0 {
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
extern void* DAT_143851f58;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDebugMultithreaded:HAVOK" (the key of the setting at DAT_143851f58)
void DestroyINISetting_bDebugMultithreaded_HAVOK()
{
	DAT_143851f58 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143851f58));
	Setting_dtor(&DAT_143851f58);
}
}   // namespace f4m_142bffcb0

// @f4 0x142bffce0
// `anonymous namespace'::`dynamic atexit destructor for 'bEnableContactCaching''
namespace f4m_142bffcf0 {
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
extern void* DAT_143851f88;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bEnableContactCaching:HAVOK" (the key of the setting at DAT_143851f88)
void DestroyINISetting_bEnableContactCaching_HAVOK()
{
	DAT_143851f88 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143851f88));
	Setting_dtor(&DAT_143851f88);
}
}   // namespace f4m_142bffcf0

// @f4 0x142bffd20
// `dynamic atexit destructor for 'bEnableThreadSafetyChecks''
namespace f4m_142bffd30 {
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
extern void* bEnableThreadSafetyChecks_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bEnableThreadSafetyChecks:HAVOK" (the key of the setting at bEnableThreadSafetyChecks_f)
void DestroyINISetting_bEnableThreadSafetyChecks_HAVOK()
{
	bEnableThreadSafetyChecks_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&bEnableThreadSafetyChecks_f));
	Setting_dtor(&bEnableThreadSafetyChecks_f);
}
}   // namespace f4m_142bffd30

// @f4 0x142bffd60
// `anonymous namespace'::`dynamic atexit destructor for 'bUseWorldLockS''
namespace f4m_142bffd70 {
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
extern void* DAT_143851f70;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseWorldLock:HAVOK" (the key of the setting at DAT_143851f70)
void DestroyINISetting_bUseWorldLock_HAVOK()
{
	DAT_143851f70 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143851f70));
	Setting_dtor(&DAT_143851f70);
}
}   // namespace f4m_142bffd70

// @f4 0x142bffe60
// `anonymous namespace'::`dynamic atexit destructor for 'spBodyQualityLibrary''
namespace f4m_142bffe70 {
class RefObject_142bffe70 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142bffe70* DAT_146542c68;

// Releases the reference held at 0x146542c68 and clears it.
void destroy_spBodyQualityLibrary()
{
    if (DAT_146542c68) {
        DAT_146542c68->RemoveReference();
    }
    DAT_146542c68 = 0;
}
}   // namespace f4m_142bffe70

// @f4 0x142bffec0
// BSClothJobs::`dynamic atexit destructor for 'uNumSimSettleSteps''
namespace f4m_142bffed0 {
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
extern void* BSClothJobs_uNumSimSettleSteps;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "uNumSimSettleSteps:Cloth" (the key of the setting at BSClothJobs_uNumSimSettleSteps)
void DestroyINISetting_uNumSimSettleSteps_Cloth()
{
	BSClothJobs_uNumSimSettleSteps = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothJobs_uNumSimSettleSteps));
	Setting_dtor(&BSClothJobs_uNumSimSettleSteps);
}
}   // namespace f4m_142bffed0
