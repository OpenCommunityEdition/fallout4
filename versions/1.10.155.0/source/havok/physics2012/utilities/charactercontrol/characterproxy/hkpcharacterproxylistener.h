#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkContactPoint;
class hkpCharacterProxy;
class hkpRigidBody;
struct hkContainerHeapAllocator;
struct hkSimplexSolverInput;
struct hkpRootCdPoint;
template <class T, class U> class hkArray;

struct hkpCharacterObjectInteractionEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCharacterObjectInteractionEvent);
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_objectImpulse;
    float m_timestep;
    float m_projectedVelocity;
    float m_objectMassInv;
    hkpRigidBody *m_body;
};

struct hkpCharacterObjectInteractionResult {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCharacterObjectInteractionResult);
    hkVector4f m_objectImpulse;
    hkVector4f m_impulsePosition;
};

class hkpCharacterProxyListener {
public:
    virtual ~hkpCharacterProxyListener();
    virtual void processConstraintsCallback(const hkpCharacterProxy *, const hkArray<hkpRootCdPoint, hkContainerHeapAllocator> &, hkSimplexSolverInput &);
    virtual void contactPointAddedCallback(const hkpCharacterProxy *, const hkpRootCdPoint &);
    virtual void contactPointRemovedCallback(const hkpCharacterProxy *, const hkpRootCdPoint &);
    virtual void characterInteractionCallback(hkpCharacterProxy *, hkpCharacterProxy *, const hkContactPoint &);
    virtual void objectInteractionCallback(hkpCharacterProxy *, const hkpCharacterObjectInteractionEvent &, hkpCharacterObjectInteractionResult &);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCharacterProxyListener);
};
