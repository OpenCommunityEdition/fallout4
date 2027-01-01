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

class hkpPointToPlaneConstraintData : public hkpConstraintData {
public:
    struct Runtime {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        hkpSolverResults m_solverResults[1];
    };
    struct Atoms {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Atoms);
        static const hkClass &staticClass();
        Atoms(hkFinishLoadedObjectFlag flag) : m_transforms(flag), m_lin(flag) {}
        Atoms();
        const hkpConstraintAtom *getAtoms() const { return &m_transforms; }
        int getSizeOfAllAtoms() const { return 160; }
        static const hkInternalClassMember Members[];
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpLinConstraintAtom m_lin;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpPointToPlaneConstraintData);
    static const hkClass &staticClass();
    hkpPointToPlaneConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpPointToPlaneConstraintData();
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &);
    void setInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    const Runtime *getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[];
    Atoms m_atoms;
};
