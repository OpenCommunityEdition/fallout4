#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics/constraintsolver/solve/hkpsolverresults.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
struct hkInternalClassMember;
struct hkResult;
struct hkpConstraintRuntime;

class hkpHingeConstraintData : public hkpConstraintData {
public:
    struct Runtime {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        hkpSolverResults m_solverResults[5];
    };
    struct Atoms {
        enum Axis {
            AXIS_AXLE,
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Atoms);
        static const hkClass &staticClass();
        Atoms(hkFinishLoadedObjectFlag flag) : m_transforms(flag), m_setupStabilization(flag), m_2dAng(flag), m_ballSocket(flag) {}
        Atoms();
        const hkpConstraintAtom *getAtoms() const { return &m_transforms; }
        int getSizeOfAllAtoms() const { return 192; }
        static const hkInternalClassMember Members[];
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpSetupStabilizationAtom m_setupStabilization;
        hkp2dAngConstraintAtom m_2dAng;
        hkpBallSocketConstraintAtom m_ballSocket;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpHingeConstraintData);
    static const hkClass &staticClass();
    hkpHingeConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpHingeConstraintData();
    void setInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &);
    static Runtime *getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void setBreachImpulse(float);
    virtual float getBreachImpulse() const;
    virtual void setBodyToNotify(int);
    virtual unsigned char getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod);
    virtual hkResult getInertiaStabilizationFactor(float &) const;
    virtual hkResult setInertiaStabilizationFactor(const float);
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[];
    Atoms m_atoms;
};
