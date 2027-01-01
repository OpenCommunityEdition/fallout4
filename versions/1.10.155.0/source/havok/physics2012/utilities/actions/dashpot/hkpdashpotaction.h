#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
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

class hkpDashpotAction : public hkpBinaryAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpDashpotAction);
    static const hkClass &staticClass();
    hkpDashpotAction(hkFinishLoadedObjectFlag);
    hkpDashpotAction(hkpRigidBody *, hkpRigidBody *, unsigned __int64);
    virtual void applyAction(const hkStepInfo &);
    void setInWorldSpace(const hkVector4f &, const hkVector4f &);
    void setInBodySpace(const hkVector4f &, const hkVector4f &);
    const hkVector4f &getPointA() const;
    const hkVector4f &getPointB() const;
    void setPointA(const hkVector4f &);
    void setPointB(const hkVector4f &);
    void getPoints(hkVector4f &pa, hkVector4f &pb);
    void setPoints(const hkVector4f &pa, const hkVector4f &pb);
    float getStrength() const;
    void setStrength(float s);
    float getDamping() const;
    void setDamping(float d);
    const hkVector4f &getImpulse();
    virtual hkpAction *clone(const hkArray<hkpEntity *, hkContainerHeapAllocator> &, const hkArray<hkpPhantom *, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
protected:
    hkVector4f m_point[2];
    float m_strength;
    float m_damping;
    hkVector4f m_impulse;
};
