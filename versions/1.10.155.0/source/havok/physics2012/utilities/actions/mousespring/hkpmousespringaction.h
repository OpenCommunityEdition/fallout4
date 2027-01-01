#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/action/hkpunaryaction.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStepInfo;
class hkpAction;
class hkpEntity;
class hkpPhantom;
class hkpRigidBody;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkpMouseSpringAction : public hkpUnaryAction {
public:
    typedef void (*mouseSpringAppliedCallback)(hkpMouseSpringAction *, const hkStepInfo &, const hkVector4f &);
    HK_DECLARE_CLASS_ALLOCATOR(hkpMouseSpringAction);
    static const hkClass &staticClass();
    hkpMouseSpringAction(hkFinishLoadedObjectFlag);
    hkpMouseSpringAction(const hkVector4f &, const hkVector4f &, const float, const float, const float, hkpRigidBody *, const hkArray<void (*)(hkpMouseSpringAction *, const hkStepInfo &, const hkVector4f &), hkContainerHeapAllocator> *);
    hkpMouseSpringAction(hkpRigidBody *);
    virtual void entityRemovedCallback(hkpEntity *);
    void setMousePosition(const hkVector4f &);
    void setMaxRelativeForce(float);
    virtual void applyAction(const hkStepInfo &);
    virtual hkpAction *clone(const hkArray<hkpEntity *, hkContainerHeapAllocator> &, const hkArray<hkpPhantom *, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
    static char s_name[0];
    hkVector4f m_positionInRbLocal;
    hkVector4f m_mousePositionInWorld;
    float m_springDamping;
    float m_springElasticity;
    float m_maxRelativeForce;
    float m_objectDamping;
    unsigned int m_shapeKey;
    hkArray<void (*)(hkpMouseSpringAction *, const hkStepInfo &, const hkVector4f &), hkContainerHeapAllocator> m_applyCallbacks;
};
