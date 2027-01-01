#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasedefs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"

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
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCharacterProxyProperty);
    hknpCharacterProxy *m_proxyController;
};

class hknpCharacterProxy : public hkReferencedObject {
public:
    struct Contact {
        void set(const hknpShapeCastQueryResult &, const hkVector4f &);
        void set(const hknpClosestPointsQueryResult &);
        hkVector4f m_position;
        hkVector4f m_normal;
        float m_distance;
        float m_fraction;
        hknpBodyId m_bodyB;
        unsigned int m_shapeKeyB;
        unsigned int m_shapeKeyA;
        unsigned int m_collisionFilterInfoB;
        hkDebugOnlyMember<hkBool> m_debugWasBodyBRemoved;
    };
    struct ObjectInteraction {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ObjectInteraction);
        hknpBodyId m_bodyId;
        hkVector4f m_impulse;
        hkVector4f m_impulsePosition;
    };
    struct TriggerShape {
        TriggerShape(hknpBodyId, unsigned int);
        TriggerShape();
        bool operator==(const TriggerShape &);
        hknpBodyId m_bodyId;
        unsigned int m_shapeKey;
        hkBool m_isOverlapping;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpCharacterProxy);
    hknpCharacterProxy(const hknpCharacterProxyCinfo &);
    virtual ~hknpCharacterProxy();
    void addListener(hknpCharacterProxyListener *);
    void removeListener(hknpCharacterProxyListener *);
    void checkSupport(const hkVector4f &, hknpCharacterSurfaceInfo &);
    void checkSupportWithCollector(const hkVector4f &, hknpCharacterSurfaceInfo &, hknpAllHitsCollector &);
    void integrate(const hkStepInfo &, const hkVector4f &);
    void integrateWithCollectors(const hkStepInfo &, const hkVector4f &, hknpAllHitsCollector &, hknpAllHitsCollector &, hkArray<ObjectInteraction, hkContainerHeapAllocator> *);
    void refreshManifold(hknpAllHitsCollector &);
    void applyDeferredUpdates(const hkArray<ObjectInteraction, hkContainerHeapAllocator> &);
    const hkArray<hknpCharacterProxy::Contact, hkContainerHeapAllocator> &getManifold() const { return m_manifold; }
    const hkVector4f &getPosition() const;
    void setPosition(const hkVector4f &);
    const hkVector4f &getLinearVelocity() const { return m_velocity; }
    void setLinearVelocity(const hkVector4f &);
    const hkTransformf &getTransform() const { return m_transform; }
    void getAabb(hkAabb &) const;
    void setShape(const hknpShape *);
    const hknpWorld *getWorld() const;
    const hknpShape *getShape() const { return m_shape; }
    hknpBodyId getPhantom() const;
    float getMaxSlope() const;
    void setMaxSlope(float);
    unsigned __int64 getUserData() const;
    void setUserData(unsigned __int64) const;
    void onPostSolveSignal(hknpWorld *);
protected:
    void addCharacterProperty();
    static hknpCharacterProxyInternals *getInternals(hknpCharacterProxy *);
    hkArray<Contact, hkContainerHeapAllocator> m_manifold;
    const hknpShape *m_shape;
    unsigned __int64 m_userData;
    hknpBodyId m_bodyId;
    unsigned int m_collisionFilterInfo;
    hknpWorld *m_world;
    hkTransformf m_transform;
    hkAabb m_aabb;
    hkVector4f m_velocity;
    hkVector4f m_lastDisplacement;
    float m_dynamicFriction;
    float m_staticFriction;
    hkVector4f m_up;
    float m_keepDistance;
    float m_keepContactTolerance;
    float m_contactAngleSensitivity;
    int m_userPlanes;
    float m_maxCharacterSpeedForSolver;
    float m_characterStrength;
    float m_characterMass;
    hkArray<hknpCharacterProxyListener *, hkContainerHeapAllocator> m_listeners;
    hkArray<TriggerShape, hkContainerHeapAllocator> m_overlappingTriggers;
    float m_maxSlopeCosine;
    float m_penetrationRecoverySpeed;
    int m_maxCastIterations;
    hkBool m_refreshManifoldInCheckSupport;
};
