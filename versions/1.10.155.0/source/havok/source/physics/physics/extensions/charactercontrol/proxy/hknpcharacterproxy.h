#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasedefs.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

class hkStepInfo;
class hknpAllHitsCollector;
class hknpCharacterProxy;
class hknpCharacterProxyInternals;
class hknpCharacterProxyListener;
class hknpShape;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpCharacterProxyCinfo;
struct hknpCharacterSurfaceInfo;
struct hknpClosestPointsQueryResult;
struct hknpShapeCastQueryResult;

struct hknpCharacterProxyProperty {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCharacterProxy * m_proxyController;  // 0x0
};

class hknpCharacterProxy : public hkReferencedObject {
public:
    struct Contact {
        void set(const hknpShapeCastQueryResult &, const hkVector4f &);
        void set(const hknpClosestPointsQueryResult &);
        hkVector4f m_position;  // 0x0
        hkVector4f m_normal;  // 0x10
        float m_distance;  // 0x20
        float m_fraction;  // 0x24
        hknpBodyId m_bodyB;  // 0x28
        unsigned int m_shapeKeyB;  // 0x2c
        unsigned int m_shapeKeyA;  // 0x30
        unsigned int m_collisionFilterInfoB;  // 0x34
        hkDebugOnlyMember<hkBool> m_debugWasBodyBRemoved;  // 0x38
    };
    struct ObjectInteraction {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hknpBodyId m_bodyId;  // 0x0
        hkVector4f m_impulse;  // 0x10
        hkVector4f m_impulsePosition;  // 0x20
    };
    struct TriggerShape {
        TriggerShape(hknpBodyId, unsigned int);
        TriggerShape();
        bool operator==(const hknpCharacterProxy::TriggerShape &);
        hknpBodyId m_bodyId;  // 0x0
        unsigned int m_shapeKey;  // 0x4
        hkBool m_isOverlapping;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCharacterProxy(const hknpCharacterProxyCinfo &);
    virtual ~hknpCharacterProxy();
    void addListener(hknpCharacterProxyListener *);
    void removeListener(hknpCharacterProxyListener *);
    void checkSupport(const hkVector4f &, hknpCharacterSurfaceInfo &);
    void checkSupportWithCollector(const hkVector4f &, hknpCharacterSurfaceInfo &, hknpAllHitsCollector &);
    void integrate(const hkStepInfo &, const hkVector4f &);
    void integrateWithCollectors(const hkStepInfo &, const hkVector4f &, hknpAllHitsCollector &, hknpAllHitsCollector &, hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> *);
    void refreshManifold(hknpAllHitsCollector &);
    void applyDeferredUpdates(const hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> &);
    const hkArray<hknpCharacterProxy::Contact, hkContainerHeapAllocator> & getManifold() const;
    const hkVector4f & getPosition() const;
    void setPosition(const hkVector4f &);
    const hkVector4f & getLinearVelocity() const;
    void setLinearVelocity(const hkVector4f &);
    const hkTransformf & getTransform() const;
    void getAabb(hkAabb &) const;
    void setShape(const hknpShape *);
    const hknpWorld * getWorld() const;
    const hknpShape * getShape() const;
    hknpBodyId getPhantom() const;
    float getMaxSlope() const;
    void setMaxSlope(float);
    unsigned __int64 getUserData() const;
    void setUserData(unsigned __int64) const;
    void onPostSolveSignal(hknpWorld *);
protected:
    void addCharacterProperty();
    static hknpCharacterProxyInternals * getInternals(hknpCharacterProxy *);
    hkArray<hknpCharacterProxy::Contact, hkContainerHeapAllocator> m_manifold;  // 0x10
    const hknpShape * m_shape;  // 0x20
    unsigned __int64 m_userData;  // 0x28
    hknpBodyId m_bodyId;  // 0x30
    unsigned int m_collisionFilterInfo;  // 0x34
    hknpWorld * m_world;  // 0x38
    hkTransformf m_transform;  // 0x40
    hkAabb m_aabb;  // 0x80
    hkVector4f m_velocity;  // 0xa0
    hkVector4f m_lastDisplacement;  // 0xb0
    float m_dynamicFriction;  // 0xc0
    float m_staticFriction;  // 0xc4
    hkVector4f m_up;  // 0xd0
    float m_keepDistance;  // 0xe0
    float m_keepContactTolerance;  // 0xe4
    float m_contactAngleSensitivity;  // 0xe8
    int m_userPlanes;  // 0xec
    float m_maxCharacterSpeedForSolver;  // 0xf0
    float m_characterStrength;  // 0xf4
    float m_characterMass;  // 0xf8
    hkArray<hknpCharacterProxyListener *, hkContainerHeapAllocator> m_listeners;  // 0x100
    hkArray<hknpCharacterProxy::TriggerShape, hkContainerHeapAllocator> m_overlappingTriggers;  // 0x110
    float m_maxSlopeCosine;  // 0x120
    float m_penetrationRecoverySpeed;  // 0x124
    int m_maxCastIterations;  // 0x128
    hkBool m_refreshManifoldInCheckSupport;  // 0x12c
};
