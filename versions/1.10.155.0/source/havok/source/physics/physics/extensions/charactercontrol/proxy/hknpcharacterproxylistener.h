#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"

class hkContactPoint;
struct hkContainerHeapAllocator;
struct hkSimplexSolverInput;
struct hknpBodyId;
struct hknpCharacterObjectInteractionEvent;
struct hknpCharacterObjectInteractionResult;
template <class T, class U> class hkArray;

struct hknpCharacterObjectInteractionEvent {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkVector4f m_position;  // 0x0
    hkVector4f m_normal;  // 0x10
    float m_objectImpulse;  // 0x20
    float m_timestep;  // 0x24
    float m_projectedVelocity;  // 0x28
    float m_objectMassInv;  // 0x2c
    hknpBodyId m_bodyId;  // 0x30
};

struct hknpCharacterObjectInteractionResult {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkVector4f m_objectImpulse;  // 0x0
    hkVector4f m_impulsePosition;  // 0x10
};

class hknpCharacterProxyListener : public hkReferencedObject {
public:
    virtual void processConstraintsCallback(const hknpCharacterProxy * proxy, const hkArray<hknpCharacterProxy::Contact, hkContainerHeapAllocator> & manifold, hkSimplexSolverInput & input);
    virtual void contactAddedCallback(const hknpCharacterProxy * proxy, const hknpCharacterProxy::Contact & contact);
    virtual void contactRemovedCallback(const hknpCharacterProxy * proxy, const hknpCharacterProxy::Contact & contact);
    virtual void characterInteractionCallback(hknpCharacterProxy * proxy, hknpCharacterProxy * otherProxy, const hkContactPoint & contact);
    virtual void objectInteractionCallback(hknpCharacterProxy * proxy, const hknpCharacterObjectInteractionEvent & input, hknpCharacterObjectInteractionResult & output);
    virtual void shapeChangedCallback(const hknpCharacterProxy * proxy);
    virtual void characterCallback(hknpCharacterProxy * proxy);
    virtual void triggerVolumeInteractionCallback(const hknpCharacterProxy * proxy, hknpBodyId triggerBodyId, unsigned int triggerShapeKey, hknpTriggerEvent::Status status);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual ~hknpCharacterProxyListener();
};
