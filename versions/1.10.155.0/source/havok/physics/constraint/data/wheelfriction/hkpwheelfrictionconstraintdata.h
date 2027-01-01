#pragma once
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
    };
    struct Atoms {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Atoms(hkFinishLoadedObjectFlag);
        Atoms();
        const hkpConstraintAtom * getAtoms() const;
        int getSizeOfAllAtoms() const;
        static const hkInternalClassMember Members[0];
        hkpSetLocalTransformsConstraintAtom m_transforms;  // 0x0
        hkpWheelFrictionConstraintAtom m_friction;  // 0x90
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpWheelFrictionConstraintData(hkFinishLoadedObjectFlag);
    hkpWheelFrictionConstraintData();
    void init(hkpWheelFrictionConstraintAtom::Axle *, float);
    virtual hkBool isValid() const;
    virtual int getType() const;
    static hkpWheelFrictionConstraintData::Runtime * getRuntime(hkpConstraintRuntime *);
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
    static const hkInternalClassMember Members[0];
    hkpWheelFrictionConstraintData::Atoms m_atoms;  // 0x20
};
