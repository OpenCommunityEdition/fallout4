#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/modifier/hknpmodifier.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventtype.h"
#include "havok/source/physics/physics/hknptypes.h"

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
template <int T> struct hknpMxContactJacobianBase;

struct hknpContactSolverEvent : public hknpBinaryBodyEvent {
    hknpContactSolverEvent(hknpEventType::Enum subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB);
    void initialize(const hknpModifier::ContactSolverCallbackInput & input);
    unsigned int getShapeKeyA() const;
    unsigned int getShapeKeyB() const;
    int getNumContactPoints() const;
    void calculateContactPointPositions(hknpWorld *, hkcdManifold4 *) const;
    void predictCurrentContactPointDistances(hknpWorld *, const hkcdManifold4 &, hkVector4f *) const;
    hkSimdFloat32 calculateToi(hknpWorld *, const hkSimdFloat32 &) const;
    hknpManifoldCollisionCache * getManifoldCollisionCache() const;
    const hknpMxContactJacobianBase<1> * getJacobianMx() const;
    const hknpStreamContactJacobian * getJacobianStream() const;
    const hknpContactJacobian * m_contactJacobian;  // 0x10
    unsigned char m_manifoldIndex;  // 0x18
    hkEnum<hknpContactSolverType::Enum, unsigned char> m_contactSolverType;  // 0x19
};

struct hknpContactImpulseEvent : public hknpContactSolverEvent {
    enum Status {
        STATUS_NONE,
        STATUS_STARTED,
        STATUS_FINISHED,
        STATUS_CONTINUED,
        STATUS_IMMEDIATE,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpContactImpulseEvent(hknpBodyId, hknpBodyId);
    void setContinuedEventsEnabled(bool) const;
    void setFinishedEventsEnabled(bool) const;
    void printCommand(hknpWorld *, hkOstream &) const;
    hkEnum<hknpContactImpulseEvent::Status, unsigned char> m_status;  // 0x20
    float m_frictionFactor;  // 0x24
    float m_contactImpulses[4];  // 0x30
};

struct hknpContactImpulseClippedEvent : public hknpContactSolverEvent {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpContactImpulseClippedEvent(hknpBodyId, hknpBodyId);
    void printCommand(hknpWorld *, hkOstream &) const;
    float m_sumContactImpulseUnclipped;  // 0x20
};

struct hknpConstraintForceEvent : public hknpEvent {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpConstraintForceEvent(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
    void printCommand(hknpWorld *, hkOstream &) const;
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId;  // 0x8
};

struct hknpConstraintForceExceededEvent : public hknpEvent {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpConstraintForceExceededEvent(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
    void printCommand(hknpWorld *, hkOstream &) const;
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId;  // 0x8
};

struct hknpLinearIntegrationClippedEvent : public hknpUnaryBodyEvent {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpLinearIntegrationClippedEvent(hknpBodyId id, const hkVector4f & stolenVelocity);
    void printCommand(hknpWorld *, hkOstream &) const;
    hkVector4f m_stolenVelocity;  // 0x10
};
