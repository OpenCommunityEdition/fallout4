#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/dynamics/entity/hkpentitylistener.h"
#include "havok/physics2012/dynamics/phantom/hkpphantomlistener.h"

class hkBool;
class hkContactPoint;
class hkStepInfo;
class hkpAllCdPointCollector;
class hkpCharacterProxyCinfo;
class hkpCharacterProxyListener;
class hkpCollidable;
class hkpEntity;
class hkpPhantom;
class hkpRigidBody;
class hkpShapePhantom;
class hkpTriggerVolume;
struct hkContainerHeapAllocator;
struct hkSimplexSolverInput;
struct hkSimplexSolverOutput;
struct hkSurfaceConstraintInfo;
struct hkpCharacterObjectInteractionEvent;
struct hkpCharacterObjectInteractionResult;
struct hkpCharacterProxyIntegrateCommand;
struct hkpLinearCastInput;
struct hkpRootCdPoint;
struct hkpSurfaceInfo;
struct hkpSurfaceInfoDeprecated;
template <class T> class hkArrayBase;
template <class T> class hkLocalArray;

class hkpCharacterProxy : public hkReferencedObject, public hkpEntityListener, public hkpPhantomListener {
protected:
    virtual void updateManifold(const hkpAllCdPointCollector &, const hkpAllCdPointCollector &, hkArray<hkpRootCdPoint, hkContainerHeapAllocator> &, hkArray<hkpRigidBody *, hkContainerHeapAllocator> &, hkArray<hkpPhantom *, hkContainerHeapAllocator> &, hkBool);
    virtual void extractSurfaceConstraintInfo(const hkpRootCdPoint &, hkSurfaceConstraintInfo &, float) const;
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterProxy);
    hkpCharacterProxy(const hkpCharacterProxyCinfo &);
    virtual ~hkpCharacterProxy();
    void getCinfo(hkpCharacterProxyCinfo &) const;
    void updateFromCinfo(const hkpCharacterProxyCinfo &);
    void integrate(const hkStepInfo &, const hkVector4f &);
    void integrateWithCollectors(const hkStepInfo &, const hkVector4f &, hkpAllCdPointCollector &, hkpAllCdPointCollector &);
    void checkSupport(const hkVector4f &, hkpSurfaceInfo &);
    void checkSupportWithCollector(const hkVector4f &, hkpSurfaceInfo &, hkpAllCdPointCollector &);
    void refreshManifold(hkpAllCdPointCollector &);
    const hkArray<hkpRootCdPoint, hkContainerHeapAllocator> &getManifold() const;
    const hkVector4f &getPosition() const;
    void setPosition(const hkVector4f &);
    const hkVector4f &getLinearVelocity() const;
    void setLinearVelocity(const hkVector4f &);
    const hkpShapePhantom *getShapePhantom() const;
    hkpShapePhantom *getShapePhantom();
    void checkSupportDeprecated(const hkVector4f &, hkpSurfaceInfoDeprecated &) const;
    void addCharacterProxyListener(hkpCharacterProxyListener *);
    void removeCharacterProxyListener(hkpCharacterProxyListener *);
    void integrateImplementation(const hkStepInfo &, const hkVector4f &, hkpCharacterProxyIntegrateCommand *, hkpAllCdPointCollector &, hkpAllCdPointCollector &);
protected:
    void applySurfaceInteractions(const hkStepInfo &, const hkVector4f &, hkpCharacterProxyIntegrateCommand *, hkArray<hkpRootCdPoint, hkContainerHeapAllocator> &);
    int findSurface(const hkpRootCdPoint &, hkArray<hkpRootCdPoint, hkContainerHeapAllocator> &) const;
    float surfaceDistance(const hkpRootCdPoint &, const hkpRootCdPoint &) const;
    void extractSurfaceVelocity(const hkpRootCdPoint &, hkVector4f &) const;
    void convertFractionToDistance(const hkpAllCdPointCollector &, const hkVector4f &) const;
    void convertFractionToDistance(const hkpRootCdPoint *, int, const hkVector4f &) const;
    void fireContactAdded(const hkpRootCdPoint &) const;
    void fireContactRemoved(const hkpRootCdPoint &) const;
    void fireConstraintsProcessed(const hkArray<hkpRootCdPoint, hkContainerHeapAllocator> &, hkSimplexSolverInput &) const;
    void fireObjectInteraction(const hkpCharacterObjectInteractionEvent &, hkpCharacterObjectInteractionResult &);
    void fireCharacterInteraction(hkpCharacterProxy *, const hkContactPoint &);
    void addEntityOrPhantom(const hkpCollidable *, hkArray<hkpRigidBody *, hkContainerHeapAllocator> &, hkArray<hkpPhantom *, hkContainerHeapAllocator> &);
    float moveToLinearCastHitPosition(const hkSimplexSolverOutput &, const hkpRootCdPoint &, const hkpLinearCastInput &, hkVector4f &);
public:
    virtual void entityRemovedCallback(hkpEntity *);
    virtual void phantomRemovedCallback(hkpPhantom *);
    void processTriggerVolumes(hkpTriggerVolume **, const int);
protected:
    void removeTriggerVolumes(hkpAllCdPointCollector &, hkLocalArray<hkpTriggerVolume *> &, hkLocalArray<hkpRootCdPoint> &);
    void updateTriggerVolumes(hkLocalArray<hkpTriggerVolume *> &, hkArrayBase<hkpTriggerVolume *> &);
    void triggerVolumeTouched(hkpTriggerVolume *, hkArrayBase<hkpTriggerVolume *> &);
    void updateNearTriggerVolumes(hkLocalArray<hkpTriggerVolume *> &, hkLocalArray<hkpRootCdPoint> &, hkArrayBase<hkpTriggerVolume *> &, float);
public:
    hkArray<hkpRootCdPoint, hkContainerHeapAllocator> m_manifold;
    hkArray<hkpRigidBody *, hkContainerHeapAllocator> m_bodies;
    hkArray<hkpPhantom *, hkContainerHeapAllocator> m_phantoms;
    hkArray<hkpTriggerVolume *, hkContainerHeapAllocator> m_overlappingTriggerVolumes;
    hkVector4f m_velocity;
    hkVector4f m_oldDisplacement;
    hkpShapePhantom *m_shapePhantom;
    float m_dynamicFriction;
    float m_staticFriction;
    hkVector4f m_up;
    float m_extraUpStaticFriction;
    float m_extraDownStaticFriction;
    float m_keepDistance;
    float m_keepContactTolerance;
    float m_contactAngleSensitivity;
    int m_userPlanes;
    float m_maxCharacterSpeedForSolver;
    float m_characterStrength;
    float m_characterMass;
    hkArray<hkpCharacterProxyListener *, hkContainerHeapAllocator> m_listeners;
    float m_maxSlopeCosine;
    float m_penetrationRecoverySpeed;
    int m_maxCastIterations;
    bool m_refreshManifoldInCheckSupport;
};
