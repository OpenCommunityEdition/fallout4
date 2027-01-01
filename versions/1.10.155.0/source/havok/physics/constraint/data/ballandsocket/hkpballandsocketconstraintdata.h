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

class hkpBallAndSocketConstraintData : public hkpConstraintData {
public:
    struct Runtime {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        hkpSolverResults m_solverResults[3];
    };
    struct Atoms {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Atoms);
        static const hkClass &staticClass();
        Atoms(hkFinishLoadedObjectFlag flag) : m_pivots(flag), m_setupStabilization(flag), m_ballSocket(flag) {}
        Atoms();
        const hkpConstraintAtom *getAtoms() const { return &m_pivots; }
        int getSizeOfAllAtoms() const { return 80; }
        static const hkInternalClassMember Members[];
        hkpSetLocalTranslationsConstraintAtom m_pivots;
        hkpSetupStabilizationAtom m_setupStabilization;
        hkpBallSocketConstraintAtom m_ballSocket;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpBallAndSocketConstraintData);
    static const hkClass &staticClass();
    hkpBallAndSocketConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpBallAndSocketConstraintData();
    void setInBodySpace(const hkVector4f &, const hkVector4f &);
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &);
    const Runtime *getRuntime(hkpConstraintRuntime *) const;
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void setBreachImpulse(float);
    virtual float getBreachImpulse() const;
    virtual void setMaximumLinearImpulse(float);
    virtual float getMaximumLinearImpulse() const;
    virtual void setBodyToNotify(int);
    virtual unsigned char getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod);
    virtual hkResult getInertiaStabilizationFactor(float &) const;
    virtual hkResult setInertiaStabilizationFactor(const float);
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[];
    Atoms m_atoms;
};
