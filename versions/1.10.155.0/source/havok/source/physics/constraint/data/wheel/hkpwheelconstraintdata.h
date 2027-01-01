#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
struct hkInternalClassMember;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;

class hkpWheelConstraintData : public hkpConstraintData {
public:
    struct Runtime {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkpSolverResults m_solverResults[6];  // 0x0
    };
    struct Atoms {
        enum Axis {
            AXIS_SUSPENSION,
            AXIS_PERP_SUSPENSION,
            AXIS_AXLE = 0,
            AXIS_STEERING,
        };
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
        hkpSetLocalTransformsConstraintAtom m_suspensionBase;  // 0x0
        hkpLinLimitConstraintAtom m_lin0Limit;  // 0x90
        hkpLinSoftConstraintAtom m_lin0Soft;  // 0xa0
        hkpLinConstraintAtom m_lin1;  // 0xb0
        hkpLinConstraintAtom m_lin2;  // 0xc0
        hkpSetLocalRotationsConstraintAtom m_steeringBase;  // 0xd0
        hkp2dAngConstraintAtom m_2dAng;  // 0x140
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpWheelConstraintData(hkFinishLoadedObjectFlag);
    hkpWheelConstraintData();
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setSteeringAngle(float);
    void setSuspensionMaxLimit(float maxLimit);
    void setSuspensionMinLimit(float minLimit);
    void setSuspensionStrength(float tau);
    void setSuspensionDamping(float damping);
    static hkpWheelConstraintData::Runtime * getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[0];
    hkpWheelConstraintData::Atoms m_atoms;  // 0x20
    hkVector4f m_initialAxleInB;  // 0x170
    hkVector4f m_initialSteeringAxisInB;  // 0x180
};
