#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"

class hkContactPoint;
struct hkContainerHeapAllocator;
struct hkSimplexSolverInput;
struct hknpBodyId;
struct hknpCharacterObjectInteractionEvent;
struct hknpCharacterObjectInteractionResult;
template <class T, class U> class hkArray;

struct hknpCharacterObjectInteractionEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCharacterObjectInteractionEvent);
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_objectImpulse;
    float m_timestep;
    float m_projectedVelocity;
    float m_objectMassInv;
    hknpBodyId m_bodyId;
};

struct hknpCharacterObjectInteractionResult {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCharacterObjectInteractionResult);
    hkVector4f m_objectImpulse;
    hkVector4f m_impulsePosition;
};

class hknpCharacterProxyListener : public hkReferencedObject {
public:
    virtual void processConstraintsCallback(const hknpCharacterProxy *proxy, const hkArray<hknpCharacterProxy::Contact, hkContainerHeapAllocator> &manifold, hkSimplexSolverInput &input) {
    }
    virtual void contactAddedCallback(const hknpCharacterProxy *proxy, const hknpCharacterProxy::Contact &contact) {}
    virtual void contactRemovedCallback(const hknpCharacterProxy *proxy, const hknpCharacterProxy::Contact &contact) {}
    virtual void characterInteractionCallback(hknpCharacterProxy *proxy, hknpCharacterProxy *otherProxy, const hkContactPoint &contact) {
    }
    virtual void objectInteractionCallback(hknpCharacterProxy *proxy, const hknpCharacterObjectInteractionEvent &input, hknpCharacterObjectInteractionResult &output) {
    }
    virtual void shapeChangedCallback(const hknpCharacterProxy *proxy) {}
    virtual void characterCallback(hknpCharacterProxy *proxy) {}
    virtual void triggerVolumeInteractionCallback(const hknpCharacterProxy *proxy, hknpBodyId triggerBodyId, unsigned int triggerShapeKey, hknpTriggerEvent::Status status) {
    }
    HK_DECLARE_CLASS_ALLOCATOR(hknpCharacterProxyListener);
    virtual ~hknpCharacterProxyListener() {}
};
