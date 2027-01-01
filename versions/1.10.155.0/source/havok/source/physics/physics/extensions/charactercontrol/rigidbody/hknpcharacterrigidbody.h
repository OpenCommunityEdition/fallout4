#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasedefs.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"

class hkBool;
class hkSimdFloat32;
class hkStepInfo;
class hkTransformf;
class hknpBody;
class hknpCharacterRigidBodyListener;
class hknpShape;
class hknpSolverData;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpCharacterRigidBodyCinfo;
struct hknpEvent;
struct hknpEventHandlerInput;
struct hknpStepInput;

class hknpCharacterRigidBody : public hkReferencedObject {
public:
    enum ContactType {
        STANDARD,
        BLOCKING,
    };
    struct ContactPointInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ContactPointInfo();
        hkContactPoint m_contactPoint;  // 0x0
        hknpBodyId m_otherBodyId;  // 0x20
        float m_stickyFactor;  // 0x24
        unsigned int m_characterShapeKey;  // 0x28
        unsigned int m_otherBodyShapeKey;  // 0x2c
        hkEnum<hknpCharacterRigidBody::ContactType, unsigned char> m_contactType;  // 0x30
        hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;  // 0x31
    };
    virtual void onCollisionDetected(const hknpEventHandlerInput &, const hknpEvent &);
    virtual void checkSupport(const hkStepInfo &, hknpCharacterSurfaceInfo &) const;
    virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo &, hkArray<int, hkContainerHeapAllocator> &) const;
    virtual void getGround(const hkArray<int, hkContainerHeapAllocator> &, hknpCharacterSurfaceInfo &) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCharacterRigidBody(const hknpCharacterRigidBodyCinfo &);
    virtual ~hknpCharacterRigidBody();
    void setListener(hknpCharacterRigidBodyListener *);
    hknpBodyId getBodyId() const;
    const hknpBody & getSimulatedBody() const;
protected:
    hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo &, hkArray<int, hkContainerHeapAllocator> &, const hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator> &) const;
    void getGround(const hkArray<int, hkContainerHeapAllocator> &, hknpCharacterSurfaceInfo &, const hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator> &) const;
public:
    void setLinearAccelerationToMassModifier(const hkVector4f &);
    hkBool isActive() const;
    void setLinearVelocity(const hkVector4f &, const hkSimdFloat32 &, hkBool);
    const hkVector4f & getLinearVelocity() const;
    void setAngularVelocity(const hkVector4f &);
    void getAngularVelocity(hkVector4f &) const;
    const hkVector4f & getPosition() const;
    const hkTransformf & getTransform() const;
    void setPosition(const hkVector4f &);
    void setTransform(const hkTransformf &);
    void onPreCollideSignal(hknpWorld *, const hknpStepInput &);
    void onPostCollideSignal(hknpWorld *, hknpSolverData *);
    void onPostSolveSignal(hknpWorld *);
protected:
    void onCollisionDetectedForwarder(const hknpEventHandlerInput &, const hknpEvent &);
public:
    hknpBodyId m_bodyId;  // 0x10
    const hknpShape * m_shape;  // 0x18
    hknpWorld * m_world;  // 0x20
protected:
    hkRefPtr<hknpCharacterRigidBodyListener> m_listener;  // 0x28
public:
    hkVector4f m_up;  // 0x30
    float m_maxSlopeCosine;  // 0x40
    float m_maxSpeedForSimplexSolver;  // 0x44
    float m_supportDistance;  // 0x48
    float m_hardSupportDistance;  // 0x4c
    hkVector4f m_acceleration;  // 0x50
    float m_maxForce;  // 0x60
    hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator> m_manifold;  // 0x68
};
