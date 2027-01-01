#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
struct hkInternalClassMember;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;

class hkpWheelFrictionConstraintData : public hkpConstraintData {
public:
    struct Runtime {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
    };
    struct Atoms {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Atoms);
        static const hkClass &staticClass();
        Atoms(hkFinishLoadedObjectFlag flag) : m_transforms(flag), m_friction(flag) {}
        Atoms();
        const hkpConstraintAtom *getAtoms() const { return &m_transforms; }
        int getSizeOfAllAtoms() const { return 192; }
        static const hkInternalClassMember Members[];
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpWheelFrictionConstraintAtom m_friction;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpWheelFrictionConstraintData);
    static const hkClass &staticClass();
    hkpWheelFrictionConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpWheelFrictionConstraintData();
    void init(hkpWheelFrictionConstraintAtom::Axle *, float);
    virtual hkBool isValid() const;
    virtual int getType() const;
    static Runtime *getRuntime(hkpConstraintRuntime *);
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setMaxFrictionForce(float);
    void setTorque(float);
    void setInvInertia(float);
    void setImpulseScaling(float, float);
    float getSpinVelocity();
    void setSpinVelocity(float);
    float getForwardFrictionImpulse();
    float getSideFrictionImpulse();
    float getForwardSlipImpulse();
    float getSideSlipImpulse();
    void resetSolverData();
    static const hkInternalClassMember Members[];
    Atoms m_atoms;
};
