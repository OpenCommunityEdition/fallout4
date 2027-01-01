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
struct hkpConstraintAtom;
struct hkpConstraintRuntime;

class hkpStiffSpringConstraintData : public hkpConstraintData {
public:
    struct Runtime {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        hkpSolverResults m_solverResults[1];
    };
    struct Atoms {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Atoms);
        static const hkClass &staticClass();
        Atoms(hkFinishLoadedObjectFlag flag) : m_pivots(flag), m_setupStabilization(flag), m_spring(flag) {}
        Atoms();
        const hkpConstraintAtom *getAtoms() const { return &m_pivots; }
        int getSizeOfAllAtoms() const { return 76; }
        static const hkInternalClassMember Members[];
        hkpSetLocalTranslationsConstraintAtom m_pivots;
        hkpSetupStabilizationAtom m_setupStabilization;
        hkpStiffSpringConstraintAtom m_spring;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpStiffSpringConstraintData);
    static const hkClass &staticClass();
    hkpStiffSpringConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpStiffSpringConstraintData();
    void setInWorldSpace(const hkTransformf &bodyATransform, const hkTransformf &bodyBTransform, const hkVector4f &pivotAW, const hkVector4f &pivotBW);
    void setInBodySpace(const hkVector4f &, const hkVector4f &, float);
    float getSpringMinLength() const;
    float getSpringMaxLength() const;
    void setSpringLength(float length);
    void setSpringLength(float minLength, float maxLength);
    const Runtime *getRuntime(hkpConstraintRuntime *);
    virtual hkBool isValid() const;
    virtual int getType() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[];
    Atoms m_atoms;
};
