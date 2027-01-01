#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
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

class hkpSpringAction : public hkpBinaryAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpSpringAction);
    static const hkClass &staticClass();
    hkpSpringAction(hkFinishLoadedObjectFlag);
    hkpSpringAction(hkpRigidBody *, hkpRigidBody *, unsigned __int64);
    virtual hkpAction *clone(const hkArray<hkpEntity *, hkContainerHeapAllocator> &, const hkArray<hkpPhantom *, hkContainerHeapAllocator> &) const;
    virtual void applyAction(const hkStepInfo &);
    void setPositionsInWorldSpace(const hkVector4f &, const hkVector4f &);
    void setPositionsInBodySpace(const hkVector4f &, const hkVector4f &);
    const hkVector4f &getPositionAinA();
    const hkVector4f &getPositionBinB();
    void setStrength(float str);
    float getStrength();
    void setDamping(float damp);
    float getDamping();
    void setRestLength(float restLength);
    float getRestLength();
    void setOnCompression(hkBool onCompression);
    hkBool getOnCompression();
    void setOnExtension(hkBool onExtension);
    hkBool getOnExtension();
    const hkVector4f &getLastForce();
    static const hkInternalClassMember Members[];
    hkVector4f m_lastForce;
    hkVector4f m_positionAinA;
    hkVector4f m_positionBinB;
    float m_restLength;
    float m_strength;
    float m_damping;
    hkBool m_onCompression;
    hkBool m_onExtension;
};
