#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"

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
        static void * operator new(unsigned __int64, void *);
        static void operator delete(void *, unsigned __int64);
        static void operator delete(void *, void *);
        TriggerHit(hknpBodyId, unsigned int, float);
        TriggerHit();
        hknpCharacterProxy::TriggerShape m_trigger;  // 0x0
        float m_fraction;  // 0xc
    };
    class QueryCollector : public hknpCollisionQueryCollector {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        QueryCollector(hknpAllHitsCollector *, const hknpMaterialLibrary *, bool);
        virtual void addHit(const hknpCollisionResult &);
        virtual bool hasHit() const;
        virtual int getNumHits() const;
        virtual const hknpCollisionResult * getHits() const;
        virtual void reset();
        hkInplaceArray<hknpCharacterProxyInternals::TriggerHit, 4, hkContainerHeapAllocator> m_triggerHits;  // 0x20
        hknpAllHitsCollector * m_collector;  // 0x70
        const hknpMaterialLibrary * m_materialLibrary;  // 0x78
        hkBool m_collectTriggerHits;  // 0x80
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    static void updateTriggersSeen(const hknpCharacterProxyInternals::QueryCollector *, float, hkLocalArray<hknpCharacterProxy::TriggerShape> &);
private:
    hknpCharacterProxyInternals(hknpCharacterProxyCinfo &);
};
