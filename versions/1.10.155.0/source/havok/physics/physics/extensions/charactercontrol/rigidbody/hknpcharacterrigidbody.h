#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasedefs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"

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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ContactPointInfo);
        ContactPointInfo() : m_characterShapeKey(0xFFFFFFFF), m_otherBodyShapeKey(0xFFFFFFFF) {}
        hkContactPoint m_contactPoint;
        hknpBodyId m_otherBodyId;
        float m_stickyFactor;
        unsigned int m_characterShapeKey;
        unsigned int m_otherBodyShapeKey;
        hkEnum<ContactType, unsigned char> m_contactType;
        hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
    };
    virtual void onCollisionDetected(const hknpEventHandlerInput &, const hknpEvent &);
    virtual void checkSupport(const hkStepInfo &, hknpCharacterSurfaceInfo &) const;
    virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo &, hkArray<int, hkContainerHeapAllocator> &) const;
    virtual void getGround(const hkArray<int, hkContainerHeapAllocator> &, hknpCharacterSurfaceInfo &) const;
    HK_DECLARE_CLASS_ALLOCATOR(hknpCharacterRigidBody);
    hknpCharacterRigidBody(const hknpCharacterRigidBodyCinfo &);
    virtual ~hknpCharacterRigidBody();
    void setListener(hknpCharacterRigidBodyListener *);
    hknpBodyId getBodyId() const;
    const hknpBody &getSimulatedBody() const;
protected:
    hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo &, hkArray<int, hkContainerHeapAllocator> &, const hkArray<ContactPointInfo, hkContainerHeapAllocator> &) const;
    void getGround(const hkArray<int, hkContainerHeapAllocator> &, hknpCharacterSurfaceInfo &, const hkArray<ContactPointInfo, hkContainerHeapAllocator> &) const;
public:
    void setLinearAccelerationToMassModifier(const hkVector4f &);
    hkBool isActive() const;
    void setLinearVelocity(const hkVector4f &, const hkSimdFloat32 &, hkBool);
    const hkVector4f &getLinearVelocity() const;
    void setAngularVelocity(const hkVector4f &);
    void getAngularVelocity(hkVector4f &) const;
    const hkVector4f &getPosition() const;
    const hkTransformf &getTransform() const;
    void setPosition(const hkVector4f &);
    void setTransform(const hkTransformf &);
    void onPreCollideSignal(hknpWorld *, const hknpStepInput &);
    void onPostCollideSignal(hknpWorld *, hknpSolverData *);
    void onPostSolveSignal(hknpWorld *);
protected:
    void onCollisionDetectedForwarder(const hknpEventHandlerInput &, const hknpEvent &);
public:
    hknpBodyId m_bodyId;
    const hknpShape *m_shape;
    hknpWorld *m_world;
protected:
    hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
public:
    hkVector4f m_up;
    float m_maxSlopeCosine;
    float m_maxSpeedForSimplexSolver;
    float m_supportDistance;
    float m_hardSupportDistance;
    hkVector4f m_acceleration;
    float m_maxForce;
    hkArray<ContactPointInfo, hkContainerHeapAllocator> m_manifold;
};

#include "havok/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.inl"
