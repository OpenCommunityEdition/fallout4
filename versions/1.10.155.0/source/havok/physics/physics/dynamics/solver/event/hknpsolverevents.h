#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"
#include "havok/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/physics/physics/dynamics/world/events/hknpeventtype.h"
#include "havok/physics/physics/hknptypes.h"

class hkOstream;
class hkSimdFloat32;
class hkVector4f;
class hknpWorld;
struct hkcdManifold4;
struct hknpBodyId;
struct hknpConstraintIdDiscriminant;
struct hknpContactJacobian;
struct hknpManifoldCollisionCache;
struct hknpStreamContactJacobian;
template <int SIZE> struct hknpMxContactJacobianBase;

struct hknpContactSolverEvent : public hknpBinaryBodyEvent {
    hknpContactSolverEvent(hknpEventType::Enum subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB)
        : hknpBinaryBodyEvent(subType, sizeInBytes, idA, idB), m_contactJacobian(0), m_manifoldIndex(0), m_contactSolverType(hknpContactSolverType::NUM_TYPES) {}
    void initialize(const hknpModifier::ContactSolverCallbackInput &input);
    unsigned int getShapeKeyA() const;
    unsigned int getShapeKeyB() const;
    int getNumContactPoints() const;
    void calculateContactPointPositions(hknpWorld *, hkcdManifold4 *) const;
    void predictCurrentContactPointDistances(hknpWorld *, const hkcdManifold4 &, hkVector4f *) const;
    hkSimdFloat32 calculateToi(hknpWorld *, const hkSimdFloat32 &) const;
    hknpManifoldCollisionCache *getManifoldCollisionCache() const;
    const hknpMxContactJacobianBase<1> *getJacobianMx() const;
    const hknpStreamContactJacobian *getJacobianStream() const;
    const hknpContactJacobian *m_contactJacobian;
    unsigned char m_manifoldIndex;
    hkEnum<hknpContactSolverType::Enum, unsigned char> m_contactSolverType;
};

struct hknpContactImpulseEvent : public hknpContactSolverEvent {
    enum Status {
        STATUS_NONE,
        STATUS_STARTED,
        STATUS_FINISHED,
        STATUS_CONTINUED,
        STATUS_IMMEDIATE,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpContactImpulseEvent);
    hknpContactImpulseEvent(hknpBodyId idA, hknpBodyId idB)
        : hknpContactSolverEvent(hknpEventType::CONTACT_IMPULSE, sizeof(hknpContactImpulseEvent), idA, idB) {}
    void setContinuedEventsEnabled(bool) const;
    void setFinishedEventsEnabled(bool) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hkEnum<Status, unsigned char> m_status;
    float m_frictionFactor;
    __declspec(align(16)) float m_contactImpulses[4];
};

struct hknpContactImpulseClippedEvent : public hknpContactSolverEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpContactImpulseClippedEvent);
    hknpContactImpulseClippedEvent(hknpBodyId idA, hknpBodyId idB)
        : hknpContactSolverEvent(hknpEventType::CONTACT_IMPULSE_CLIPPED, sizeof(hknpContactImpulseClippedEvent), idA, idB) {}
    void printCommand(hknpWorld *, hkOstream &) const;
    float m_sumContactImpulseUnclipped;
};

struct hknpConstraintForceEvent : public hknpEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpConstraintForceEvent);
    hknpConstraintForceEvent(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId)
        : hknpEvent(hknpEventType::CONSTRAINT_FORCE, sizeof(hknpConstraintForceEvent)), m_constraintId(constraintId) {}
    void printCommand(hknpWorld *, hkOstream &) const;
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId;
};

struct hknpConstraintForceExceededEvent : public hknpEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpConstraintForceExceededEvent);
    hknpConstraintForceExceededEvent(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId)
        : hknpEvent(hknpEventType::CONSTRAINT_FORCE_EXCEEDED, sizeof(hknpConstraintForceExceededEvent)), m_constraintId(constraintId) {}
    void printCommand(hknpWorld *, hkOstream &) const;
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId;
};

struct hknpLinearIntegrationClippedEvent : public hknpUnaryBodyEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpLinearIntegrationClippedEvent);
    hknpLinearIntegrationClippedEvent(hknpBodyId id, const hkVector4f &stolenVelocity)
        : hknpUnaryBodyEvent(hknpEventType::LINEAR_INTEGRATION_CLIPPED, sizeof(hknpLinearIntegrationClippedEvent), id), m_stolenVelocity(stolenVelocity) {}
    void printCommand(hknpWorld *, hkOstream &) const;
    hkVector4f m_stolenVelocity;
};

#include "havok/physics/physics/dynamics/solver/event/hknpsolverevents.inl"
