#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/action/hkpbinaryaction.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStepInfo;
class hkpAction;
class hkpEntity;
class hkpPhantom;
class hkpRigidBody;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hkpAngularDashpotAction : public hkpBinaryAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpAngularDashpotAction);
    static const hkClass &staticClass();
    hkpAngularDashpotAction(hkFinishLoadedObjectFlag);
    hkpAngularDashpotAction(hkpRigidBody *, hkpRigidBody *, unsigned __int64);
    virtual void applyAction(const hkStepInfo &);
    const hkQuaternionf &getRotation() const;
    void setRotation(const hkQuaternionf &q);
    float getStrength() const;
    void setStrength(float s);
    float getDamping() const;
    void setDamping(float s);
    virtual hkpAction *clone(const hkArray<hkpEntity *, hkContainerHeapAllocator> &, const hkArray<hkpPhantom *, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
    hkQuaternionf m_rotation;
    float m_strength;
    float m_damping;
};
