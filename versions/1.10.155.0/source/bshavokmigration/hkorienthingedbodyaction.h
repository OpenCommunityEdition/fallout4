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

class hkOrientHingedBodyAction : public hkpUnaryAction {
public:
    static const hkClass &staticClass();
    hkOrientHingedBodyAction(hkFinishLoadedObjectFlag);
    hkOrientHingedBodyAction(hkpRigidBody *entityA, const hkVector4f &arHingeAxisLS, const hkVector4f &arForwardLS, float afStrength, float afDamping, unsigned __int64 userData);
    const hkVector4f &GetLastForce();
    void SetTargetDir(const hkVector4f &);
    void SetEnabled(bool);
    virtual void applyAction(const hkStepInfo &stepInfo);
    virtual hkpAction *clone(const hkArray<hkpEntity *, hkContainerHeapAllocator> &newEntities, const hkArray<hkpPhantom *, hkContainerHeapAllocator> &newPhantoms) const;
    static const hkInternalClassMember Members[];
    hkVector4f HingeAxisLS;
    hkVector4f ForwardLS;
    hkVector4f TargetDirWS;
    float fStrength;
    float fDamping;
    float fAngleDiff;
    bool bEnabled;
};
