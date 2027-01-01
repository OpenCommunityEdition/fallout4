#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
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
template <class T, class U> class hkArray;

class hkpMotorAction : public hkpUnaryAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpMotorAction);
    static const hkClass &staticClass();
    hkpMotorAction(hkFinishLoadedObjectFlag);
    hkpMotorAction(hkpRigidBody *, const hkVector4f &, float, float);
    hkpMotorAction();
    virtual void applyAction(const hkStepInfo &);
    float getSpinRate() const;
    void setSpinRate(float);
    float getGain() const;
    void setGain(float);
    const hkVector4f &getAxis() const;
    void setAxis(const hkVector4f &);
    hkBool isActive() const;
    void setActivation(hkBool);
    virtual hkpAction *clone(const hkArray<hkpEntity *, hkContainerHeapAllocator> &, const hkArray<hkpPhantom *, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
protected:
    hkVector4f m_axis;
    float m_spinRate;
    float m_gain;
    hkBool m_active;
};
