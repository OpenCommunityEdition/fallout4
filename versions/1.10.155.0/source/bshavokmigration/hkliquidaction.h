#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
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

class hkLiquidAction : public hkpUnaryAction {
public:
    static const hkClass &staticClass();
    hkLiquidAction(hkFinishLoadedObjectFlag);
    hkLiquidAction(hkpRigidBody *entityA, unsigned __int64 userData);
    const hkVector4f &GetLastForce();
    void SetForce(const hkVector4f &apObject) { Force = apObject; }
    virtual void applyAction(const hkStepInfo &stepInfo);
    virtual hkpAction *clone(const hkArray<hkpEntity *, hkContainerHeapAllocator> &newEntities, const hkArray<hkpPhantom *, hkContainerHeapAllocator> &newPhantoms) const;
    static const hkInternalClassMember Members[];
    hkVector4f Force;
};
