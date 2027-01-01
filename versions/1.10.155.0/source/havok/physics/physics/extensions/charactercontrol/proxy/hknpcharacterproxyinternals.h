#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"

class hkContactPoint;
class hkStepInfo;
class hkVector4f;
class hknpAllHitsCollector;
class hknpMaterialLibrary;
class hknpShape;
struct hkContainerHeapAllocator;
struct hkSimplexSolverInput;
struct hkSurfaceConstraintInfo;
struct hknpBodyId;
struct hknpCharacterObjectInteractionEvent;
struct hknpCharacterObjectInteractionResult;
struct hknpCharacterProxyCinfo;
struct hknpCollisionResult;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;
template <class T> class hkLocalArray;

class hknpCharacterProxyInternals : public hknpCharacterProxy {
public:
    struct TriggerHit {
        HK_DECLARE_PLACEMENT_ALLOCATOR();
        TriggerHit(hknpBodyId bodyId, unsigned int shapeKey, float fraction) : m_trigger(bodyId, shapeKey), m_fraction(fraction) {}
        TriggerHit() {}
        hknpCharacterProxy::TriggerShape m_trigger;
        float m_fraction;
    };
    class QueryCollector : public hknpCollisionQueryCollector {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(QueryCollector);
        QueryCollector(hknpAllHitsCollector *, const hknpMaterialLibrary *, bool);
        virtual void addHit(const hknpCollisionResult &);
        virtual bool hasHit() const;
        virtual int getNumHits() const;
        virtual const hknpCollisionResult *getHits() const;
        virtual void reset();
        hkInplaceArray<TriggerHit, 4, hkContainerHeapAllocator> m_triggerHits;
        hknpAllHitsCollector *m_collector;
        const hknpMaterialLibrary *m_materialLibrary;
        hkBool m_collectTriggerHits;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpCharacterProxyInternals);
    void updateManifold(const hknpAllHitsCollector &, const hknpAllHitsCollector &, const hkVector4f &);
    void validateManifold();
    void createConstraintsFromManifold(float, hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator> &) const;
    void createSurfaceConstraint(const hknpCharacterProxy::Contact &, float, hkSurfaceConstraintInfo &) const;
    static hkBool addMaxSlopePlane(float, const hkVector4f &, int, hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator> &);
    float compareContacts(const hknpCharacterProxy::Contact &, const hknpCharacterProxy::Contact &) const;
    int findContact(const hknpCharacterProxy::Contact &, const hkArrayBase<hknpCharacterProxy::Contact> &, float) const;
    void resolveContacts(const hkStepInfo &, const hkVector4f &, hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> *);
    void addPhantom();
    void removePhantom();
    void updatePhantom();
    void fireContactAdded(const hknpCharacterProxy::Contact &) const;
    void fireContactRemoved(const hknpCharacterProxy::Contact &) const;
    void fireConstraintsProcessed(const hkArray<hknpCharacterProxy::Contact, hkContainerHeapAllocator> &, hkSimplexSolverInput &) const;
    void fireCharacterInteraction(hknpCharacterProxy *, const hkContactPoint &);
    void fireObjectInteraction(const hknpCharacterObjectInteractionEvent &, hknpCharacterObjectInteractionResult &);
    void fireShapeChanged(const hknpShape *) const;
    void fireTriggerVolumeInteraction(hknpBodyId, unsigned int, hknpTriggerEvent::Status) const;
    void updateOverlappingTriggers(const hkLocalArray<hknpCharacterProxy::TriggerShape> &);
    static void updateTriggersSeen(const QueryCollector *, float, hkLocalArray<hknpCharacterProxy::TriggerShape> &);
private:
    hknpCharacterProxyInternals(hknpCharacterProxyCinfo &);
};
