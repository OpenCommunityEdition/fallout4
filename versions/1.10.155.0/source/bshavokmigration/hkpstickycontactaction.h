#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics2012/dynamics/action/hkpunaryaction.h"
#include "havok/physics2012/dynamics/collide/contactlistener/hkpcontactlistener.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintinstance.h"
#include "havok/physics2012/dynamics/entity/hkpentityactivationlistener.h"
#include "havok/physics2012/dynamics/entity/hkprigidbody.h"

class hkStepInfo;
class hkpAction;
class hkpContactPointEvent;
class hkpEntity;
class hkpPhantom;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkpStickContactParam : public hkReferencedObject {
public:
    hkpStickContactParam();
    bool operator==(const hkpStickContactParam &arRHS) const;
    bool operator!=(const hkpStickContactParam &arRHS) const;
    float fStickTime;
    float fPostBreakGravityFactor;
    float fStretchLen;
    float fStretchSpdMin;
    float fStretchSpdMax;
    bool bStayInPlace;
    bool bStretch;
    bool bUseAnchorBody;
};

class hkpStickyContactAction : public hkpContactListener, public hkpEntityActivationListener, public hkpUnaryAction {
    hkpStickyContactAction(const hkpStickyContactAction &);
public:
    hkpStickyContactAction(hkpRigidBody &arRigidBody, const hkpStickContactParam &arInitializationParams);
    virtual ~hkpStickyContactAction();
    virtual void contactPointCallback(const hkpContactPointEvent &arEvent);
    virtual void entityDeactivatedCallback(hkpEntity *);
    virtual void entityActivatedCallback(hkpEntity *);
    virtual void applyAction(const hkStepInfo &arStepInfo);
    virtual hkpAction *clone(const hkArray<hkpEntity *, hkContainerHeapAllocator> &, const hkArray<hkpPhantom *, hkContainerHeapAllocator> &) const;
    void GetConstructionParam(hkpStickContactParam &arParam) const;
private:
    hkpStickyContactAction &operator=(const hkpStickyContactAction &);
    hkRefPtr<hkpRigidBody> spFreeBody;
    hkRefPtr<hkpRigidBody> spAnchorBody;
    hkRefPtr<hkpConstraintInstance> spConstraint;
    float fStretchLen;
    float fStickTime;
    float fPostBreakGravityFactor;
    float fPrevGravityFactor;
    float fStretchSpdMin;
    float fStretchSpdDelta;
    bool bPrevEnabledDeactivation;
    bool bStayInPlace;
    bool bStretch;
    bool bUseAnchorBody;
};
